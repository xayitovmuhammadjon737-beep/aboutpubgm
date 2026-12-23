#include "combo.h"
#include "../style.h"
#include "imgui_internal.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <unordered_map>
#include <vector>

namespace UI::Widgets {

    bool Combo(
        const char *label,
        int *currentItem,
        const char *const items[],
        int itemsCount
    ) {
        ImGuiWindow *window = ImGui::GetCurrentWindow();
        if (window->SkipItems) {
            return false;
        }

        const ImGuiID id = window->GetID(label);
        const char *labelEnd = ImGui::FindRenderedTextEnd(label);
        const bool hasLabel = (labelEnd > label);
        const ImVec2 labelSize = hasLabel ? ImGui::CalcTextSize(label, labelEnd) : ImVec2(0.0f, 0.0f);

        const float scale = UI::Style::GetScale();
        const float boxW = (std::max)(ImGui::GetContentRegionAvail().x, 120.0f * scale);
        const float boxH = 32.0f * scale;
        const float labelGap = hasLabel ? 5.0f * scale : 0.0f;
        const float totalH = (hasLabel ? labelSize.y + labelGap : 0.0f) + boxH;

        const ImVec2 pos = window->DC.CursorPos;
        const ImRect totalBb(pos, ImVec2(pos.x + boxW, pos.y + totalH));

        ImGui::ItemSize(totalBb);
        if (!ImGui::ItemAdd(totalBb, id)) {
            return false;
        }

        const float boxY = pos.y + (hasLabel ? labelSize.y + labelGap : 0.0f);
        const ImVec2 boxMin(pos.x, boxY);
        const ImVec2 boxMax(pos.x + boxW, boxY + boxH);
        const ImRect boxBb(boxMin, boxMax);

        bool hovered = false;
        bool held = false;
        const bool pressed = ImGui::ButtonBehavior(boxBb, id, &hovered, &held);

        struct AnimState {
            bool  wantOpen     = false;
            float hover        = 0.0f;
            float open         = 0.0f;
            float selIndex     = 0.0f;
            float previewAlpha = 1.0f;
            int   prevItem     = -1;
            bool  initialized  = false;
            std::vector<float> itemHover;
        };
        static std::unordered_map<ImGuiID, AnimState> s_states;
        AnimState &anim = s_states[id];

        if (!anim.initialized) {
            anim.selIndex = (currentItem != nullptr && *currentItem >= 0) ? static_cast<float>(*currentItem) : 0.0f;
            anim.initialized = true;
        }
        if (static_cast<int>(anim.itemHover.size()) != itemsCount) {
            anim.itemHover.assign((std::max)(itemsCount, 0), 0.0f);
        }

        if (pressed) {
            anim.wantOpen = !anim.wantOpen;
        }

        const float dt = std::clamp(ImGui::GetIO().DeltaTime, 0.0f, 0.05f);
        const float smooth = 1.0f - std::exp(-16.0f * dt);
        const float fadeSmooth = 1.0f - std::exp(-8.5f * dt);

        anim.hover += (((hovered || anim.wantOpen) ? 1.0f : 0.0f) - anim.hover) * smooth;
        anim.open  += ((anim.wantOpen ? 1.0f : 0.0f) - anim.open) * smooth;
        anim.previewAlpha += (1.0f - anim.previewAlpha) * fadeSmooth;
        if (anim.previewAlpha > 0.995f) {
            anim.previewAlpha = 1.0f;
            anim.prevItem = -1;
        }

        const float targetSel = (currentItem != nullptr && *currentItem >= 0) ? static_cast<float>(*currentItem) : 0.0f;
        anim.selIndex += (targetSel - anim.selIndex) * smooth;

        ImDrawList *drawList = window->DrawList;

                                    
        if (hasLabel) {
            const float active = (std::max)(anim.open, anim.hover * 0.7f);
            const int tR = static_cast<int>(161.0f + (228.0f - 161.0f) * active);
            const int tG = static_cast<int>(161.0f + (228.0f - 161.0f) * active);
            const int tB = static_cast<int>(170.0f + (231.0f - 170.0f) * active);
            drawList->AddText(pos, IM_COL32(tR, tG, tB, 255), label, labelEnd);
        }

                                             
        const int bgR = static_cast<int>(24.0f + (31.0f - 24.0f) * anim.hover);
        const int bgG = static_cast<int>(24.0f + (31.0f - 24.0f) * anim.hover);
        const int bgB = static_cast<int>(27.0f + (35.0f - 27.0f) * anim.hover);
        drawList->AddRectFilled(boxMin, boxMax, IM_COL32(bgR, bgG, bgB, 255), 6.0f);

                                         
        const float bdFactor = (std::max)(anim.open, anim.hover * 0.65f);
        const int bdR = static_cast<int>(39.0f + (82.0f - 39.0f) * bdFactor);
        const int bdG = static_cast<int>(39.0f + (82.0f - 39.0f) * bdFactor);
        const int bdB = static_cast<int>(42.0f + (91.0f - 42.0f) * bdFactor);
        drawList->AddRect(boxMin, boxMax, IM_COL32(bdR, bdG, bdB, 255), 6.0f, 0, 1.0f);

                                                              
        const char *preview = "";
        if (currentItem != nullptr && items != nullptr && *currentItem >= 0 && *currentItem < itemsCount) {
            preview = items[*currentItem];
        }

        drawList->PushClipRect(boxMin, ImVec2(boxMax.x - 28.0f * scale, boxMax.y), true);

        if (anim.previewAlpha < 0.995f && items != nullptr && anim.prevItem >= 0 && anim.prevItem < itemsCount) {
            const char *prevText = (items[anim.prevItem] != nullptr) ? items[anim.prevItem] : "";
            const ImVec2 prevSize = ImGui::CalcTextSize(prevText);
            const float outSlide = -anim.previewAlpha * 4.0f * scale;
            const ImVec2 prevPos(boxMin.x + 12.0f * scale, boxMin.y + (boxH - prevSize.y) * 0.5f + outSlide);
            const int outAlpha = static_cast<int>(std::clamp(1.0f - anim.previewAlpha, 0.0f, 1.0f) * 255.0f);
            if (outAlpha > 0) {
                drawList->AddText(prevPos, IM_COL32(228, 228, 231, outAlpha), prevText);
            }
        }

        const ImVec2 previewSize = ImGui::CalcTextSize(preview);
        const float previewSlide = (1.0f - anim.previewAlpha) * 4.0f * scale;
        const ImVec2 previewPos(boxMin.x + 12.0f * scale, boxMin.y + (boxH - previewSize.y) * 0.5f + previewSlide);
        const int prevAlpha = static_cast<int>(std::clamp(anim.previewAlpha, 0.0f, 1.0f) * 255.0f);
        drawList->AddText(previewPos, IM_COL32(228, 228, 231, prevAlpha), preview);
        drawList->PopClipRect();

                                    
        const ImVec2 chevCenter(boxMax.x - 16.0f * scale, boxMin.y + boxH * 0.5f);
        const float chevHalfW = 4.0f * scale;
        const float chevHalfH = 2.0f * scale * (1.0f - 2.0f * anim.open);
        const int chR = static_cast<int>(113.0f + (212.0f - 113.0f) * anim.hover);
        const int chG = static_cast<int>(113.0f + (212.0f - 113.0f) * anim.hover);
        const int chB = static_cast<int>(122.0f + (216.0f - 122.0f) * anim.hover);
        const ImU32 chevCol = IM_COL32(chR, chG, chB, 255);

        const ImVec2 cLeft(chevCenter.x - chevHalfW, chevCenter.y - chevHalfH);
        const ImVec2 cMid(chevCenter.x, chevCenter.y + chevHalfH);
        const ImVec2 cRight(chevCenter.x + chevHalfW, chevCenter.y - chevHalfH);
        drawList->AddLine(cLeft, cMid, chevCol, 1.5f);
        drawList->AddLine(cMid, cRight, chevCol, 1.5f);

                                                    
        bool valueChanged = false;
        if ((anim.wantOpen || anim.open > 0.01f) && itemsCount > 0) {
            const float padY = 6.0f * scale;
            const float itemH = 28.0f * scale;
            const float targetH = padY * 2.0f + itemsCount * itemH;
            const float openClamped = std::clamp(anim.open, 0.0f, 1.0f);
            const float currentH = (std::max)(2.0f, targetH * openClamped);
            const float dropY = boxMax.y + 4.0f * scale - (1.0f - openClamped) * 4.0f * scale;

            char dropId[64];
            std::snprintf(dropId, sizeof(dropId), "##combo_drop_%u", id);

            ImGui::SetNextWindowPos(ImVec2(boxMin.x, dropY), ImGuiCond_Always);
            ImGui::SetNextWindowSize(ImVec2(boxW, currentH), ImGuiCond_Always);
            ImGui::SetNextWindowBgAlpha(openClamped);

            ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.086f, 0.086f, 0.094f, 1.00f));           
            ImGui::PushStyleColor(ImGuiCol_Border,   ImVec4(0.153f, 0.153f, 0.165f, 1.00f));           
            ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,   6.0f * scale);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,    ImVec2(6.0f * scale, padY));
            ImGui::PushStyleVar(ImGuiStyleVar_Alpha,            openClamped);

            const ImGuiWindowFlags dropFlags =
                ImGuiWindowFlags_NoDecoration |
                ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoScrollWithMouse |
                ImGuiWindowFlags_NoFocusOnAppearing;

            if (ImGui::Begin(dropId, nullptr, dropFlags)) {
                ImGui::BringWindowToDisplayFront(ImGui::GetCurrentWindow());

                ImDrawList *popDraw = ImGui::GetWindowDrawList();
                const ImVec2 listStart = ImGui::GetCursorScreenPos();
                const float itemW = ImGui::GetContentRegionAvail().x;
                const int dropAlpha = static_cast<int>(openClamped * 255.0f);

                                                    
                const float selY = listStart.y + anim.selIndex * itemH;
                popDraw->AddRectFilled(
                    ImVec2(listStart.x, selY),
                    ImVec2(listStart.x + itemW, selY + itemH),
                    IM_COL32(34, 34, 38, dropAlpha),           
                    5.0f
                );

                for (int i = 0; i < itemsCount; ++i) {
                    const bool isSelected = (currentItem != nullptr && *currentItem == i);
                    const ImVec2 itemPos(listStart.x, listStart.y + i * itemH);
                    const ImVec2 itemMax(itemPos.x + itemW, itemPos.y + itemH);
                    const ImRect itemBb(itemPos, itemMax);

                    ImGui::SetCursorScreenPos(itemPos);
                    char itemId[32];
                    std::snprintf(itemId, sizeof(itemId), "##combo_item_%d", i);
                    const ImGuiID itemImId = ImGui::GetCurrentWindow()->GetID(itemId);
                    ImGui::ItemSize(itemBb);
                    bool itemHovered = false;
                    bool itemHeld = false;
                    bool itemPressed = false;
                    if (ImGui::ItemAdd(itemBb, itemImId)) {
                        itemPressed = ImGui::ButtonBehavior(
                            itemBb,
                            itemImId,
                            &itemHovered,
                            &itemHeld,
                            ImGuiButtonFlags_PressedOnClick
                        );
                    }
                    if (itemPressed) {
                        if (currentItem != nullptr && *currentItem != i) {
                            anim.prevItem = *currentItem;
                            *currentItem = i;
                            anim.previewAlpha = 0.0f;
                            valueChanged = true;
                        }
                        anim.wantOpen = false;
                    }

                    anim.itemHover[i] += ((itemHovered ? 1.0f : 0.0f) - anim.itemHover[i]) * smooth;

                    if (anim.itemHover[i] > 0.01f && !isSelected) {
                        const int hovAlpha = static_cast<int>(anim.itemHover[i] * openClamped * 200.0f);
                        popDraw->AddRectFilled(itemPos, itemMax, IM_COL32(28, 28, 32, hovAlpha), 5.0f);
                    }

                    const float textFocus = isSelected ? 1.0f : anim.itemHover[i];
                    const int itR = static_cast<int>(161.0f + (228.0f - 161.0f) * textFocus);
                    const int itG = static_cast<int>(161.0f + (228.0f - 161.0f) * textFocus);
                    const int itB = static_cast<int>(170.0f + (231.0f - 170.0f) * textFocus);

                    const char *itemText = (items[i] != nullptr) ? items[i] : "";
                    const ImVec2 textSize = ImGui::CalcTextSize(itemText);
                    const ImVec2 textPos(itemPos.x + 10.0f * scale, itemPos.y + (itemH - textSize.y) * 0.5f);
                    popDraw->AddText(textPos, IM_COL32(itR, itG, itB, dropAlpha), itemText);
                }

                                                        
                popDraw->AddCircleFilled(
                    ImVec2(listStart.x + itemW - 12.0f * scale, selY + itemH * 0.5f),
                    2.5f * scale,
                    IM_COL32(228, 228, 231, dropAlpha),
                    12
                );

                const bool dropHovered = ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByPopup) ||
                                         ImGui::GetCurrentWindow()->Rect().Contains(ImGui::GetIO().MousePos);
                if (anim.wantOpen && !hovered && !dropHovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                    anim.wantOpen = false;
                }
                if (anim.wantOpen && ImGui::IsKeyPressed(ImGuiKey_Escape)) {
                    anim.wantOpen = false;
                }
            }
            ImGui::End();

            ImGui::PopStyleVar(4);
            ImGui::PopStyleColor(2);
        }

        return valueChanged;
    }

}
