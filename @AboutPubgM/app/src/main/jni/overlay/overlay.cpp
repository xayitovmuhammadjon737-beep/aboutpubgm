#include "overlay.h"
#include "window_creator.h"
#include "record_protection.h"
#include "../utils/log.h"
#include "../vendor/imgui/backends/imgui_impl_android.h"
#include "../vendor/imgui/backends/imgui_impl_opengl3.h"

#include <android/input.h>
#include <ctime>
#include <unistd.h>

#ifndef EGL_OPENGL_ES3_BIT
#define EGL_OPENGL_ES3_BIT 0x00000040
#endif

namespace {
    Overlay::TouchPoint s_touch;

    constexpr int64_t kInitRetryDelayMs      = 250;
    constexpr int64_t kVisibilityPollMs      = 100;
    constexpr int64_t kEnsureVisiblePeriodMs = 500;

    int64_t GetCurrentTimeMs() {
        struct timespec ts{};
        clock_gettime(CLOCK_MONOTONIC, &ts);
        return static_cast<int64_t>(ts.tv_sec) * 1000 + ts.tv_nsec / 1000000;
    }

    int QueryDecorVisibility(ANativeActivity *activity) {
        if (!activity || !activity->vm || !activity->clazz) return -1;

        Overlay::detail::jni::JNIEnvironment jniEnv(activity->vm);
        if (!jniEnv.IsValid()) return -1;

        JNIEnv *env = jniEnv;
        Overlay::detail::jni::ExceptionGuard guard(env);

        jclass actCls = env->GetObjectClass(activity->clazz);
        if (!actCls) return -1;

        jmethodID getWin = env->GetMethodID(actCls, "getWindow", "()Landroid/view/Window;");
        if (!getWin) { env->DeleteLocalRef(actCls); return -1; }

        jobject win = env->CallObjectMethod(activity->clazz, getWin);
        env->DeleteLocalRef(actCls);
        if (!win) return -1;

        jclass winCls = env->GetObjectClass(win);
        jmethodID getDecor = env->GetMethodID(winCls, "getDecorView", "()Landroid/view/View;");
        if (!getDecor) { env->DeleteLocalRef(winCls); env->DeleteLocalRef(win); return -1; }

        jobject decor = env->CallObjectMethod(win, getDecor);
        env->DeleteLocalRef(winCls);
        env->DeleteLocalRef(win);
        if (!decor) return -1;

        jclass viewCls = env->GetObjectClass(decor);
        jmethodID getVis = env->GetMethodID(viewCls, "getWindowVisibility", "()I");
        if (!getVis) { env->DeleteLocalRef(viewCls); env->DeleteLocalRef(decor); return -1; }

        jint vis = env->CallIntMethod(decor, getVis);
        env->DeleteLocalRef(viewCls);
        env->DeleteLocalRef(decor);
        return static_cast<int>(vis);
    }
}

namespace Overlay {

    void DispatchTouchEvent(int action, float x, float y) {
        int masked = action & AMOTION_EVENT_ACTION_MASK;
        switch (masked) {
            case AMOTION_EVENT_ACTION_DOWN:
            case AMOTION_EVENT_ACTION_POINTER_DOWN:
            case AMOTION_EVENT_ACTION_MOVE:
                s_touch.down = true;
                s_touch.x    = x;
                s_touch.y    = y;
                break;

            case AMOTION_EVENT_ACTION_UP:
            case AMOTION_EVENT_ACTION_POINTER_UP:
            case AMOTION_EVENT_ACTION_CANCEL:
                s_touch.down = false;
                s_touch.x    = x;
                s_touch.y    = y;
                break;

            default:
                break;
        }
    }

    TouchPoint GetTouchState() {
        return s_touch;
    }

    GlesOverlay::GlesOverlay(const Options &options) : m_options(options) {}

    GlesOverlay::~GlesOverlay() {
        ShutdownEnvironment();
    }

    void GlesOverlay::UpdateVisibility() {
        if (!m_options.activity) {
            m_windowVisible = true;
            return;
        }

        int64_t now = GetCurrentTimeMs();
        if (now < m_nextVisibilityCheckMs) return;

        m_nextVisibilityCheckMs = now + kVisibilityPollMs;
        int vis = QueryDecorVisibility(m_options.activity);
        if (vis == -1) {
            m_windowVisible = true;
            return;
        }

        if (vis != m_lastVisibility) {
            LOGD("GlesOverlay: Window visibility changed: %d -> %d", m_lastVisibility, vis);
            m_lastVisibility = vis;

            if (vis == 0) {
                m_recreatePending = true;
                m_nextRetryMs = 0;
            }
        }

        m_windowVisible = (vis == 0);
    }

    bool GlesOverlay::EnsureEnvironment() {
        if (!m_windowVisible) {
            if (m_isReady) ShutdownEnvironment();
            m_recreatePending = false;
            return false;
        }

        if (m_recreatePending) {
            m_recreatePending = false;
            ShutdownEnvironment();
        }

        if (m_isReady) return true;

        int64_t now = GetCurrentTimeMs();
        if (now < m_nextRetryMs) return false;

        if (!InitEnvironment()) {
            LOGE("GlesOverlay::EnsureEnvironment: Init failed, scheduling retry...");
            ShutdownEnvironment();
            m_nextRetryMs = now + kInitRetryDelayMs;
            return false;
        }

        m_nextEnsureVisibleMs = 0;
        return true;
    }

    bool GlesOverlay::InitEnvironment() {
        if (!m_options.activity) return false;

        WindowCreator::Options winOpts;
        winOpts.name = "HygenOverlay";

        m_nativeWindow = WindowCreator::Create(m_options.activity, winOpts);
        if (!m_nativeWindow) {
            LOGE("GlesOverlay: Failed to create ANativeWindow via SurfaceControl");
            return false;
        }

        ANativeWindow_acquire(m_nativeWindow);

        WindowCreator::SetHideFromCapture(m_options.activity, m_nativeWindow, RecordProtection::IsEnabled());
        RecordProtection::SetApplied(RecordProtection::IsEnabled());

        auto dispInfo = WindowCreator::GetDisplayInfo(m_options.activity);
        m_screenWidth  = dispInfo.width;
        m_screenHeight = dispInfo.height;

        if (m_display == EGL_NO_DISPLAY) {
            m_display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
            if (m_display == EGL_NO_DISPLAY || eglInitialize(m_display, nullptr, nullptr) != EGL_TRUE) {
                LOGE("GlesOverlay: Failed to initialize EGLDisplay");
                return false;
            }
        }

        const EGLint attribs[] = {
            EGL_SURFACE_TYPE,    EGL_WINDOW_BIT,
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
            EGL_RED_SIZE,        8,
            EGL_GREEN_SIZE,      8,
            EGL_BLUE_SIZE,       8,
            EGL_ALPHA_SIZE,      8,
            EGL_DEPTH_SIZE,      24,
            EGL_STENCIL_SIZE,    8,
            EGL_SAMPLE_BUFFERS,  0,
            EGL_NONE
        };

        EGLConfig config{};
        EGLint numConfigs = 0;
        if (eglChooseConfig(m_display, attribs, &config, 1, &numConfigs) != EGL_TRUE || numConfigs == 0) {
            LOGE("GlesOverlay: Failed to choose EGLConfig");
            return false;
        }

        EGLint format = 0;
        eglGetConfigAttrib(m_display, config, EGL_NATIVE_VISUAL_ID, &format);
        ANativeWindow_setBuffersGeometry(m_nativeWindow, 0, 0, format);

        m_surface = eglCreateWindowSurface(m_display, config, m_nativeWindow, nullptr);
        if (m_surface == EGL_NO_SURFACE) {
            LOGE("GlesOverlay: Failed to create EGLSurface");
            return false;
        }

        const EGLint contextAttribs[] = {
            EGL_CONTEXT_CLIENT_VERSION, 3,
            EGL_NONE
        };

        m_context = eglCreateContext(m_display, config, EGL_NO_CONTEXT, contextAttribs);
        if (m_context == EGL_NO_CONTEXT) {
            LOGE("GlesOverlay: Failed to create OpenGL ES 3.0 context");
            return false;
        }

        if (eglMakeCurrent(m_display, m_surface, m_surface, m_context) != EGL_TRUE) {
            LOGE("GlesOverlay: Failed to make EGL context current");
            return false;
        }

        IMGUI_CHECKVERSION();
        m_imguiContext = ImGui::CreateContext();
        if (!m_imguiContext) {
            LOGE("GlesOverlay: Failed to create ImGuiContext");
            return false;
        }

        ImGui::SetCurrentContext(m_imguiContext);

        ImGuiIO &io = ImGui::GetIO();
        io.IniFilename = nullptr;

        if (!ImGui_ImplAndroid_Init(m_nativeWindow)) {
            LOGE("GlesOverlay: ImGui_ImplAndroid_Init failed");
            return false;
        }

        if (!ImGui_ImplOpenGL3_Init("#version 300 es")) {
            LOGE("GlesOverlay: ImGui_ImplOpenGL3_Init failed");
            return false;
        }

        glViewport(0, 0, m_screenWidth, m_screenHeight);
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

        if (onInitialized) {
            onInitialized();
        }

        m_isReady = true;
        return true;
    }

    void GlesOverlay::ShutdownEnvironment() {
        m_isReady = false;

        if (m_imguiContext) {
            ImGui::SetCurrentContext(m_imguiContext);
            ImGui_ImplOpenGL3_Shutdown();
            ImGui_ImplAndroid_Shutdown();
            ImGui::DestroyContext(m_imguiContext);
            m_imguiContext = nullptr;
        }

        if (m_display != EGL_NO_DISPLAY) {
            eglMakeCurrent(m_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);

            if (m_context != EGL_NO_CONTEXT) {
                eglDestroyContext(m_display, m_context);
                m_context = EGL_NO_CONTEXT;
            }

            if (m_surface != EGL_NO_SURFACE) {
                eglDestroySurface(m_display, m_surface);
                m_surface = EGL_NO_SURFACE;
            }
        }

        if (m_nativeWindow) {
            WindowCreator::Destroy(m_options.activity, m_nativeWindow);
            ANativeWindow_release(m_nativeWindow);
            m_nativeWindow = nullptr;
        }
    }

    bool GlesOverlay::BeginFrame() {
        UpdateVisibility();

        if (!EnsureEnvironment()) return false;

        int64_t now = GetCurrentTimeMs();
        if (m_options.activity && m_nativeWindow && now >= m_nextEnsureVisibleMs) {
            m_nextEnsureVisibleMs = now + kEnsureVisiblePeriodMs;
            WindowCreator::EnsureVisible(m_options.activity, m_nativeWindow);
        }

        if (m_options.activity && m_nativeWindow && RecordProtection::NeedsSync()) {
            bool targetState = RecordProtection::IsEnabled();
            WindowCreator::SetHideFromCapture(m_options.activity, m_nativeWindow, targetState);
            RecordProtection::SetApplied(targetState);
        }

        ImGui::SetCurrentContext(m_imguiContext);

        ImGuiIO &io = ImGui::GetIO();
        io.DisplaySize = ImVec2(static_cast<float>(m_screenWidth), static_cast<float>(m_screenHeight));

        io.MousePos    = ImVec2(s_touch.x, s_touch.y);
        io.MouseDown[0] = s_touch.down;

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplAndroid_NewFrame();
        ImGui::NewFrame();
        return true;
    }

    void GlesOverlay::EndFrame() {
        if (!m_isReady) return;

        ImGui::Render();
        glViewport(0, 0, m_screenWidth, m_screenHeight);
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        if (m_display == EGL_NO_DISPLAY || m_surface == EGL_NO_SURFACE) return;

        if (!eglSwapBuffers(m_display, m_surface)) {
            EGLint err = eglGetError();
            if (err == EGL_BAD_SURFACE || err == EGL_BAD_NATIVE_WINDOW ||
                err == EGL_BAD_CURRENT_SURFACE || err == EGL_CONTEXT_LOST) {
                LOGE("GlesOverlay: eglSwapBuffers returned error 0x%x, scheduling recreate", err);
                m_recreatePending = true;
            }
        }
    }

}

extern "C" void ImGui_SetTouchEvent(int action, float x, float y) {
    Overlay::DispatchTouchEvent(action, x, y);
}
