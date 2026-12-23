#pragma once

#include "../../vendor/imgui/imgui.h"

namespace UI {

    class Style {
    public:
        static void ApplyDefaultTheme(float scale = 1.0f);
        static float GetScale() { return s_scale; }

    private:
        inline static float s_scale = 1.0f;
    };

}
