#include "toggle.h"
#include "../style.h"
#include "imgui_internal.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace UI::Widgets {

    bool Toggle(const char *label, bool *v) {
        ImGuiWindow *window = ImGui::GetCurrentWindow();
        if (window->SkipItems) {
            return false;
        }

        const ImGuiID id = window->GetID(label);
        const char *labelEnd = ImGui::FindRenderedTextEnd(label);
        const ImVec2 labelSize = (labelEnd > label) ? ImGui::CalcTextSize(label, labelEnd) : ImVec2(0.0f, 0.0f);

        const float scale = UI::Style::GetScale();
        const float trackW = 36.0f * scale;
        const float trackH = 20.0f * scale;
        const float rowHeight = (std::max)(trackH, labelSize.y);
        const float availW = ImGui::GetContentRegionAvail().x;
        const float totalW = (labelEnd > label) ? (std::max)(availW, labelSize.x + 12.0f * scale + trackW) : trackW;

        const ImVec2 pos = window->DC.CursorPos;
        const ImRect totalBb(pos, ImVec2(pos.x + totalW, pos.y + rowHeight));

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
            float toggle = 0.0f;
            float hover  = 0.0f;
        };
        static std::unordered_map<ImGuiID, AnimState> s_states;
        auto [it, inserted] = s_states.try_emplace(id);
        if (inserted && v != nullptr) {
            it->second.toggle = *v ? 1.0f : 0.0f;
        }

        const float dt = std::clamp(ImGui::GetIO().DeltaTime, 0.0f, 0.05f);
        const float smooth = 1.0f - std::exp(-16.0f * dt);

        const bool active = (v != nullptr) && *v;
        it->second.toggle += ((active ? 1.0f : 0.0f) - it->second.toggle) * smooth;
        it->second.hover  += ((hovered ? 1.0f : 0.0f) - it->second.hover) * smooth;

        const float t = it->second.toggle;
        const float h = it->second.hover;

        ImDrawList *drawList = window->DrawList;

                                                
        if (labelEnd > label) {
            const float textActive = (std::max)(t, h * 0.7f);
            const int tR = static_cast<int>(161.0f + (228.0f - 161.0f) * textActive);
            const int tG = static_cast<int>(161.0f + (228.0f - 161.0f) * textActive);
            const int tB = static_cast<int>(170.0f + (231.0f - 170.0f) * textActive);

            const ImVec2 textPos(pos.x, pos.y + (rowHeight - labelSize.y) * 0.5f);
            drawList->AddText(textPos, IM_COL32(tR, tG, tB, 255), label, labelEnd);
        }

                                           
        const float trackX = pos.x + totalW - trackW;
        const float trackY = pos.y + (rowHeight - trackH) * 0.5f;
        const ImVec2 trackMin(trackX, trackY);
        const ImVec2 trackMax(trackX + trackW, trackY + trackH);
        const float rounding = trackH * 0.5f;

                                                                 
        const float bgOffR = 28.0f + (36.0f - 28.0f) * h;
        const float bgOffG = 28.0f + (36.0f - 28.0f) * h;
        const float bgOffB = 32.0f + (41.0f - 32.0f) * h;
        const int bgR = static_cast<int>(bgOffR + (228.0f - bgOffR) * t);
        const int bgG = static_cast<int>(bgOffG + (228.0f - bgOffG) * t);
        const int bgB = static_cast<int>(bgOffB + (231.0f - bgOffB) * t);
        drawList->AddRectFilled(trackMin, trackMax, IM_COL32(bgR, bgG, bgB, 255), rounding);

                                                                   
        const float bdOffR = 46.0f + (82.0f - 46.0f) * h;
        const float bdOffG = 46.0f + (82.0f - 46.0f) * h;
        const float bdOffB = 51.0f + (91.0f - 51.0f) * h;
        const int bdR = static_cast<int>(bdOffR + (228.0f - bdOffR) * t);
        const int bdG = static_cast<int>(bdOffG + (228.0f - bdOffG) * t);
        const int bdB = static_cast<int>(bdOffB + (231.0f - bdOffB) * t);
        drawList->AddRect(trackMin, trackMax, IM_COL32(bdR, bdG, bdB, 255), rounding, 0, 1.0f);

                                                      
        const float knobRadius = 7.0f * scale;
        const float pad = 3.0f * scale + knobRadius;
        const float knobX = trackX + pad + t * (trackW - pad * 2.0f);
        const float knobY = trackY + trackH * 0.5f;

                                                                 
        const float knOffR = 113.0f + (161.0f - 113.0f) * h;
        const float knOffG = 113.0f + (161.0f - 113.0f) * h;
        const float knOffB = 122.0f + (170.0f - 122.0f) * h;
        const int knR = static_cast<int>(knOffR + (18.0f - knOffR) * t);
        const int knG = static_cast<int>(knOffG + (18.0f - knOffG) * t);
        const int knB = static_cast<int>(knOffB + (20.0f - knOffB) * t);
        drawList->AddCircleFilled(ImVec2(knobX, knobY), knobRadius, IM_COL32(knR, knG, knB, 255), 24);

        return pressed;
    }

}
