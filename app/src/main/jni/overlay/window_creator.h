#pragma once

#include <jni.h>
#include <android/native_window.h>
#include <android/native_activity.h>
#include <android/native_window_jni.h>
#include <dlfcn.h>
#include <sys/system_properties.h>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>

#include "../utils/log.h"
#include "record_protection.h"

namespace Overlay {

    namespace detail {
        namespace types {
            enum class SurfaceControlFlags : uint32_t {
                eHidden           = 0x00000004,
                eSkipScreenshot   = 0x00000040,
                eSecure           = 0x00000080,
                eNonPremultiplied = 0x00000100,
                eOpaque           = 0x00000400,
                eNoColorFill      = 0x00004000,
            };

            enum class DisplayRotation : int32_t {
                Rotation0   = 0,
                Rotation90  = 1,
                Rotation180 = 2,
                Rotation270 = 3
            };
        }

        namespace jni {
            struct JNIEnvironment {
                JNIEnv *env = nullptr;
                JavaVM *vm  = nullptr;

                explicit JNIEnvironment(JavaVM *javaVM) : vm(javaVM) {
                    if (vm) {
                        vm->AttachCurrentThread(&env, nullptr);
                    }
                }

                ~JNIEnvironment() = default;

                bool IsValid() const { return env != nullptr; }
                operator JNIEnv *() const { return env; }
                JNIEnv *operator->() const { return env; }

                bool CheckException(const char *tag = nullptr) {
                    if (!env || !env->ExceptionCheck()) return false;
                    if (tag) {
                        LOGE("JNI Exception in %s:", tag);
                    }
                    env->ExceptionDescribe();
                    env->ExceptionClear();
                    return true;
                }
            };

            struct ExceptionGuard {
                JNIEnv *env;
                explicit ExceptionGuard(JNIEnv *e) : env(e) {}
                ~ExceptionGuard() {
                    if (env && env->ExceptionCheck()) {
                        env->ExceptionDescribe();
                        env->ExceptionClear();
                    }
                }
            };

            struct LocalRef {
                JNIEnv *env;
                jobject obj;

                LocalRef(JNIEnv *e, jobject o) : env(e), obj(o) {}
                ~LocalRef() {
                    if (env && obj) env->DeleteLocalRef(obj);
                }

                LocalRef(const LocalRef &) = delete;
                LocalRef &operator=(const LocalRef &) = delete;
                LocalRef(LocalRef &&other) noexcept : env(other.env), obj(other.obj) { other.obj = nullptr; }

                operator jobject() const { return obj; }
                operator jclass() const { return reinterpret_cast<jclass>(obj); }
                jclass getClass() const { return reinterpret_cast<jclass>(obj); }
                jobject get() const { return obj; }
                bool IsValid() const { return obj != nullptr; }
                explicit operator bool() const { return obj != nullptr; }
            };

            struct GlobalRef {
                JNIEnv *env;
                jobject obj;

                GlobalRef(JNIEnv *e, jobject o) : env(e), obj(nullptr) {
                    if (e && o) obj = e->NewGlobalRef(o);
                }

                ~GlobalRef() { Release(); }

                void Release() {
                    if (env && obj) {
                        env->DeleteGlobalRef(obj);
                        obj = nullptr;
                    }
                }

                GlobalRef(const GlobalRef &) = delete;
                GlobalRef &operator=(const GlobalRef &) = delete;
                GlobalRef(GlobalRef &&other) noexcept : env(other.env), obj(other.obj) { other.obj = nullptr; }

                operator jobject() const { return obj; }
                operator jclass() const { return reinterpret_cast<jclass>(obj); }
                jobject get() const { return obj; }
                bool IsValid() const { return obj != nullptr; }
                explicit operator bool() const { return obj != nullptr; }
            };
        }

        namespace framework {
            struct DisplayInfo {
                int32_t width        = 0;
                int32_t height       = 0;
                int32_t rotation     = 0;
                float   refreshRate  = 60.0f;
            };

            class Display {
            public:
                static DisplayInfo GetDisplayInfo(JNIEnv *env, ANativeActivity *activity) {
                    DisplayInfo info{};
                    if (!env || !activity || !activity->clazz) return info;

                    jni::LocalRef activityCls(env, env->GetObjectClass(activity->clazz));
                    if (!activityCls) return info;

                    jmethodID getWindowManager = env->GetMethodID(activityCls, "getWindowManager", "()Landroid/view/WindowManager;");
                    if (!getWindowManager) return info;

                    jni::LocalRef windowManager(env, env->CallObjectMethod(activity->clazz, getWindowManager));
                    if (!windowManager || jni::JNIEnvironment(activity->vm).CheckException("getWindowManager")) return info;

                    jni::LocalRef windowManagerCls(env, env->GetObjectClass(windowManager));
                    jmethodID getDefaultDisplay = env->GetMethodID(windowManagerCls, "getDefaultDisplay", "()Landroid/view/Display;");
                    if (!getDefaultDisplay) return info;

                    jni::LocalRef display(env, env->CallObjectMethod(windowManager, getDefaultDisplay));
                    if (!display || jni::JNIEnvironment(activity->vm).CheckException("getDefaultDisplay")) return info;

                    jni::LocalRef displayMetricsCls(env, env->FindClass("android/util/DisplayMetrics"));
                    jmethodID displayMetricsCtor = env->GetMethodID(displayMetricsCls, "<init>", "()V");
                    jni::LocalRef displayMetrics(env, env->NewObject(displayMetricsCls, displayMetricsCtor));

                    jni::LocalRef displayCls(env, env->GetObjectClass(display));
                    jmethodID getRealMetrics = env->GetMethodID(displayCls, "getRealMetrics", "(Landroid/util/DisplayMetrics;)V");
                    env->CallVoidMethod(display, getRealMetrics, displayMetrics.get());

                    jfieldID widthPixelsField  = env->GetFieldID(displayMetricsCls, "widthPixels", "I");
                    jfieldID heightPixelsField = env->GetFieldID(displayMetricsCls, "heightPixels", "I");

                    info.width  = env->GetIntField(displayMetrics, widthPixelsField);
                    info.height = env->GetIntField(displayMetrics, heightPixelsField);

                    jmethodID getRotation = env->GetMethodID(displayCls, "getRotation", "()I");
                    info.rotation = env->CallIntMethod(display, getRotation);

                    jmethodID getRefreshRate = env->GetMethodID(displayCls, "getRefreshRate", "()F");
                    if (getRefreshRate) {
                        info.refreshRate = env->CallFloatMethod(display, getRefreshRate);
                    }

                    return info;
                }
            };

            class SurfaceControl {
            public:
                class Builder {
                public:
                    JNIEnv *env;
                    jobject builder;
                    jclass  builderClass;

                    explicit Builder(JNIEnv *e) : env(e), builder(nullptr), builderClass(nullptr) {
                        builderClass = env->FindClass("android/view/SurfaceControl$Builder");
                        if (!builderClass) return;

                        jmethodID ctor = env->GetMethodID(builderClass, "<init>", "()V");
                        if (ctor) {
                            builder = env->NewObject(builderClass, ctor);
                        } else {
                            env->ExceptionClear();
                            jclass sessionClass = env->FindClass("android/view/SurfaceSession");
                            jmethodID sessionCtor = env->GetMethodID(sessionClass, "<init>", "()V");
                            jobject session = env->NewObject(sessionClass, sessionCtor);

                            ctor = env->GetMethodID(builderClass, "<init>", "(Landroid/view/SurfaceSession;)V");
                            if (ctor) {
                                builder = env->NewObject(builderClass, ctor, session);
                            }
                            env->DeleteLocalRef(session);
                            env->DeleteLocalRef(sessionClass);
                        }
                    }

                    ~Builder() {
                        if (env && builder) env->DeleteLocalRef(builder);
                        if (env && builderClass) env->DeleteLocalRef(builderClass);
                    }

                    Builder &SetName(const char *name) {
                        if (!builder) return *this;
                        jmethodID setName = env->GetMethodID(builderClass, "setName", "(Ljava/lang/String;)Landroid/view/SurfaceControl$Builder;");
                        if (setName) {
                            jni::LocalRef jName(env, env->NewStringUTF(name));
                            builder = env->CallObjectMethod(builder, setName, jName.get());
                        }
                        return *this;
                    }

                    Builder &SetParent(jobject parent) {
                        if (!builder || !parent) return *this;
                        jmethodID setParent = env->GetMethodID(builderClass, "setParent", "(Landroid/view/SurfaceControl;)Landroid/view/SurfaceControl$Builder;");
                        if (setParent) {
                            builder = env->CallObjectMethod(builder, setParent, parent);
                        }
                        return *this;
                    }

                    Builder &SetBufferSize(int32_t width, int32_t height) {
                        if (!builder) return *this;
                        jmethodID setBufferSize = env->GetMethodID(builderClass, "setBufferSize", "(II)Landroid/view/SurfaceControl$Builder;");
                        if (setBufferSize) {
                            builder = env->CallObjectMethod(builder, setBufferSize, width, height);
                        }
                        return *this;
                    }

                    jobject Build() {
                        if (!builder) return nullptr;
                        jmethodID buildMethod = env->GetMethodID(builderClass, "build", "()Landroid/view/SurfaceControl;");
                        if (!buildMethod) return nullptr;
                        return env->CallObjectMethod(builder, buildMethod);
                    }

                    bool IsValid() const { return builder != nullptr; }
                };

                class Transaction {
                public:
                    JNIEnv *env;
                    jobject transaction;
                    jclass  transactionClass;

                    explicit Transaction(JNIEnv *e) : env(e), transaction(nullptr), transactionClass(nullptr) {
                        transactionClass = env->FindClass("android/view/SurfaceControl$Transaction");
                        if (!transactionClass) return;
                        jmethodID ctor = env->GetMethodID(transactionClass, "<init>", "()V");
                        if (ctor) transaction = env->NewObject(transactionClass, ctor);
                    }

                    ~Transaction() {
                        if (env && transaction) env->DeleteLocalRef(transaction);
                        if (env && transactionClass) env->DeleteLocalRef(transactionClass);
                    }

                    Transaction &SetAlpha(jobject sc, float alpha) {
                        if (!transaction || !sc) return *this;
                        jmethodID setAlpha = env->GetMethodID(transactionClass, "setAlpha", "(Landroid/view/SurfaceControl;F)Landroid/view/SurfaceControl$Transaction;");
                        if (setAlpha) transaction = env->CallObjectMethod(transaction, setAlpha, sc, alpha);
                        return *this;
                    }

                    Transaction &SetLayer(jobject sc, int32_t z) {
                        if (!transaction || !sc) return *this;
                        jmethodID setLayer = env->GetMethodID(transactionClass, "setLayer", "(Landroid/view/SurfaceControl;I)Landroid/view/SurfaceControl$Transaction;");
                        if (setLayer) transaction = env->CallObjectMethod(transaction, setLayer, sc, z);
                        return *this;
                    }

                    Transaction &Show(jobject sc) {
                        if (!transaction || !sc) return *this;
                        jmethodID show = env->GetMethodID(transactionClass, "show", "(Landroid/view/SurfaceControl;)Landroid/view/SurfaceControl$Transaction;");
                        if (show) transaction = env->CallObjectMethod(transaction, show, sc);
                        return *this;
                    }

                    Transaction &Hide(jobject sc) {
                        if (!transaction || !sc) return *this;
                        jmethodID hide = env->GetMethodID(transactionClass, "hide", "(Landroid/view/SurfaceControl;)Landroid/view/SurfaceControl$Transaction;");
                        if (hide) transaction = env->CallObjectMethod(transaction, hide, sc);
                        return *this;
                    }

                    Transaction &SetParent(jobject child, jobject newParent) {
                        if (!transaction || !child || !newParent) return *this;
                        jmethodID setParent = env->GetMethodID(transactionClass, "setParent", "(Landroid/view/SurfaceControl;Landroid/view/SurfaceControl;)Landroid/view/SurfaceControl$Transaction;");
                        if (setParent) transaction = env->CallObjectMethod(transaction, setParent, child, newParent);
                        return *this;
                    }

                    Transaction &SetSecure(jobject sc, bool secure) {
                        if (!transaction || !sc) return *this;
                        jmethodID setSec = env->GetMethodID(transactionClass, "setSecure", "(Landroid/view/SurfaceControl;Z)Landroid/view/SurfaceControl$Transaction;");
                        if (setSec) transaction = env->CallObjectMethod(transaction, setSec, sc, secure);
                        return *this;
                    }

                    Transaction &SetHideFromCapture(jobject sc, bool hide) {
                        if (!transaction || !sc) return *this;

                        jmethodID setSkip = env->GetMethodID(transactionClass, "setSkipScreenshot", "(Landroid/view/SurfaceControl;Z)Landroid/view/SurfaceControl$Transaction;");
                        if (setSkip) {
                            transaction = env->CallObjectMethod(transaction, setSkip, sc, hide);

                            jmethodID setSec = env->GetMethodID(transactionClass, "setSecure", "(Landroid/view/SurfaceControl;Z)Landroid/view/SurfaceControl$Transaction;");
                            if (setSec) {
                                transaction = env->CallObjectMethod(transaction, setSec, sc, false);
                            }
                            return *this;
                        }

                        jmethodID setSec = env->GetMethodID(transactionClass, "setSecure", "(Landroid/view/SurfaceControl;Z)Landroid/view/SurfaceControl$Transaction;");
                        if (setSec) {
                            transaction = env->CallObjectMethod(transaction, setSec, sc, hide);
                        }
                        return *this;
                    }

                    Transaction &Remove(jobject sc) {
                        if (!transaction || !sc) return *this;
                        jmethodID remove = env->GetMethodID(transactionClass, "remove", "(Landroid/view/SurfaceControl;)Landroid/view/SurfaceControl$Transaction;");
                        if (remove) transaction = env->CallObjectMethod(transaction, remove, sc);
                        return *this;
                    }

                    void Apply() {
                        if (!transaction) return;
                        jmethodID apply = env->GetMethodID(transactionClass, "apply", "()V");
                        if (apply) env->CallVoidMethod(transaction, apply);
                    }

                    bool IsValid() const { return transaction != nullptr; }
                };

                static jobject GetParentSurfaceControl(JNIEnv *env, ANativeActivity *activity) {
                    if (!env || !activity || !activity->clazz) return nullptr;

                    jni::ExceptionGuard guard(env);
                    jni::LocalRef activityCls(env, env->GetObjectClass(activity->clazz));
                    if (!activityCls) return nullptr;

                    jmethodID getWindow = env->GetMethodID(activityCls, "getWindow", "()Landroid/view/Window;");
                    if (!getWindow) return nullptr;

                    jni::LocalRef window(env, env->CallObjectMethod(activity->clazz, getWindow));
                    if (!window) return nullptr;

                    jni::LocalRef windowCls(env, env->GetObjectClass(window));
                    jmethodID getDecorView = env->GetMethodID(windowCls, "getDecorView", "()Landroid/view/View;");
                    if (!getDecorView) return nullptr;

                    jni::LocalRef decorView(env, env->CallObjectMethod(window, getDecorView));
                    if (!decorView) return nullptr;

                    jni::LocalRef viewCls(env, env->GetObjectClass(decorView));
                    jmethodID getViewRootImpl = env->GetMethodID(viewCls, "getViewRootImpl", "()Landroid/view/ViewRootImpl;");
                    if (!getViewRootImpl) return nullptr;

                    jni::LocalRef viewRootImpl(env, env->CallObjectMethod(decorView, getViewRootImpl));
                    if (!viewRootImpl) return nullptr;

                    jni::LocalRef viewRootImplCls(env, env->GetObjectClass(viewRootImpl));
                    jmethodID getSurfaceControl = env->GetMethodID(viewRootImplCls, "getSurfaceControl", "()Landroid/view/SurfaceControl;");
                    if (!getSurfaceControl) return nullptr;

                    return env->CallObjectMethod(viewRootImpl, getSurfaceControl);
                }
            };

            class Surface {
            public:
                static jobject CreateFromSurfaceControl(JNIEnv *env, jobject surfaceControl) {
                    if (!env || !surfaceControl) return nullptr;
                    jni::LocalRef surfaceCls(env, env->FindClass("android/view/Surface"));
                    if (!surfaceCls) return nullptr;
                    jmethodID ctor = env->GetMethodID(surfaceCls, "<init>", "(Landroid/view/SurfaceControl;)V");
                    if (!ctor) return nullptr;
                    return env->NewObject(surfaceCls, ctor, surfaceControl);
                }
            };
        }

        struct WindowContext {
            std::unique_ptr<jni::GlobalRef> surfaceControl;
            std::unique_ptr<jni::GlobalRef> surface;
            std::unique_ptr<jni::GlobalRef> parentSurfaceControl;
            ANativeWindow *nativeWindow = nullptr;
            int32_t width  = 0;
            int32_t height = 0;

            ~WindowContext() { Release(); }

            void Release() {
                if (nativeWindow) {
                    ANativeWindow_release(nativeWindow);
                    nativeWindow = nullptr;
                }
                surface.reset();
                surfaceControl.reset();
                parentSurfaceControl.reset();
            }
        };
    }

    class WindowCreator {
    public:
        struct Options {
            const char *name;
            int32_t     width;
            int32_t     height;

            Options() : name("HygenOverlay"), width(-1), height(-1) {}
        };

        static detail::framework::DisplayInfo GetDisplayInfo(ANativeActivity *activity) {
            detail::framework::DisplayInfo result{};
            if (!activity || !activity->vm || !activity->clazz) return result;

            detail::jni::JNIEnvironment jniEnv(activity->vm);
            if (!jniEnv.IsValid()) return result;

            return detail::framework::Display::GetDisplayInfo(jniEnv, activity);
        }

        static ANativeWindow *Create(ANativeActivity *activity, const Options &options = Options()) {
            if (!activity || !activity->vm || !activity->clazz) return nullptr;

            detail::jni::JNIEnvironment jniEnv(activity->vm);
            if (!jniEnv.IsValid()) return nullptr;

            detail::jni::ExceptionGuard guard(jniEnv);

            int32_t width = options.width;
            int32_t height = options.height;
            if (width <= 0 || height <= 0) {
                auto disp = detail::framework::Display::GetDisplayInfo(jniEnv, activity);
                width = disp.width;
                height = disp.height;
            }

            jobject parentSC = detail::framework::SurfaceControl::GetParentSurfaceControl(jniEnv, activity);

            detail::framework::SurfaceControl::Builder builder(jniEnv);
            if (!builder.IsValid()) return nullptr;

            builder.SetName(options.name).SetBufferSize(width, height);
            if (parentSC) builder.SetParent(parentSC);

            jobject localSC = builder.Build();
            if (!localSC || jniEnv.CheckException("Builder.build")) {
                if (parentSC) jniEnv->DeleteLocalRef(parentSC);
                return nullptr;
            }

            auto context = std::make_unique<detail::WindowContext>();
            context->width = width;
            context->height = height;
            context->surfaceControl = std::make_unique<detail::jni::GlobalRef>(jniEnv, localSC);
            if (parentSC) {
                context->parentSurfaceControl = std::make_unique<detail::jni::GlobalRef>(jniEnv, parentSC);
            }

            {
                detail::framework::SurfaceControl::Transaction transaction(jniEnv);
                if (transaction.IsValid()) {
                    transaction.SetAlpha(context->surfaceControl->get(), 1.0f)
                               .SetLayer(context->surfaceControl->get(), 0x7FFFFFFE)
                               .Show(context->surfaceControl->get())
                               .Apply();
                }
            }

            jobject localSurface = detail::framework::Surface::CreateFromSurfaceControl(jniEnv, context->surfaceControl->get());
            if (!localSurface || jniEnv.CheckException("CreateSurface")) {
                jniEnv->DeleteLocalRef(localSC);
                if (parentSC) jniEnv->DeleteLocalRef(parentSC);
                return nullptr;
            }

            context->surface = std::make_unique<detail::jni::GlobalRef>(jniEnv, localSurface);
            context->nativeWindow = ANativeWindow_fromSurface(jniEnv, context->surface->get());

            if (!context->nativeWindow) {
                jniEnv->DeleteLocalRef(localSurface);
                jniEnv->DeleteLocalRef(localSC);
                if (parentSC) jniEnv->DeleteLocalRef(parentSC);
                return nullptr;
            }

            ANativeWindow *result = context->nativeWindow;
            s_windowContexts[result] = std::move(context);

            jniEnv->DeleteLocalRef(localSurface);
            jniEnv->DeleteLocalRef(localSC);
            if (parentSC) jniEnv->DeleteLocalRef(parentSC);

            LOGI("WindowCreator::Create succeeded! ANativeWindow: %p (%dx%d)", result, width, height);
            return result;
        }

        static void Destroy(ANativeActivity *activity, ANativeWindow *nativeWindow) {
            if (!nativeWindow) return;
            auto it = s_windowContexts.find(nativeWindow);
            if (it == s_windowContexts.end()) {
                ANativeWindow_release(nativeWindow);
                return;
            }

            auto &context = it->second;
            if (activity && activity->vm && context->surfaceControl && context->surfaceControl->IsValid()) {
                detail::jni::JNIEnvironment jniEnv(activity->vm);
                if (jniEnv.IsValid()) {
                    detail::jni::ExceptionGuard guard(jniEnv);
                    detail::framework::SurfaceControl::Transaction transaction(jniEnv);
                    if (transaction.IsValid()) {
                        transaction.Remove(context->surfaceControl->get()).Apply();
                    }
                }
            }

            context->Release();
            s_windowContexts.erase(it);
            LOGI("WindowCreator::Destroy completed for %p", nativeWindow);
        }

        static void EnsureVisible(ANativeActivity *activity, ANativeWindow *nativeWindow) {
            if (!activity || !activity->vm || !nativeWindow) return;
            auto it = s_windowContexts.find(nativeWindow);
            if (it == s_windowContexts.end()) return;

            auto &context = it->second;
            if (!context || !context->surfaceControl || !context->surfaceControl->IsValid()) return;

            detail::jni::JNIEnvironment jniEnv(activity->vm);
            if (!jniEnv.IsValid()) return;

            detail::jni::ExceptionGuard guard(jniEnv);
            detail::framework::SurfaceControl::Transaction transaction(jniEnv);
            if (!transaction.IsValid()) return;

            jobject currentParent = detail::framework::SurfaceControl::GetParentSurfaceControl(jniEnv, activity);
            bool needReparent = false;

            if (currentParent && context->parentSurfaceControl && context->parentSurfaceControl->IsValid()) {
                if (!jniEnv->IsSameObject(currentParent, context->parentSurfaceControl->get())) {
                    needReparent = true;
                }
            } else if (currentParent && !context->parentSurfaceControl) {
                needReparent = true;
            }

            if (needReparent && currentParent) {
                LOGD("WindowCreator::EnsureVisible reparenting overlay %p", nativeWindow);
                transaction.SetParent(context->surfaceControl->get(), currentParent);
                context->parentSurfaceControl = std::make_unique<detail::jni::GlobalRef>(jniEnv, currentParent);
            }

            transaction.SetAlpha(context->surfaceControl->get(), 1.0f)
                       .SetLayer(context->surfaceControl->get(), 0x7FFFFFFE)
                       .Show(context->surfaceControl->get())
                       .Apply();

            if (currentParent) jniEnv->DeleteLocalRef(currentParent);
        }

        static bool SetHideFromCapture(ANativeActivity *activity, ANativeWindow *nativeWindow, bool hide) {
            if (!activity || !activity->vm || !nativeWindow) return false;
            auto it = s_windowContexts.find(nativeWindow);
            if (it == s_windowContexts.end()) return false;

            auto &context = it->second;
            if (!context || !context->surfaceControl || !context->surfaceControl->IsValid()) return false;

            detail::jni::JNIEnvironment jniEnv(activity->vm);
            if (!jniEnv.IsValid()) return false;

            detail::framework::SurfaceControl::Transaction transaction(jniEnv);
            if (transaction.IsValid()) {
                transaction.SetHideFromCapture(context->surfaceControl->get(), hide).Apply();
                LOGI("WindowCreator::SetHideFromCapture(%s) applied successfully", hide ? "true" : "false");
                return true;
            }

            return false;
        }

    private:
        inline static std::unordered_map<ANativeWindow *, std::unique_ptr<detail::WindowContext>> s_windowContexts;
    };

}
