#include "segmented.h"
#include "../style.h"
#include "imgui_internal.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <unordered_map>
#include <vector>

namespace UI::Widgets {

    bool Segmented(
        const char *label,
        int *currentItem,
        const char *const items[],
        int itemsCount
    ) {
        ImGuiWindow *window = ImGui::GetCurrentWindow();
        if (window->SkipItems || itemsCount <= 0) {
            return false;
        }

        const ImGuiID id = window->GetID(label);
        const char *labelEnd = ImGui::FindRenderedTextEnd(label);
        const bool hasLabel = (labelEnd > label);
        const ImVec2 labelSize = hasLabel ? ImGui::CalcTextSize(label, labelEnd) : ImVec2(0.0f, 0.0f);

        const float scale = UI::Style::GetScale();
        const float totalW = (std::max)(ImGui::GetContentRegionAvail().x, 120.0f * scale);
        const float barH = 32.0f * scale;
        const float labelGap = hasLabel ? 5.0f * scale : 0.0f;
        const float totalH = (hasLabel ? labelSize.y + labelGap : 0.0f) + barH;

        const ImVec2 pos = window->DC.CursorPos;
        const ImRect totalBb(pos, ImVec2(pos.x + totalW, pos.y + totalH));

        ImGui::ItemSize(totalBb);
        if (!ImGui::ItemAdd(totalBb, id)) {
            return false;
        }

        struct AnimState {
            float selIndex    = 0.0f;
            float hover       = 0.0f;
            bool  initialized = false;
            std::vector<float> itemHover;
        };
        static std::unordered_map<ImGuiID, AnimState> s_states;
        AnimState &anim = s_states[id];

        if (!anim.initialized) {
            anim.selIndex = (currentItem != nullptr && *currentItem >= 0) ? static_cast<float>(*currentItem) : 0.0f;
            anim.initialized = true;
        }
        if (static_cast<int>(anim.itemHover.size()) != itemsCount) {
            anim.itemHover.assign(itemsCount, 0.0f);
        }

        const float dt = std::clamp(ImGui::GetIO().DeltaTime, 0.0f, 0.05f);
        const float smooth = 1.0f - std::exp(-16.0f * dt);

        const float targetSel = (currentItem != nullptr && *currentItem >= 0 && *currentItem < itemsCount)
            ? static_cast<float>(*currentItem)
            : 0.0f;
        anim.selIndex += (targetSel - anim.selIndex) * smooth;

        ImDrawList *drawList = window->DrawList;

        const float barY = pos.y + (hasLabel ? labelSize.y + labelGap : 0.0f);
        const ImVec2 barMin(pos.x, barY);
        const ImVec2 barMax(pos.x + totalW, barY + barH);

                                                  
        drawList->AddRectFilled(barMin, barMax, IM_COL32(20, 20, 22, 255), 7.0f);
        drawList->AddRect(barMin, barMax, IM_COL32(39, 39, 42, 255), 7.0f, 0, 1.0f);

        const float pad = 3.0f * scale;
        const float innerW = totalW - pad * 2.0f;
        const float innerH = barH - pad * 2.0f;
        const float segW = innerW / static_cast<float>(itemsCount);

                                                                     
        const float pillX = barMin.x + pad + anim.selIndex * segW;
        const ImVec2 pillMin(pillX, barMin.y + pad);
        const ImVec2 pillMax(pillX + segW, barMin.y + pad + innerH);
        drawList->AddRectFilled(pillMin, pillMax, IM_COL32(36, 36, 41, 255), 5.0f);
        drawList->AddRect(pillMin, pillMax, IM_COL32(52, 52, 58, 255), 5.0f, 0, 1.0f);

        bool valueChanged = false;
        bool anyHovered = false;

        for (int i = 0; i < itemsCount; ++i) {
            const ImVec2 segPos(barMin.x + pad + i * segW, barMin.y + pad);
            ImGui::SetCursorScreenPos(segPos);

            char segId[48];
            std::snprintf(segId, sizeof(segId), "##seg_%u_%d", id, i);
            if (ImGui::InvisibleButton(segId, ImVec2(segW, innerH))) {
                if (currentItem != nullptr && *currentItem != i) {
                    *currentItem = i;
                    valueChanged = true;
                }
            }

            const bool segHovered = ImGui::IsItemHovered();
            if (segHovered) {
                anyHovered = true;
            }
            anim.itemHover[i] += ((segHovered ? 1.0f : 0.0f) - anim.itemHover[i]) * smooth;

            const bool isSelected = (currentItem != nullptr && *currentItem == i);
            const float focus = isSelected ? 1.0f : (anim.itemHover[i] * 0.55f);
            const int tR = static_cast<int>(113.0f + (228.0f - 113.0f) * focus);
            const int tG = static_cast<int>(113.0f + (228.0f - 113.0f) * focus);
            const int tB = static_cast<int>(122.0f + (231.0f - 122.0f) * focus);

            const char *itemText = (items != nullptr && items[i] != nullptr) ? items[i] : "";
            const ImVec2 textSize = ImGui::CalcTextSize(itemText);
            const ImVec2 textPos(
                segPos.x + (segW - textSize.x) * 0.5f,
                segPos.y + (innerH - textSize.y) * 0.5f
            );
            drawList->AddText(textPos, IM_COL32(tR, tG, tB, 255), itemText);
        }

        anim.hover += ((anyHovered ? 1.0f : 0.0f) - anim.hover) * smooth;

        if (hasLabel) {
            const int lR = static_cast<int>(161.0f + (228.0f - 161.0f) * (anim.hover * 0.7f));
            const int lG = static_cast<int>(161.0f + (228.0f - 161.0f) * (anim.hover * 0.7f));
            const int lB = static_cast<int>(170.0f + (231.0f - 170.0f) * (anim.hover * 0.7f));
            drawList->AddText(pos, IM_COL32(lR, lG, lB, 255), label, labelEnd);
        }

        return valueChanged;
    }

}
