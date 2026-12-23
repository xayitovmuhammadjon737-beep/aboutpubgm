#include "esp_draw.h"

namespace CornerBox {

    void Box4Line(ImDrawList *draw, float thicc, int x, int y, int w, int h, ImU32 color) {
        if (!draw) return;
        int iw = w / 3;
        int ih = h / 5;

        draw->AddLine(ImVec2(x, y), ImVec2(x + iw, y), color, thicc);
        draw->AddLine(ImVec2(x, y), ImVec2(x, y + ih), color, thicc);

        draw->AddLine(ImVec2(x + w - iw, y), ImVec2(x + w, y), color, thicc);
        draw->AddLine(ImVec2(x + w - 1, y), ImVec2(x + w - 1, y + ih), color, thicc);

        draw->AddLine(ImVec2(x, y + h), ImVec2(x + iw, y + h), color, thicc);
        draw->AddLine(ImVec2(x, y + h - ih), ImVec2(x, y + h), color, thicc);

        draw->AddLine(ImVec2(x + w - iw, y + h), ImVec2(x + w, y + h), color, thicc);
        draw->AddLine(ImVec2(x + w - 1, y + h - ih), ImVec2(x + w - 1, y + h), color, thicc);
    }

    void DrawCornerBox(
        ImDrawList *draw,
        float x, float y, float w, float h,
        ImU32 color,
        float thickness,
        float cornerSize,
        bool outline,
        ImU32 outlineColor
    ) {
        if (!draw || w <= 0.0f || h <= 0.0f) return;

        float cs = (cornerSize > 0.0f) ? cornerSize : (w * 0.25f);
        if (cs > w * 0.5f) cs = w * 0.5f;
        if (cs > h * 0.5f) cs = h * 0.5f;

        if (outline) {
            draw->AddLine(ImVec2(x, y), ImVec2(x + cs, y), outlineColor, thickness + 1.6f);
            draw->AddLine(ImVec2(x, y), ImVec2(x, y + cs), outlineColor, thickness + 1.6f);
            draw->AddLine(ImVec2(x + w, y), ImVec2(x + w - cs, y), outlineColor, thickness + 1.6f);
            draw->AddLine(ImVec2(x + w, y), ImVec2(x + w, y + cs), outlineColor, thickness + 1.6f);
            draw->AddLine(ImVec2(x, y + h), ImVec2(x + cs, y + h), outlineColor, thickness + 1.6f);
            draw->AddLine(ImVec2(x, y + h), ImVec2(x, y + h - cs), outlineColor, thickness + 1.6f);
            draw->AddLine(ImVec2(x + w, y + h), ImVec2(x + w - cs, y + h), outlineColor, thickness + 1.6f);
            draw->AddLine(ImVec2(x + w, y + h), ImVec2(x + w, y + h - cs), outlineColor, thickness + 1.6f);
        }

        draw->AddLine(ImVec2(x, y), ImVec2(x + cs, y), color, thickness);
        draw->AddLine(ImVec2(x, y), ImVec2(x, y + cs), color, thickness);
        draw->AddLine(ImVec2(x + w, y), ImVec2(x + w - cs, y), color, thickness);
        draw->AddLine(ImVec2(x + w, y), ImVec2(x + w, y + cs), color, thickness);
        draw->AddLine(ImVec2(x, y + h), ImVec2(x + cs, y + h), color, thickness);
        draw->AddLine(ImVec2(x, y + h), ImVec2(x, y + h - cs), color, thickness);
        draw->AddLine(ImVec2(x + w, y + h), ImVec2(x + w - cs, y + h), color, thickness);
        draw->AddLine(ImVec2(x + w, y + h), ImVec2(x + w, y + h - cs), color, thickness);
    }

    void DrawCornerBox(
        ImDrawList *draw,
        const Rect &rect,
        ImU32 color,
        float thickness,
        float cornerSize,
        bool outline,
        ImU32 outlineColor
    ) {
        DrawCornerBox(draw, rect.x, rect.y, rect.width, rect.height, color, thickness, cornerSize, outline, outlineColor);
    }

    void DrawBoldTextWithStroke(
        ImDrawList *d,
        ImFont *font,
        float size,
        ImVec2 pos,
        ImU32 col,
        const char *text
    ) {
        if (!text || !d) return;
        ImFont *f = font ? font : ImGui::GetFont();
        d->AddText(f, size, ImVec2(pos.x - 1.0f, pos.y - 1.0f), IM_COL32(0, 0, 0, 255), text);
        d->AddText(f, size, ImVec2(pos.x + 1.0f, pos.y - 1.0f), IM_COL32(0, 0, 0, 255), text);
        d->AddText(f, size, ImVec2(pos.x - 1.0f, pos.y + 1.0f), IM_COL32(0, 0, 0, 255), text);
        d->AddText(f, size, ImVec2(pos.x + 1.0f, pos.y + 1.0f), IM_COL32(0, 0, 0, 255), text);
        d->AddText(f, size, pos, col, text);
        d->AddText(f, size, ImVec2(pos.x + 0.6f, pos.y), col, text);
    }

}                       
