#pragma once

#include "imgui.h"

namespace UI::Widgets {

    bool RadioButton(const char *label, bool active);
    bool RadioButton(const char *label, int *v, int vButton);

}
