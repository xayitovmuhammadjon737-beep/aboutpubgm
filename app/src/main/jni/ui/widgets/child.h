#pragma once

#include "imgui.h"

namespace UI::Widgets {

    bool BeginChild(
        const char *label,
        const ImVec2 &size = ImVec2(0.0f, 0.0f),
        bool showHeader = true,
        bool smoothScroll = true,
        ImGuiWindowFlags flags = ImGuiWindowFlags_None
    );

    void EndChild();

}
