#include "input_hook.h"
#include "../hooks/dobby/dobby.h"
#include "../overlay/overlay.h"
#include "../utils/log.h"

#include <android/input.h>
#include <atomic>

namespace {
    std::atomic<bool> s_initImGui{false};
    int (*orig_onInputEvent)(AInputQueue *queue, AInputEvent **event) = nullptr;

    int _onInputEvent(AInputQueue *queue, AInputEvent **event) {
        if (!orig_onInputEvent) return -1;
        int result = orig_onInputEvent(queue, event);
        if (result >= 0 && s_initImGui.load() && event && *event) {
            if (AInputEvent_getType(*event) == AINPUT_EVENT_TYPE_MOTION) {
                ImGui_SetTouchEvent(
                    AMotionEvent_getAction(*event),
                    AMotionEvent_getX(*event, 0),
                    AMotionEvent_getY(*event, 0)
                );
            }
        }
        return result;
    }
}

namespace Core {

    void InputHook::SetImGuiReady(bool ready) {
        s_initImGui.store(ready);
    }

    bool InputHook::IsImGuiReady() {
        return s_initImGui.load();
    }

    bool InputHook::Install() {
        if (orig_onInputEvent) return true;
        void *target = DobbySymbolResolver("libandroid.so", "AInputQueue_getEvent");
        if (!target) {
            LOGE("InputHook: AInputQueue_getEvent not found");
            return false;
        }
        int ret = DobbyHook(target, reinterpret_cast<void *>(_onInputEvent), reinterpret_cast<void **>(&orig_onInputEvent));
        if (ret != 0 || !orig_onInputEvent) {
            LOGE("InputHook: DobbyHook failed (%d)", ret);
            return false;
        }
        return true;
    }

}
