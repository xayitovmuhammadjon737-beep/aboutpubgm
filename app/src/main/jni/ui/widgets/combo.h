#pragma once

#include "imgui.h"

namespace UI::Widgets {

    bool Combo(
        const char *label,
        int *currentItem,
        const char *const items[],
        int itemsCount
    );

}
