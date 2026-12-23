#pragma once

#include <android/input.h>

namespace Core {

    class InputHook {
    public:
        static bool Install();
        static void SetImGuiReady(bool ready);
        static bool IsImGuiReady();
    };

}
