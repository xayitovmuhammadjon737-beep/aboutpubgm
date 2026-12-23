#pragma once

#include "../helper/Rect.h"
#include "../../vendor/imgui/imgui.h"

namespace CornerBox {

    void Box4Line(ImDrawList *draw, float thicc, int x, int y, int w, int h, ImU32 color);

    void DrawCornerBox(
        ImDrawList *draw,
        float x, float y, float w, float h,
        ImU32 color,
        float thickness = 2.0f,
        float cornerSize = 0.0f,
        bool outline = true,
        ImU32 outlineColor = IM_COL32(0, 0, 0, 220)
    );

    void DrawCornerBox(
        ImDrawList *draw,
        const Rect &rect,
        ImU32 color,
        float thickness = 2.0f,
        float cornerSize = 0.0f,
        bool outline = true,
        ImU32 outlineColor = IM_COL32(0, 0, 0, 220)
    );

    void DrawBoldTextWithStroke(
        ImDrawList *d,
        ImFont *font,
        float size,
        ImVec2 pos,
        ImU32 col,
        const char *text
    );

}                       
