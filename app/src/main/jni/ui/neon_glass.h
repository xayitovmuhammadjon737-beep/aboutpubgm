// =====================================================================
//  NeonGlass — a glossy neon-cyan theme + custom widgets for Dear ImGui
//
//  Pure UI styling: colours, geometry and drawing code for a compact
//  floating menu (640 x 420 at scale 1.0). It contains no application
//  logic; every widget just edits the variables you pass in.
//
//  Target: Dear ImGui 1.89 – 1.91.x (uses imgui_internal.h).
// =====================================================================
#pragma once
#include "imgui.h"

namespace NeonGlass
{
    // -----------------------------------------------------------------
    //  Palette (RGBA). Tweak here to recolour the whole menu.
    // -----------------------------------------------------------------
    namespace Pal
    {
        // window frame
        constexpr ImU32 Glow          = IM_COL32(0x00, 0xEF, 0xFF, 255); // outer neon glow
        constexpr ImU32 FrameBorder   = IM_COL32(0x3F, 0xE2, 0xFF, 255); // 3px outer rim
        constexpr ImU32 InnerContour  = IM_COL32(170, 245, 255, 140);    // 1px inner line
        constexpr ImU32 FrameTop      = IM_COL32( 46, 138, 172, 158);    // translucent teal
        constexpr ImU32 FrameBot      = IM_COL32( 22,  88, 120, 168);
        constexpr ImU32 RimGlint      = IM_COL32(235, 255, 255, 240);

        // title bar
        constexpr ImU32 TitleTop      = IM_COL32( 52, 118, 150, 230);
        constexpr ImU32 TitleBot      = IM_COL32( 22,  66,  96, 230);

        // inner dark body panel
        constexpr ImU32 BodyTop       = IM_COL32( 10,  34,  50, 153);
        constexpr ImU32 BodyBot       = IM_COL32(  8,  28,  44, 168);
        constexpr ImU32 BodyBorder    = IM_COL32( 80, 205, 240, 204);

        // shared control rim
        constexpr ImU32 Edge          = IM_COL32(0x36, 0xDC, 0xFF, 255);

        // left navigation capsules
        constexpr ImU32 NavTop        = IM_COL32(0x2C, 0x6D, 0x8E, 255);
        constexpr ImU32 NavBot        = IM_COL32(0x12, 0x3F, 0x5B, 255);
        constexpr ImU32 NavActiveTop  = IM_COL32(0x4A, 0xA9, 0xDC, 255);
        constexpr ImU32 NavActiveBot  = IM_COL32(0x1F, 0x72, 0xB0, 255);

        // checkbox
        constexpr ImU32 BoxTop        = IM_COL32(0x1E, 0x5C, 0x82, 255);
        constexpr ImU32 BoxBot        = IM_COL32(0x0D, 0x33, 0x52, 255);
        constexpr ImU32 Check         = IM_COL32(0x22, 0xE4, 0xFF, 255);
        constexpr ImU32 CheckShadow   = IM_COL32(0x05, 0x32, 0x4F, 140);
        constexpr ImU32 CheckHi       = IM_COL32(0xBD, 0xF9, 0xFF, 255);

        // slider
        constexpr ImU32 TrackTop      = IM_COL32(0x16, 0x3F, 0x7A, 255);
        constexpr ImU32 TrackBot      = IM_COL32(0x0E, 0x2E, 0x62, 255);
        constexpr ImU32 FillTop       = IM_COL32(0x3A, 0x9F, 0xD0, 255);
        constexpr ImU32 FillBot       = IM_COL32(0x1A, 0x6E, 0xA4, 255);
        constexpr ImU32 KnobLight     = IM_COL32(0x46, 0xC6, 0xF2, 255);
        constexpr ImU32 KnobDark      = IM_COL32(0x12, 0x5F, 0x9C, 255);
        constexpr ImU32 KnobRing      = IM_COL32(0x63, 0xEB, 0xFF, 255);

        // combo
        constexpr ImU32 ComboTop      = IM_COL32(0x1D, 0x43, 0x84, 255);
        constexpr ImU32 ComboBot      = IM_COL32(0x16, 0x37, 0x6F, 255);
        constexpr ImU32 ComboArrowBg  = IM_COL32(0x0F, 0x1C, 0x2B, 255);
        constexpr ImU32 PopupBg       = IM_COL32( 16,  40,  84, 248);
        constexpr ImU32 PopupHover    = IM_COL32( 54, 160, 220, 115);
        constexpr ImU32 PopupSel      = IM_COL32( 40, 130, 200, 140);

        // scrollbar
        constexpr ImU32 SbTrack       = IM_COL32(  6,  22,  34, 180);
        constexpr ImU32 SbBorder      = IM_COL32( 60, 150, 185, 115);
        constexpr ImU32 ThumbEdge     = IM_COL32(0x13, 0x8F, 0xC6, 255);
        constexpr ImU32 ThumbMid      = IM_COL32(0x7F, 0xE9, 0xFF, 255);
        constexpr ImU32 ThumbBorder   = IM_COL32(0x7C, 0xEF, 0xFF, 255);

        // text
        constexpr ImU32 Text          = IM_COL32(0xDC, 0xF1, 0xF8, 255);
        constexpr ImU32 Caption       = IM_COL32(0xC6, 0xE2, 0xEC, 255);
        constexpr ImU32 Head          = IM_COL32(0xD2, 0xE6, 0xEC, 255);
        constexpr ImU32 Glint         = IM_COL32(255, 255, 255, 235);
    }

    // -----------------------------------------------------------------
    //  Runtime appearance settings
    // -----------------------------------------------------------------
    struct Theme
    {
        float scale   = 1.0f;  // 1.0 => 640 x 420 window
        float alpha   = 1.0f;  // transparency multiplier for the panels (0.2 .. 1)
        float glow    = 1.0f;  // neon glow multiplier (0 .. 1.5)
        bool  animate = true;  // pulsing glow
    };
    Theme& GetTheme();

    struct Fonts
    {
        ImFont* title   = nullptr; // title bar
        ImFont* main    = nullptr; // rows, combos, headers
        ImFont* nav     = nullptr; // left capsules
        ImFont* caption = nullptr; // slider / combo captions
        float titleSize = 0, mainSize = 0, navSize = 0, captionSize = 0; // pixel sizes
    };
    Fonts& GetFonts();

    // Call once after ImGui::CreateContext() and before the first frame.
    // ttf_path: Share Tech Mono (recommended) or any monospace TTF.
    // If the file is missing the built-in ImGui font is used instead.
    void LoadFonts(const char* ttf_path, float scale = 1.0f);

    // Sets ImGuiStyle colours/rounding to match (popups, tooltips, etc.).
    void ApplyStyle();

    // -----------------------------------------------------------------
    //  Window
    // -----------------------------------------------------------------
    enum class Anchor { Center, TopLeft, TopRight, BottomLeft, BottomRight };
    void RequestPosition(Anchor where);  // applied on the next BeginMenu

    // Always pair with EndMenu(). Returns false while collapsed.
    bool BeginMenu(const char* id, const char* title, bool* collapsed);
    void EndMenu();

    // Left navigation capsule #index (0..4). Returns true when clicked.
    bool NavButton(const char* label, bool active, int index);

    // Scrollable right-hand content area with the custom scrollbar.
    // page_id: pass the active tab index; scroll resets when it changes.
    void BeginContent(int page_id);
    void EndContent();

    // -----------------------------------------------------------------
    //  Content widgets
    // -----------------------------------------------------------------
    void Header(const char* left, const char* right = nullptr);
    bool Checkbox(const char* label, bool* v);
    bool SliderFloat(const char* label, float* v, float v_min, float v_max, const char* fmt = "%.2f");
    bool Combo(const char* label, int* current, const char* const items[], int count);
    bool PillButton(const char* label);

    // Two checkbox columns (as in the "two column" layout)
    void BeginGrid();
    void NextGridColumn();
    void EndGrid();
}
