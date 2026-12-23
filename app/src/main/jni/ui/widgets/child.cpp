#include "child.h"
#include "../fonts/font_loader.h"
#include "../style.h"
#include "imgui_internal.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <vector>

namespace UI::Widgets {

    namespace {

        struct ChildScrollState {
            float targetScrollY  = 0.0f;
            float currentScrollY = 0.0f;
            float barAlpha       = 0.0f;
            float barHover       = 0.0f;
            float activityTimer  = 0.0f;
            bool  dragging       = false;
            float dragOffsetY    = 0.0f;
            bool  initialized    = false;
        };

        std::unordered_map<ImGuiID, ChildScrollState> &GetScrollStates() {
            static std::unordered_map<ImGuiID, ChildScrollState> s_states;
            return s_states;
        }

        std::vector<bool> &GetSmoothStack() {
            static std::vector<bool> s_stack;
            return s_stack;
        }

    }             

    bool BeginChild(
        const char *label,
        const ImVec2 &size,
        bool showHeader,
        bool smoothScroll,
        ImGuiWindowFlags flags
    ) {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.071f, 0.071f, 0.078f, 1.00f));           
        ImGui::PushStyleColor(ImGuiCol_Border,  ImVec4(0.137f, 0.137f, 0.153f, 1.00f));           

        const float scale = UI::Style::GetScale();
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding,   8.0f * scale);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,   ImVec2(14.0f * scale, 12.0f * scale));

        ImGuiWindowFlags childFlags = flags;
        if (smoothScroll) {
            childFlags |= ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;
        }

        const bool open = ImGui::BeginChild(label, size, true, childFlags);
        GetSmoothStack().push_back(smoothScroll);

        if (open) {
            if (smoothScroll) {
                ImGuiWindow *child = ImGui::GetCurrentWindow();
                ChildScrollState &st = GetScrollStates()[child->ID];

                if (!st.initialized) {
                    st.targetScrollY  = child->Scroll.y;
                    st.currentScrollY = child->Scroll.y;
                    st.initialized    = true;
                }

                const float dt = std::clamp(ImGui::GetIO().DeltaTime, 0.0f, 0.05f);
                const float smooth = 1.0f - std::exp(-14.0f * dt);

                const bool hovered = ImGui::IsWindowHovered(
                    ImGuiHoveredFlags_ChildWindows | ImGuiHoveredFlags_AllowWhenBlockedByActiveItem
                );
                const float wheel = ImGui::GetIO().MouseWheel;
                if (hovered && wheel != 0.0f && child->ScrollMax.y > 0.0f) {
                    st.targetScrollY -= wheel * 44.0f;
                    st.activityTimer = 1.1f;
                }

                st.targetScrollY = std::clamp(st.targetScrollY, 0.0f, child->ScrollMax.y);
                st.currentScrollY += (st.targetScrollY - st.currentScrollY) * smooth;
                if (std::fabs(st.targetScrollY - st.currentScrollY) < 0.15f) {
                    st.currentScrollY = st.targetScrollY;
                }

                ImGui::SetScrollY(st.currentScrollY);
            }

            if (showHeader && label != nullptr && label[0] != '\0') {
                const char *displayEnd = ImGui::FindRenderedTextEnd(label);
                if (displayEnd > label) {
                    ImFont *mediumFont = FontLoader::GetMediumFont();
                    if (mediumFont) {
                        ImGui::PushFont(mediumFont);
                    }

                    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.831f, 0.831f, 0.847f, 1.00f));           
                    ImGui::TextUnformatted(label, displayEnd);
                    ImGui::PopStyleColor();

                    if (mediumFont) {
                        ImGui::PopFont();
                    }

                    const ImVec2 lineStart = ImGui::GetCursorScreenPos();
                    const float availW = ImGui::GetContentRegionAvail().x;
                    ImGui::GetWindowDrawList()->AddLine(
                        ImVec2(lineStart.x, lineStart.y + 2.0f * scale),
                        ImVec2(lineStart.x + availW, lineStart.y + 2.0f * scale),
                        IM_COL32(35, 35, 39, 255),           
                        1.0f
                    );

                    ImGui::Dummy(ImVec2(0.0f, 8.0f * scale));
                }
            }
        }

        return open;
    }

    void EndChild() {
        auto &stack = GetSmoothStack();
        const bool smoothScroll = !stack.empty() ? stack.back() : false;
        if (!stack.empty()) {
            stack.pop_back();
        }

        if (smoothScroll) {
            ImGuiWindow *child = ImGui::GetCurrentWindow();
            ChildScrollState &st = GetScrollStates()[child->ID];

            const float dt = std::clamp(ImGui::GetIO().DeltaTime, 0.0f, 0.05f);
            const float fadeSmooth = 1.0f - std::exp(-12.0f * dt);

            st.activityTimer = (std::max)(0.0f, st.activityTimer - dt);

            const float maxScroll = child->ScrollMax.y;
            const bool hasOverflow = maxScroll > 1.0f;

            const float scale = UI::Style::GetScale();
            const ImVec2 winPos = child->Pos;
            const ImVec2 winSize = child->Size;
            const float padY = 8.0f * scale;
            const float trackX = winPos.x + winSize.x - 8.0f * scale;
            const float trackMinY = winPos.y + padY;
            const float trackMaxY = winPos.y + winSize.y - padY;
            const float trackH = (std::max)(trackMaxY - trackMinY, 1.0f);

            const float viewRatio = std::clamp(winSize.y / (winSize.y + maxScroll), 0.12f, 1.0f);
            const float thumbH = (std::max)(24.0f * scale, trackH * viewRatio);
            const float scrollRange = (std::max)(trackH - thumbH, 1.0f);
            const float scrollFrac = hasOverflow ? std::clamp(st.currentScrollY / maxScroll, 0.0f, 1.0f) : 0.0f;
            const float thumbY = trackMinY + scrollFrac * scrollRange;

            const ImRect hitRect(
                ImVec2(winPos.x + winSize.x - 22.0f * scale, trackMinY),
                ImVec2(winPos.x + winSize.x, trackMaxY)
            );
            const ImVec2 mousePos = ImGui::GetIO().MousePos;
            const bool barHovered = hasOverflow && hitRect.Contains(mousePos);
            const bool childHovered = ImGui::IsWindowHovered(
                ImGuiHoveredFlags_ChildWindows | ImGuiHoveredFlags_AllowWhenBlockedByActiveItem
            );
            const ImGuiID scrollId = child->GetID("##smooth_scrollbar");

            if (barHovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                st.dragging = true;
                ImGui::SetActiveID(scrollId, child);
                ImGui::FocusWindow(child);
                if (mousePos.y >= thumbY && mousePos.y <= thumbY + thumbH) {
                    st.dragOffsetY = mousePos.y - thumbY;
                } else {
                    st.dragOffsetY = thumbH * 0.5f;
                }
            }
            if (st.dragging) {
                if (ImGui::IsMouseDown(ImGuiMouseButton_Left) && hasOverflow) {
                    ImGui::KeepAliveID(scrollId);
                    const float newThumbY = std::clamp(mousePos.y - st.dragOffsetY, trackMinY, trackMaxY - thumbH);
                    const float newFrac = (newThumbY - trackMinY) / scrollRange;
                    st.targetScrollY = newFrac * maxScroll;
                    st.activityTimer = 1.1f;
                } else {
                    st.dragging = false;
                    if (ImGui::GetActiveID() == scrollId) {
                        ImGui::ClearActiveID();
                    }
                }
            }

            const float targetAlpha = hasOverflow
                ? ((childHovered || st.dragging || st.activityTimer > 0.0f) ? 1.0f : 0.35f)
                : 0.0f;
            st.barAlpha += (targetAlpha - st.barAlpha) * fadeSmooth;
            st.barHover += (((barHovered || st.dragging) ? 1.0f : 0.0f) - st.barHover) * fadeSmooth;

            if (st.barAlpha > 0.01f) {
                const float barW = (4.0f + 2.0f * st.barHover) * scale;
                const float barRight = winPos.x + winSize.x - 4.0f * scale;
                const float barLeft = barRight - barW;

                const int cR = static_cast<int>(82.0f + (161.0f - 82.0f) * st.barHover);
                const int cG = static_cast<int>(82.0f + (161.0f - 82.0f) * st.barHover);
                const int cB = static_cast<int>(91.0f + (170.0f - 91.0f) * st.barHover);
                const int alpha = static_cast<int>(std::clamp(st.barAlpha, 0.0f, 1.0f) * 210.0f);

                ImDrawList *dl = child->DrawList;
                dl->PushClipRect(winPos, ImVec2(winPos.x + winSize.x, winPos.y + winSize.y), false);
                dl->AddRectFilled(
                    ImVec2(barLeft, thumbY),
                    ImVec2(barRight, thumbY + thumbH),
                    IM_COL32(cR, cG, cB, alpha),
                    barW * 0.5f
                );
                dl->PopClipRect();
            }
        }

        ImGui::EndChild();
        ImGui::PopStyleVar(3);
        ImGui::PopStyleColor(2);
    }

}
