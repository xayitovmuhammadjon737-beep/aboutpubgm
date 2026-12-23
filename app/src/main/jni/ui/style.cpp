#include "style.h"

namespace UI {

    void Style::ApplyDefaultTheme(float scale) {
        s_scale = (scale > 0.1f) ? scale : 1.0f;
        ImGui::GetIO().ConfigWindowsMoveFromTitleBarOnly = true;
        ImGuiStyle &style = ImGui::GetStyle();
        ImGui::StyleColorsDark(&style);

        style.WindowRounding    = 22.0f;
        style.ChildRounding     = 14.0f;
        style.FrameRounding     = 14.0f;
        style.PopupRounding     = 14.0f;
        style.ScrollbarRounding = 6.0f;
        style.GrabRounding      = 8.0f;

        style.WindowBorderSize  = 0.0f;
        style.FrameBorderSize   = 0.0f;
        style.WindowPadding     = ImVec2(0.0f, 0.0f);
        style.FramePadding      = ImVec2(10.0f, 6.0f);
        style.ItemSpacing       = ImVec2(6.0f, 6.0f);
        style.WindowTitleAlign  = ImVec2(0.5f, 0.5f);

        // Onyx palette
        ImVec4 *colors = style.Colors;
        colors[ImGuiCol_Text]                 = ImVec4(0.949f, 0.949f, 0.957f, 1.00f); // #F2F2F4
        colors[ImGuiCol_TextDisabled]         = ImVec4(0.376f, 0.376f, 0.416f, 1.00f); // #60606A
        colors[ImGuiCol_WindowBg]             = ImVec4(0.071f, 0.071f, 0.078f, 0.00f); // drawn manually
        colors[ImGuiCol_ChildBg]              = ImVec4(0.000f, 0.000f, 0.000f, 0.00f);
        colors[ImGuiCol_PopupBg]              = ImVec4(0.071f, 0.071f, 0.078f, 0.98f);
        colors[ImGuiCol_Border]               = ImVec4(1.000f, 1.000f, 1.000f, 0.07f);
        colors[ImGuiCol_BorderShadow]         = ImVec4(0.000f, 0.000f, 0.000f, 0.00f);

        colors[ImGuiCol_TitleBg]              = ImVec4(0.051f, 0.051f, 0.059f, 1.00f);
        colors[ImGuiCol_TitleBgActive]        = ImVec4(0.071f, 0.071f, 0.078f, 1.00f);
        colors[ImGuiCol_TitleBgCollapsed]     = ImVec4(0.051f, 0.051f, 0.059f, 0.75f);

        colors[ImGuiCol_FrameBg]              = ImVec4(0.114f, 0.114f, 0.129f, 1.00f); // tile
        colors[ImGuiCol_FrameBgHovered]       = ImVec4(0.180f, 0.180f, 0.204f, 1.00f); // tileHi
        colors[ImGuiCol_FrameBgActive]        = ImVec4(0.220f, 0.220f, 0.245f, 1.00f);

        colors[ImGuiCol_Button]               = ImVec4(0.114f, 0.114f, 0.129f, 1.00f);
        colors[ImGuiCol_ButtonHovered]        = ImVec4(0.180f, 0.180f, 0.204f, 1.00f);
        colors[ImGuiCol_ButtonActive]         = ImVec4(0.220f, 0.220f, 0.245f, 1.00f);

        colors[ImGuiCol_ResizeGrip]           = ImVec4(0.000f, 0.000f, 0.000f, 0.00f);
        colors[ImGuiCol_ResizeGripHovered]    = ImVec4(0.000f, 0.000f, 0.000f, 0.00f);
        colors[ImGuiCol_ResizeGripActive]     = ImVec4(0.000f, 0.000f, 0.000f, 0.00f);

        colors[ImGuiCol_ScrollbarBg]          = ImVec4(0.000f, 0.000f, 0.000f, 0.00f);
        colors[ImGuiCol_ScrollbarGrab]        = ImVec4(1.000f, 1.000f, 1.000f, 0.20f);
        colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(1.000f, 1.000f, 1.000f, 0.32f);
        colors[ImGuiCol_ScrollbarGrabActive]  = ImVec4(1.000f, 1.000f, 1.000f, 0.45f);

        if (scale > 1.0f) {
            style.ScaleAllSizes(scale);
        }
    }

}
