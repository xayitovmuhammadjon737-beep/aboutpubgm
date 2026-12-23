#include "radiobutton.h"
#include "../style.h"
#include "imgui_internal.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace UI::Widgets {

    bool RadioButton(const char *label, bool active) {
        ImGuiWindow *window = ImGui::GetCurrentWindow();
        if (window->SkipItems) {
            return false;
        }

        const ImGuiID id = window->GetID(label);
        const char *labelEnd = ImGui::FindRenderedTextEnd(label);
        const ImVec2 labelSize = (labelEnd > label) ? ImGui::CalcTextSize(label, labelEnd) : ImVec2(0.0f, 0.0f);

        const float scale = UI::Style::GetScale();
        const float circleSize = 18.0f * scale;
        const float radius = circleSize * 0.5f;
        const float gap = (labelSize.x > 0.0f) ? 10.0f * scale : 0.0f;
        const float rowHeight = (std::max)(circleSize, labelSize.y);
        const ImVec2 totalSize(circleSize + gap + labelSize.x, rowHeight);

        const ImVec2 pos = window->DC.CursorPos;
        const ImRect totalBb(pos, ImVec2(pos.x + totalSize.x, pos.y + totalSize.y));

        ImGui::ItemSize(totalBb);
        if (!ImGui::ItemAdd(totalBb, id)) {
            return false;
        }

        bool hovered = false;
        bool held = false;
        const bool pressed = ImGui::ButtonBehavior(totalBb, id, &hovered, &held);

        struct AnimState {
            float select = 0.0f;
            float hover  = 0.0f;
        };
        static std::unordered_map<ImGuiID, AnimState> s_states;
        auto [it, inserted] = s_states.try_emplace(id);
        if (inserted) {
            it->second.select = active ? 1.0f : 0.0f;
        }

        const float dt = std::clamp(ImGui::GetIO().DeltaTime, 0.0f, 0.05f);
        const float smooth = 1.0f - std::exp(-16.0f * dt);

        it->second.select += ((active ? 1.0f : 0.0f) - it->second.select) * smooth;
        it->second.hover  += ((hovered ? 1.0f : 0.0f) - it->second.hover) * smooth;

        const float s = it->second.select;
        const float h = it->second.hover;

        ImDrawList *drawList = window->DrawList;
        const ImVec2 center(pos.x + radius, pos.y + rowHeight * 0.5f);

                                                        
        const int bgR = static_cast<int>(24.0f + (31.0f - 24.0f) * h);
        const int bgG = static_cast<int>(24.0f + (31.0f - 24.0f) * h);
        const int bgB = static_cast<int>(27.0f + (35.0f - 27.0f) * h);
        drawList->AddCircleFilled(center, radius, IM_COL32(bgR, bgG, bgB, 255), 24);

                                                                              
        const float bdOffR = 46.0f + (82.0f - 46.0f) * h;
        const float bdOffG = 46.0f + (82.0f - 46.0f) * h;
        const float bdOffB = 51.0f + (91.0f - 51.0f) * h;
        const int bdR = static_cast<int>(bdOffR + (228.0f - bdOffR) * s);
        const int bdG = static_cast<int>(bdOffG + (228.0f - bdOffG) * s);
        const int bdB = static_cast<int>(bdOffB + (231.0f - bdOffB) * s);
        drawList->AddCircle(center, radius, IM_COL32(bdR, bdG, bdB, 255), 24, 1.0f);

                                                
        if (s > 0.02f) {
            const float dotRadius = 4.5f * scale * s;
            const int dotAlpha = static_cast<int>(std::clamp(s, 0.0f, 1.0f) * 255.0f);
            drawList->AddCircleFilled(center, dotRadius, IM_COL32(228, 228, 231, dotAlpha), 20);
        }

                                    
        if (labelEnd > label) {
            const float textActive = (std::max)(s, h * 0.7f);
            const int tR = static_cast<int>(161.0f + (228.0f - 161.0f) * textActive);
            const int tG = static_cast<int>(161.0f + (228.0f - 161.0f) * textActive);
            const int tB = static_cast<int>(170.0f + (231.0f - 170.0f) * textActive);

            const ImVec2 textPos(pos.x + circleSize + gap, pos.y + (rowHeight - labelSize.y) * 0.5f);
            drawList->AddText(textPos, IM_COL32(tR, tG, tB, 255), label, labelEnd);
        }

        return pressed;
    }

    bool RadioButton(const char *label, int *v, int vButton) {
        const bool pressed = RadioButton(label, (v != nullptr) && (*v == vButton));
        if (pressed && v != nullptr) {
            *v = vButton;
        }
        return pressed;
    }

}
