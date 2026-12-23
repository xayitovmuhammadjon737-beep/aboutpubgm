#include "checkbox.h"
#include "../style.h"
#include "imgui_internal.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace UI::Widgets {

    bool Checkbox(const char *label, bool *v) {
        ImGuiWindow *window = ImGui::GetCurrentWindow();
        if (window->SkipItems) {
            return false;
        }

        const ImGuiID id = window->GetID(label);
        const char *labelEnd = ImGui::FindRenderedTextEnd(label);
        const ImVec2 labelSize = (labelEnd > label) ? ImGui::CalcTextSize(label, labelEnd) : ImVec2(0.0f, 0.0f);

        const float scale = UI::Style::GetScale();
        const float boxSize = 18.0f * scale;
        const float gap = (labelSize.x > 0.0f) ? 10.0f * scale : 0.0f;
        const float rowHeight = (std::max)(boxSize, labelSize.y);
        const ImVec2 totalSize(boxSize + gap + labelSize.x, rowHeight);

        const ImVec2 pos = window->DC.CursorPos;
        const ImRect totalBb(pos, ImVec2(pos.x + totalSize.x, pos.y + totalSize.y));

        ImGui::ItemSize(totalBb);
        if (!ImGui::ItemAdd(totalBb, id)) {
            return false;
        }

        bool hovered = false;
        bool held = false;
        const bool pressed = ImGui::ButtonBehavior(totalBb, id, &hovered, &held);
        if (pressed && v != nullptr) {
            *v = !(*v);
        }

        struct AnimState {
            float check = 0.0f;
            float hover = 0.0f;
        };
        static std::unordered_map<ImGuiID, AnimState> s_states;
        auto [it, inserted] = s_states.try_emplace(id);
        if (inserted && v != nullptr) {
            it->second.check = *v ? 1.0f : 0.0f;
        }

        const float dt = std::clamp(ImGui::GetIO().DeltaTime, 0.0f, 0.05f);
        const float smooth = 1.0f - std::exp(-16.0f * dt);

        const bool checked = (v != nullptr) && *v;
        it->second.check += ((checked ? 1.0f : 0.0f) - it->second.check) * smooth;
        it->second.hover += ((hovered ? 1.0f : 0.0f) - it->second.hover) * smooth;

        const float c = it->second.check;
        const float h = it->second.hover;

        ImDrawList *drawList = window->DrawList;
        const float boxY = pos.y + (rowHeight - boxSize) * 0.5f;
        const ImVec2 boxMin(pos.x, boxY);
        const ImVec2 boxMax(pos.x + boxSize, boxY + boxSize);

                                                                      
        const float bgOffR = 24.0f + (31.0f - 24.0f) * h;
        const float bgOffG = 24.0f + (31.0f - 24.0f) * h;
        const float bgOffB = 27.0f + (35.0f - 27.0f) * h;
        const int bgR = static_cast<int>(bgOffR + (228.0f - bgOffR) * c);
        const int bgG = static_cast<int>(bgOffG + (228.0f - bgOffG) * c);
        const int bgB = static_cast<int>(bgOffB + (231.0f - bgOffB) * c);
        drawList->AddRectFilled(boxMin, boxMax, IM_COL32(bgR, bgG, bgB, 255), 5.0f);

                                                                  
        const float bdOffR = 46.0f + (82.0f - 46.0f) * h;
        const float bdOffG = 46.0f + (82.0f - 46.0f) * h;
        const float bdOffB = 51.0f + (91.0f - 51.0f) * h;
        const int bdR = static_cast<int>(bdOffR + (228.0f - bdOffR) * c);
        const int bdG = static_cast<int>(bdOffG + (228.0f - bdOffG) * c);
        const int bdB = static_cast<int>(bdOffB + (231.0f - bdOffB) * c);
        drawList->AddRect(boxMin, boxMax, IM_COL32(bdR, bdG, bdB, 255), 5.0f, 0, 1.0f);

                    
        if (c > 0.02f) {
            const float pad = boxSize * 0.26f;
            const ImVec2 p1(boxMin.x + pad, boxMin.y + boxSize * 0.52f);
            const ImVec2 p2(boxMin.x + boxSize * 0.44f, boxMax.y - pad);
            const ImVec2 p3(boxMax.x - pad, boxMin.y + pad + 1.0f);

            const int checkAlpha = static_cast<int>(std::clamp(c, 0.0f, 1.0f) * 255.0f);
            const ImU32 checkCol = IM_COL32(18, 18, 20, checkAlpha);

            const float seg1 = std::clamp(c * 2.0f, 0.0f, 1.0f);
            const float seg2 = std::clamp((c - 0.5f) * 2.0f, 0.0f, 1.0f);

            const ImVec2 p1End(p1.x + (p2.x - p1.x) * seg1, p1.y + (p2.y - p1.y) * seg1);
            drawList->AddLine(p1, p1End, checkCol, 1.8f);

            if (seg2 > 0.0f) {
                const ImVec2 p2End(p2.x + (p3.x - p2.x) * seg2, p2.y + (p3.y - p2.y) * seg2);
                drawList->AddLine(p2, p2End, checkCol, 1.8f);
            }
        }

                                    
        if (labelEnd > label) {
            const float textActive = (std::max)(c, h * 0.7f);
            const int tR = static_cast<int>(161.0f + (228.0f - 161.0f) * textActive);
            const int tG = static_cast<int>(161.0f + (228.0f - 161.0f) * textActive);
            const int tB = static_cast<int>(170.0f + (231.0f - 170.0f) * textActive);

            const ImVec2 textPos(pos.x + boxSize + gap, pos.y + (rowHeight - labelSize.y) * 0.5f);
            drawList->AddText(textPos, IM_COL32(tR, tG, tB, 255), label, labelEnd);
        }

        return pressed;
    }

}

///Link all channels -> @AboutPubgM  

//Link all channels -> @AboutPubgM  

//Link all channels -> @AboutPubgM  