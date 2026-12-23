#pragma once

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <android/native_window.h>
#include <android/native_activity.h>
#include <functional>
#include <cstdint>

#include "../vendor/imgui/imgui.h"

namespace Overlay {

    struct TouchPoint {
        float x    = 0.0f;
        float y    = 0.0f;
        bool  down = false;
    };

    void DispatchTouchEvent(int action, float x, float y);
    TouchPoint GetTouchState();

    class GlesOverlay {
    public:
        struct Options {
            ANativeActivity *activity = nullptr;
        };

        std::function<void()> onInitialized;

        explicit GlesOverlay(const Options &options);
        ~GlesOverlay();

        bool BeginFrame();
        void EndFrame();

        int32_t GetWidth() const  { return m_screenWidth; }
        int32_t GetHeight() const { return m_screenHeight; }
        bool    IsReady() const   { return m_isReady; }

    private:
        bool InitEnvironment();
        void ShutdownEnvironment();
        bool EnsureEnvironment();
        void UpdateVisibility();

    private:
        Options         m_options;
        bool            m_isReady               = false;
        bool            m_recreatePending       = false;
        bool            m_windowVisible         = true;
        int             m_lastVisibility        = -2;

        int64_t         m_nextRetryMs           = 0;
        int64_t         m_nextVisibilityCheckMs = 0;
        int64_t         m_nextEnsureVisibleMs   = 0;

        int32_t         m_screenWidth           = -1;
        int32_t         m_screenHeight          = -1;

        ANativeWindow  *m_nativeWindow          = nullptr;
        EGLDisplay      m_display               = EGL_NO_DISPLAY;
        EGLSurface      m_surface               = EGL_NO_SURFACE;
        EGLContext      m_context               = EGL_NO_CONTEXT;
        ImGuiContext   *m_imguiContext          = nullptr;
    };

}

extern "C" void ImGui_SetTouchEvent(int action, float x, float y);
