// =====================================================================
//  NeonGlass — implementation (see neon_glass.h)
//  Pure UI drawing for Dear ImGui. No application logic.
// =====================================================================
// must be defined BEFORE imgui.h is included (neon_glass.h includes it)
#ifndef IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DEFINE_MATH_OPERATORS
#endif
#include "neon_glass.h"
#include "imgui_internal.h"
#include <cmath>
#include <cstdio>

namespace NeonGlass
{
// ---------------------------------------------------------------------
//  State
// ---------------------------------------------------------------------
static Theme  g_theme;
static Fonts  g_fonts;
Theme& GetTheme() { return g_theme; }
Fonts& GetFonts() { return g_fonts; }

enum LastKind { K_None, K_Head, K_Row, K_Slider, K_Combo, K_Pill };

static ImVec2       g_pos(0, 0);          // window top-left (screen)
static ImVec2       g_origin(0, 0);       // current frame origin (incl. fade offset)
static bool         g_placed      = false;
static bool         g_anchorReq   = true;
static Anchor       g_anchor      = Anchor::Center;
static float        g_h           = -1.0f; // animated height
static float        g_fade        = 0.0f;  // fade-in 0..1
static float        g_glowNow     = 1.0f;  // glow incl. pulse
static LastKind     g_last        = K_None;
static bool         g_inGrid      = false;
static int          g_gridCol     = 0;
static ImVec2       g_gridStart;
static float        g_gridMaxY    = 0;
static ImGuiWindow* g_child       = nullptr;
static float        g_scrollY     = 0, g_scrollMax = 0;
static int          g_page        = -1;
static bool         g_pressInContent = false, g_touchScroll = false, g_sliderHeld = false;
static float        g_thumbGrab   = -1.0f;

// ---------------------------------------------------------------------
//  Small helpers
// ---------------------------------------------------------------------
static inline float S(float v) { return v * g_theme.scale; }
static inline ImVec2 S2(float x, float y) { return ImVec2(x * g_theme.scale, y * g_theme.scale); }

static inline ImU32 MulA(ImU32 c, float m)
{
    float a = (float)((c >> IM_COL32_A_SHIFT) & 0xFF) * ImSaturate(m);
    return (c & ~IM_COL32_A_MASK) | ((ImU32)(a + 0.5f) << IM_COL32_A_SHIFT);
}
// every colour goes through C() so the fade-in affects the whole menu
static inline ImU32 C(ImU32 c, float m = 1.0f) { return MulA(c, m * g_fade); }

static inline ImU32 LerpCol(ImU32 a, ImU32 b, float t)
{
    auto ch = [&](int sh) {
        float x = (float)((a >> sh) & 0xFF), y = (float)((b >> sh) & 0xFF);
        return (ImU32)(x + (y - x) * t + 0.5f) << sh;
    };
    return ch(IM_COL32_R_SHIFT) | ch(IM_COL32_G_SHIFT) | ch(IM_COL32_B_SHIFT) | ch(IM_COL32_A_SHIFT);
}
static inline ImU32 Brighten(ImU32 c, float t) { return t <= 0 ? c : LerpCol(c, (c & IM_COL32_A_MASK) | IM_COL32(255, 255, 255, 0), t); }

struct Stop { float t; ImU32 col; };

// Rounded rect filled with a multi-stop linear gradient (vertical or horizontal).
// Draws white first, then recolours its vertices — keeps anti-aliased fringes.
static void GradRect(ImDrawList* dl, ImVec2 a, ImVec2 b, const Stop* st, int n, float rounding,
                     bool horizontal = false, ImDrawFlags flags = 0, float alpha = 1.0f)
{
    if (b.x <= a.x || b.y <= a.y) return;
    const int i0 = dl->VtxBuffer.Size;
    dl->AddRectFilled(a, b, IM_COL32_WHITE, rounding, flags);
    const int i1 = dl->VtxBuffer.Size;
    const float len = horizontal ? (b.x - a.x) : (b.y - a.y);
    for (int i = i0; i < i1; i++)
    {
        ImDrawVert& v = dl->VtxBuffer[i];
        float t = ImSaturate(((horizontal ? v.pos.x - a.x : v.pos.y - a.y)) / len);
        ImU32 col = st[n - 1].col;
        for (int k = 0; k < n - 1; k++)
            if (t <= st[k + 1].t) { col = LerpCol(st[k].col, st[k + 1].col, (t - st[k].t) / ImMax(1e-4f, st[k + 1].t - st[k].t)); break; }
        float fringe = (float)((v.col >> IM_COL32_A_SHIFT) & 0xFF) / 255.0f;
        v.col = C(col, fringe * alpha);
    }
}
static void Grad2(ImDrawList* dl, ImVec2 a, ImVec2 b, ImU32 top, ImU32 bot, float r, ImDrawFlags f = 0, float alpha = 1.0f)
{
    Stop st[2] = { {0, top}, {1, bot} };
    GradRect(dl, a, b, st, 2, r, false, f, alpha);
}

// Radial-gradient filled circle (focus point offset for the glassy look)
static void RadialCircle(ImDrawList* dl, ImVec2 c, float r, ImU32 inner, ImU32 outer, ImVec2 focus)
{
    const int i0 = dl->VtxBuffer.Size;
    dl->AddCircleFilled(c, r, IM_COL32_WHITE, 48);
    const int i1 = dl->VtxBuffer.Size;
    for (int i = i0; i < i1; i++)
    {
        ImDrawVert& v = dl->VtxBuffer[i];
        ImVec2 d = v.pos - focus;
        float t = ImSaturate(ImSqrt(d.x * d.x + d.y * d.y) / (r * 1.35f));
        float fringe = (float)((v.col >> IM_COL32_A_SHIFT) & 0xFF) / 255.0f;
        v.col = C(LerpCol(inner, outer, t), fringe);
    }
}

// Soft outer neon glow (ImGui has no blur → stacked, fading outlines)
static void Glow(ImDrawList* dl, ImVec2 a, ImVec2 b, float rounding, float spread, float strength, ImU32 col = Pal::Glow)
{
    strength *= g_glowNow;
    if (strength <= 0.001f) return;
    const int layers = 7;
    for (int i = 1; i <= layers; i++)
    {
        float t = (float)i / layers;
        float o = spread * t;
        float al = strength * (1.0f - t) * (1.0f - t) * 0.6f;
        dl->AddRect(a - ImVec2(o, o), b + ImVec2(o, o), C(col, al), rounding + o, 0, spread / layers * 1.7f);
    }
}
static void InnerGlow(ImDrawList* dl, ImVec2 a, ImVec2 b, float rounding, float spread, ImU32 col, float strength)
{
    const int layers = 4;
    for (int i = 0; i < layers; i++)
    {
        float t = (float)i / layers, o = spread * t;
        dl->AddRect(a + ImVec2(o, o), b - ImVec2(o, o), C(col, strength * (1.0f - t) * 0.6f), ImMax(0.0f, rounding - o), 0, spread / layers * 1.5f);
    }
}

// The two little white arcs every glass capsule has (top-left big, bottom-right small)
static void Glints(ImDrawList* dl, ImVec2 a, ImVec2 b, float rounding, float k = 1.0f)
{
    float r1 = ImMin(rounding, S(13)) * 0.85f * k;
    ImVec2 c1 = a + ImVec2(S(3.5f) + r1, S(3) + r1);
    dl->PathArcTo(c1, r1, IM_PI * 1.04f, IM_PI * 1.46f, 12);
    dl->PathStroke(C(Pal::Glint, 0.92f), 0, S(2.6f));
    float r2 = r1 * 0.62f;
    ImVec2 c2 = b - ImVec2(S(3.5f) + r2, S(3) + r2);
    dl->PathArcTo(c2, r2, IM_PI * 0.06f, IM_PI * 0.44f, 10);
    dl->PathStroke(C(IM_COL32(220, 250, 255, 255), 0.8f), 0, S(2.0f));
}

static void Text(ImDrawList* dl, ImFont* f, float px, ImVec2 p, ImU32 col, const char* s, const char* e = nullptr)
{
    if (!f) f = ImGui::GetFont();
    dl->AddText(f, S(px), p, C(col), s, e);
}
static ImVec2 TextSize(ImFont* f, float px, const char* s)
{
    if (!f) f = ImGui::GetFont();
    return f->CalcTextSizeA(S(px), FLT_MAX, 0.0f, s);
}
// base pixel sizes at scale 1 (measured from the reference: character advances
// of 16.3 / 15.3 / 14.8 / 12.3 px with Share Tech Mono)
static const float FS_TITLE = 30.0f, FS_MAIN = 28.0f, FS_NAV = 27.0f, FS_CAP = 23.0f;

static void DownTriangle(ImDrawList* dl, ImVec2 c, float w, float h, ImU32 col, bool pointRight = false)
{
    if (!pointRight)
        dl->AddTriangleFilled(ImVec2(c.x - w * .5f, c.y - h * .5f), ImVec2(c.x + w * .5f, c.y - h * .5f), ImVec2(c.x, c.y + h * .5f), C(col));
    else
        dl->AddTriangleFilled(ImVec2(c.x - h * .5f, c.y - w * .5f), ImVec2(c.x + h * .5f, c.y), ImVec2(c.x - h * .5f, c.y + w * .5f), C(col));
}

// ---------------------------------------------------------------------
//  Fonts & style
// ---------------------------------------------------------------------
void LoadFonts(const char* ttf_path, float scale)
{
    ImGuiIO& io = ImGui::GetIO();
    bool have = false;
    if (ttf_path) { if (FILE* fp = fopen(ttf_path, "rb")) { fclose(fp); have = true; } }
    auto load = [&](float px) -> ImFont* {
        if (have) return io.Fonts->AddFontFromFileTTF(ttf_path, px * scale);
        ImFontConfig cfg; cfg.SizePixels = px * scale;
        return io.Fonts->AddFontDefault(&cfg);
    };
    g_fonts.main    = load(FS_MAIN);
    g_fonts.title   = load(FS_TITLE);
    g_fonts.nav     = load(FS_NAV);
    g_fonts.caption = load(FS_CAP);
    g_fonts.mainSize = FS_MAIN * scale; g_fonts.titleSize = FS_TITLE * scale;
    g_fonts.navSize  = FS_NAV * scale;  g_fonts.captionSize = FS_CAP * scale;
    io.FontDefault = g_fonts.main;
}

void ApplyStyle()
{
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 20; s.ChildRounding = 14; s.FrameRounding = 12; s.PopupRounding = 10;
    s.GrabRounding = 24; s.ScrollbarRounding = 16; s.TabRounding = 12;
    s.WindowBorderSize = 3; s.FrameBorderSize = 2; s.PopupBorderSize = 2;
    s.ScrollbarSize = 30; s.GrabMinSize = 46;
    ImVec4* c = s.Colors;
    c[ImGuiCol_Text]                 = ImColor(Pal::Text);
    c[ImGuiCol_TextDisabled]         = ImColor(Pal::Caption);
    c[ImGuiCol_WindowBg]             = ImColor(IM_COL32(28, 104, 138, 160));
    c[ImGuiCol_ChildBg]              = ImColor(Pal::BodyTop);
    c[ImGuiCol_PopupBg]              = ImColor(Pal::PopupBg);
    c[ImGuiCol_Border]               = ImColor(Pal::Edge);
    c[ImGuiCol_FrameBg]              = ImColor(Pal::ComboTop);
    c[ImGuiCol_FrameBgHovered]       = ImColor(IM_COL32(0x26, 0x52, 0x9A, 255));
    c[ImGuiCol_FrameBgActive]        = ImColor(IM_COL32(0x2B, 0x5E, 0xAE, 255));
    c[ImGuiCol_TitleBg]              = ImColor(Pal::TitleTop);
    c[ImGuiCol_TitleBgActive]        = ImColor(Pal::TitleTop);
    c[ImGuiCol_ScrollbarBg]          = ImColor(Pal::SbTrack);
    c[ImGuiCol_ScrollbarGrab]        = ImColor(IM_COL32(0x2F, 0xC3, 0xF0, 255));
    c[ImGuiCol_ScrollbarGrabHovered] = ImColor(Pal::ThumbMid);
    c[ImGuiCol_ScrollbarGrabActive]  = ImColor(Pal::ThumbMid);
    c[ImGuiCol_CheckMark]            = ImColor(Pal::Check);
    c[ImGuiCol_SliderGrab]           = ImColor(Pal::KnobLight);
    c[ImGuiCol_SliderGrabActive]     = ImColor(Pal::KnobRing);
    c[ImGuiCol_Button]               = ImColor(Pal::NavTop);
    c[ImGuiCol_ButtonHovered]        = ImColor(IM_COL32(0x38, 0x86, 0xAE, 255));
    c[ImGuiCol_ButtonActive]         = ImColor(Pal::NavActiveTop);
    c[ImGuiCol_Header]               = ImColor(Pal::PopupSel);
    c[ImGuiCol_HeaderHovered]        = ImColor(Pal::PopupHover);
    c[ImGuiCol_HeaderActive]         = ImColor(Pal::PopupSel);
    c[ImGuiCol_Separator]            = ImColor(Pal::BodyBorder);
}

void RequestPosition(Anchor where) { g_anchor = where; g_anchorReq = true; }

// ---------------------------------------------------------------------
//  Window
// ---------------------------------------------------------------------
static void ClampPos(const ImVec2& disp, float h)
{
    g_pos.x = ImClamp(g_pos.x, -S(640) + S(90), disp.x - S(90));
    g_pos.y = ImClamp(g_pos.y, 0.0f, ImMax(0.0f, disp.y - S(50)));
    (void)h;
}

bool BeginMenu(const char* id, const char* title, bool* collapsed)
{
    ImGuiIO& io = ImGui::GetIO();
    const float dt = io.DeltaTime;
    const ImVec2 full = S2(640, 420);
    const ImVec2 disp = io.DisplaySize;

    if (g_anchorReq || !g_placed)
    {
        const float m = 12.0f;
        switch (g_anchor)
        {
        case Anchor::Center:      g_pos = ImVec2((disp.x - full.x) * .5f, (disp.y - full.y) * .5f); break;
        case Anchor::TopLeft:     g_pos = ImVec2(m, m); break;
        case Anchor::TopRight:    g_pos = ImVec2(disp.x - full.x - m, m); break;
        case Anchor::BottomLeft:  g_pos = ImVec2(m, disp.y - full.y - m); break;
        case Anchor::BottomRight: g_pos = ImVec2(disp.x - full.x - m, disp.y - full.y - m); break;
        }
        g_anchorReq = false; g_placed = true;
    }

    // animation state
    g_fade = g_theme.animate ? ImMin(1.0f, g_fade + dt * 2.2f) : 1.0f;
    const float targetH = *collapsed ? S(58) : full.y;
    if (g_h < 0) g_h = targetH;
    g_h = g_theme.animate ? ImLerp(g_h, targetH, 1.0f - expf(-dt * 14.0f)) : targetH;
    if (fabsf(g_h - targetH) < 0.5f) g_h = targetH;
    float pulse = g_theme.animate ? 0.86f + 0.14f * sinf((float)ImGui::GetTime() * 2.25f) : 1.0f;
    g_glowNow = g_theme.glow * pulse;

    const float slide = (1.0f - g_fade) * S(14);
    ImGui::SetNextWindowPos(ImVec2(g_pos.x, g_pos.y + slide));
    ImGui::SetNextWindowSize(ImVec2(full.x, g_h));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
    const ImGuiWindowFlags wf = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove |
                                ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollWithMouse;
    ImGui::Begin(id, nullptr, wf);
    ImGui::PopStyleVar(3); // keep ItemSpacing=0 until EndMenu

    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 o = ImGui::GetWindowPos();
    g_origin = o;
    const ImVec2 fa = o, fb = o + ImVec2(full.x, g_h);
    const float A = g_theme.alpha;

    // ---- outer frame ----------------------------------------------------
    Glow(dl, fa, fb, S(20), S(16), 1.0f);
    {
        Stop st[3] = { {0, Pal::FrameTop}, {0.55f, IM_COL32(28, 104, 138, 158)}, {1, Pal::FrameBot} };
        GradRect(dl, fa, fb, st, 3, S(20), false, 0, A);
    }
    InnerGlow(dl, fa + S2(1.5f, 1.5f), fb - S2(1.5f, 1.5f), S(19), S(6), IM_COL32(120, 235, 255, 255), 0.55f * g_glowNow);
    dl->AddRect(fa + S2(1.5f, 1.5f), fb - S2(1.5f, 1.5f), C(Pal::FrameBorder), S(19), 0, S(3));
    dl->AddRect(fa + S2(3.5f, 3.5f), fb - S2(3.5f, 3.5f), C(Pal::InnerContour), S(16), 0, S(1));

    // ---- inner body panel (drawn before title so the title overlaps it) -
    if (g_h > S(60))
    {
        ImVec2 ba = o + S2(5, 53), bb = o + S2(629, 409);
        bb.y = ImMin(bb.y, fb.y - S(4));
        Grad2(dl, ba, bb, Pal::BodyTop, Pal::BodyBot, S(14), 0, A);
        InnerGlow(dl, ba, bb, S(14), S(5), IM_COL32(0, 190, 240, 255), 0.35f);
        dl->AddRect(ba, bb, C(Pal::BodyBorder), S(14), 0, S(1.5f));
    }

    // ---- title bar ------------------------------------------------------
    const ImVec2 ta = o + S2(6, 4), tb = o + S2(628, 48);
    Glow(dl, ta, tb, S(18), S(6), 0.8f);
    {
        Stop st[4] = { {0, Pal::TitleTop}, {0.45f, IM_COL32(30, 82, 112, 230)}, {0.8f, Pal::TitleBot}, {1, IM_COL32(34, 96, 128, 230)} };
        GradRect(dl, ta, tb, st, 4, S(18), false, 0, A);
    }
    InnerGlow(dl, ta, tb, S(18), S(4), IM_COL32(0, 210, 255, 255), 0.45f);
    dl->AddRect(ta, tb, C(Pal::Edge), S(18), 0, S(2.5f));
    Glints(dl, ta, tb, S(18));
    // light notch where the title bar meets the body (bottom-left)
    dl->AddTriangleFilled(ImVec2(ta.x - S(3), tb.y - S(1)), ImVec2(ta.x + S(11), tb.y - S(1)), ImVec2(ta.x - S(3), tb.y + S(9)),
                          C(IM_COL32(230, 255, 255, 200)));
    // collapse arrow
    DownTriangle(dl, o + S2(6 + 4 + 23, 26), S(15), S(12), IM_COL32(0xF2, 0xFB, 0xFF, 255), *collapsed);
    // title text (vertically centred)
    {
        ImVec2 ts = TextSize(g_fonts.title, FS_TITLE, title);
        Text(dl, g_fonts.title, FS_TITLE, ImVec2(o.x + S(56), ta.y + (S(44) - ts.y) * 0.5f + S(1)), Pal::Text, title);
    }

    // ---- title interactions --------------------------------------------
    ImGui::SetCursorPos(S2(10, 4));
    if (ImGui::InvisibleButton("##ng_collapse", S2(46, 44))) *collapsed = !*collapsed;
    ImGui::SetCursorPos(S2(56, 4));
    ImGui::InvisibleButton("##ng_drag", S2(572, 44));
    if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 0.0f))
    {
        g_pos += io.MouseDelta;
        ClampPos(disp, g_h);
    }
    if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) *collapsed = !*collapsed;

    return g_h > S(60);
}

void EndMenu()
{
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 o = g_origin;
    const ImVec2 fb = o + ImVec2(S(640), g_h);

    // rim glints: bright segment on the top edge, streak + dot on the bottom edge
    {
        ImVec2 a = o + S2(14, 0), m = o + S2(70, 0), m2 = o + S2(130, 0), b = o + S2(184, 0);
        float h = S(3);
        dl->AddRectFilledMultiColor(a, ImVec2(m.x, a.y + h), C(Pal::RimGlint, 0), C(Pal::RimGlint, .95f), C(Pal::RimGlint, .95f), C(Pal::RimGlint, 0));
        dl->AddRectFilled(m, ImVec2(m2.x, m.y + h), C(Pal::RimGlint, .9f));
        dl->AddRectFilledMultiColor(m2, ImVec2(b.x, m2.y + h), C(Pal::RimGlint, .9f), C(Pal::RimGlint, 0), C(Pal::RimGlint, 0), C(Pal::RimGlint, .9f));
    }
    if (g_h > S(300))
    {
        ImVec2 a(o.x + S(452), fb.y - S(3)), b(o.x + S(602), fb.y);
        dl->AddRectFilledMultiColor(a, b, C(Pal::RimGlint, .95f), C(Pal::RimGlint, 0), C(Pal::RimGlint, 0), C(Pal::RimGlint, .95f));
        dl->AddCircleFilled(ImVec2(a.x, a.y + S(1.5f)), S(3.5f), C(IM_COL32(242, 255, 255, 255)));
        dl->AddCircle(ImVec2(a.x, a.y + S(1.5f)), S(5.5f), C(IM_COL32(160, 246, 255, 255), .5f), 0, S(2));

        // diagonal lines in the bottom-right corner
        const ImVec2 c = fb - S2(4, 4);
        for (int i = 0; i < 4; i++)
        {
            float d = S(9 + i * 6.0f);
            dl->AddLine(ImVec2(c.x, c.y - d), ImVec2(c.x - d, c.y), C(IM_COL32(120, 240, 255, 255), 0.95f), S(2));
        }
    }

    ImGui::PopStyleVar(); // ItemSpacing
    ImGui::End();
}

bool NavButton(const char* label, bool active, int index)
{
    ImGui::SetCursorPos(S2(12, 79 + 60.0f * index));
    ImGui::PushID(index);
    bool pressed = ImGui::InvisibleButton(label, S2(140, 47));
    bool hovered = ImGui::IsItemHovered(), held = ImGui::IsItemActive();
    ImGui::PopID();

    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    if (held) { ImVec2 c = (a + b) * 0.5f; a = c + (a - c) * 0.97f; b = c + (b - c) * 0.97f; }
    const float r = S(23.5f);
    float hv = hovered ? 0.14f : 0.0f;

    Glow(dl, a, b, r, active ? S(12) : S(7), active ? 1.0f : 0.75f);
    if (active)
    {
        Stop st[5] = { {0, Pal::NavActiveTop}, {.3f, IM_COL32(0x2B, 0x88, 0xC6, 255)}, {.62f, Pal::NavActiveBot},
                       {.85f, IM_COL32(0x23, 0x80, 0xBF, 255)}, {1, IM_COL32(0x3A, 0x9A, 0xD2, 255)} };
        for (auto& s : st) s.col = Brighten(s.col, hv);
        GradRect(dl, a, b, st, 5, r);
        InnerGlow(dl, a, b, r, S(5), IM_COL32(140, 240, 255, 255), 0.7f);
    }
    else
    {
        Stop st[5] = { {0, Pal::NavTop}, {.3f, IM_COL32(0x1A, 0x53, 0x74, 255)}, {.62f, Pal::NavBot},
                       {.85f, IM_COL32(0x15, 0x4C, 0x6C, 255)}, {1, IM_COL32(0x1F, 0x66, 0x88, 255)} };
        for (auto& s : st) s.col = Brighten(s.col, hv);
        GradRect(dl, a, b, st, 5, r);
        InnerGlow(dl, a, b, r, S(4), IM_COL32(0, 215, 255, 255), 0.5f);
    }
    // reflected light on the lower half (glass)
    Grad2(dl, ImVec2(a.x + S(10), (a.y + b.y) * .5f), ImVec2(b.x - S(10), b.y - S(3)),
          IM_COL32(120, 220, 255, 0), IM_COL32(120, 220, 255, 72), S(18), ImDrawFlags_RoundCornersBottom);
    dl->AddRect(a, b, C(Pal::Edge), r, 0, S(2.5f));
    Glints(dl, a, b, r);

    const char* end = ImGui::FindRenderedTextEnd(label);
    ImFont* f = g_fonts.nav ? g_fonts.nav : ImGui::GetFont();
    ImVec2 ts = f->CalcTextSizeA(S(FS_NAV), FLT_MAX, 0, label, end);
    Text(dl, f, FS_NAV, ImVec2((a.x + b.x - ts.x) * .5f, (a.y + b.y - ts.y) * .5f + S(1)), Pal::Text, label, end);
    return pressed;
}

// ---------------------------------------------------------------------
//  Content area + custom scrollbar
// ---------------------------------------------------------------------
void BeginContent(int page_id)
{
    ImGui::SetCursorPos(S2(152, 55));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
    ImGui::BeginChild("##ng_content", S2(405, 352), 0, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground);
    g_child = ImGui::GetCurrentWindow();
    if (page_id != g_page) { ImGui::SetScrollY(0.0f); g_page = page_id; }
    g_last = K_None; g_sliderHeld = false;
    ImGui::Dummy(ImVec2(0, S(17)));
}

void EndContent()
{
    ImGuiIO& io = ImGui::GetIO();
    ImGui::Dummy(ImVec2(0, S(26)));

    // touch-style drag scrolling (vertical drags that start in the content)
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left))
        g_pressInContent = ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem);
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Left)) { g_pressInContent = false; g_touchScroll = false; }
    if (g_pressInContent && !g_sliderHeld && !g_touchScroll)
    {
        ImVec2 d = ImGui::GetMouseDragDelta(ImGuiMouseButton_Left, 0.0f);
        if (fabsf(d.y) > S(6) && fabsf(d.y) > fabsf(d.x)) { g_touchScroll = true; ImGui::ClearActiveID(); }
    }
    if (g_touchScroll) ImGui::SetScrollY(ImGui::GetScrollY() - io.MouseDelta.y);

    g_scrollY = ImGui::GetScrollY();
    g_scrollMax = ImGui::GetScrollMaxY();
    ImGui::EndChild();
    ImGui::PopStyleVar(2);

    // ---- scrollbar (parent window) --------------------------------------
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 o = g_origin;
    const ImVec2 sa = o + S2(567, 66), sb = o + S2(600, 396);
    const float vis = S(352), track = S(326);
    const float th = ImMax(S(48), track * ImMin(1.0f, vis / (vis + g_scrollMax)));
    const float ty = g_scrollMax > 0 ? g_scrollY / g_scrollMax * (track - th) : 0.0f;
    const ImVec2 thA(sa.x + S(2), sa.y + S(2) + ty), thB(sa.x + S(31), sa.y + S(2) + ty + th);

    ImGui::SetCursorPos(S2(567, 66));
    ImGui::InvisibleButton("##ng_sbar", S2(33, 330));
    if (ImGui::IsItemActivated())
    {
        float my = io.MousePos.y;
        if (my >= thA.y && my <= thB.y) g_thumbGrab = my - thA.y;
        else
        {
            g_thumbGrab = -1.0f;
            ImGui::SetScrollY(g_child, ImClamp(g_scrollY + (my < thA.y ? -1.f : 1.f) * vis * 0.8f, 0.0f, g_scrollMax));
        }
    }
    if (ImGui::IsItemActive() && g_thumbGrab >= 0.0f && track - th > 0)
    {
        float top = io.MousePos.y - g_thumbGrab - (sa.y + S(2));
        ImGui::SetScrollY(g_child, ImClamp(top / (track - th), 0.0f, 1.0f) * g_scrollMax);
    }
    if (ImGui::IsItemHovered() && io.MouseWheel != 0.0f)
        ImGui::SetScrollY(g_child, ImClamp(g_scrollY - io.MouseWheel * S(60), 0.0f, g_scrollMax));

    {
        Stop st[3] = { {0, IM_COL32(6, 22, 34, 180)}, {.5f, IM_COL32(12, 34, 50, 153)}, {1, IM_COL32(6, 22, 34, 180)} };
        GradRect(dl, sa, sb, st, 3, S(16), true, 0, g_theme.alpha);
        dl->AddRect(sa, sb, C(Pal::SbBorder), S(16), 0, S(1));
    }
    Glow(dl, thA, thB, S(14.5f), S(9), 1.0f);
    {
        Stop st[5] = { {0, Pal::ThumbEdge}, {.25f, IM_COL32(0x2F, 0xC3, 0xF0, 255)}, {.48f, Pal::ThumbMid},
                       {.7f, IM_COL32(0x40, 0xD0, 0xF6, 255)}, {1, IM_COL32(0x15, 0x92, 0xC8, 255)} };
        GradRect(dl, thA, thB, st, 5, S(14.5f), true);
    }
    dl->AddRect(thA, thB, C(Pal::ThumbBorder), S(14.5f), 0, S(2));
    Glints(dl, thA, thB, S(14.5f), 0.8f);
}

// ---------------------------------------------------------------------
//  Content widgets
// ---------------------------------------------------------------------
static void Gap(float px) { if (px > 0) ImGui::Dummy(ImVec2(0, S(px))); }

void Header(const char* left, const char* right)
{
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    if (w->SkipItems) return;
    ImVec2 p = w->DC.CursorPos;
    ImRect bb(p, p + ImVec2(ImGui::GetContentRegionAvail().x, S(32)));
    ImGui::ItemSize(bb);
    ImGui::ItemAdd(bb, 0);
    ImDrawList* dl = w->DrawList;
    ImVec2 ts = TextSize(g_fonts.main, FS_MAIN, left);
    Text(dl, g_fonts.main, FS_MAIN, ImVec2(p.x + S(10), p.y + (S(32) - ts.y) * .5f), Pal::Head, left);
    if (right)
    {
        const float px = FS_MAIN * 0.86f;
        ImVec2 rs = TextSize(g_fonts.main, px, right);
        Text(dl, g_fonts.main, px, ImVec2(p.x + S(266), p.y + (S(32) - rs.y) * .5f), Pal::Head, right);
    }
    g_last = K_Head;
}

static void DrawCheck(ImDrawList* dl, ImVec2 a, float size, float t)
{
    if (t <= 0) return;
    auto P = [&](float x, float y) { return ImVec2(a.x + x / 32.f * size, a.y + y / 32.f * size); };
    ImVec2 c = a + ImVec2(size, size) * 0.5f;
    auto Sc = [&](ImVec2 p) { return c + (p - c) * t; };
    ImVec2 sh[3] = { Sc(P(5, 17.5f)), Sc(P(12.5f, 25)), Sc(P(28, 8)) };
    dl->AddPolyline(sh, 3, C(Pal::CheckShadow), 0, size / 32.f * 7.5f);
    ImVec2 pts[3] = { Sc(P(5, 16)), Sc(P(12.5f, 23.5f)), Sc(P(28, 6.5f)) };
    dl->AddPolyline(pts, 3, C(Pal::Check), 0, size / 32.f * 5.5f);
    dl->AddLine(Sc(P(6.2f, 15)), Sc(P(12.5f, 21.3f)), C(Pal::CheckHi), size / 32.f * 1.3f);
}

bool Checkbox(const char* label, bool* v)
{
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    if (w->SkipItems) return false;
    if (!g_inGrid && g_last == K_Head) Gap(8);
    const ImGuiID id = w->GetID(label);
    ImVec2 p = w->DC.CursorPos;
    float width = g_inGrid && g_gridCol == 0 ? S(226) : ImGui::GetContentRegionAvail().x;
    ImRect bb(p, p + ImVec2(width, S(60)));
    ImGui::ItemSize(bb);
    if (!ImGui::ItemAdd(bb, id)) { g_last = K_Row; return false; }
    bool hovered, held;
    bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);
    if (pressed) { *v = !*v; ImGui::MarkItemEdited(id); }

    // tick pop animation
    ImGuiStorage* st = ImGui::GetStateStorage();
    float anim = st->GetFloat(id, *v ? 1.0f : 0.0f);
    float target = *v ? 1.0f : 0.0f;
    anim = g_theme.animate ? ImLerp(anim, target, 1.0f - expf(-ImGui::GetIO().DeltaTime * 22.0f)) : target;
    if (fabsf(anim - target) < 0.01f) anim = target;
    st->SetFloat(id, anim);

    ImDrawList* dl = w->DrawList;
    const float box = S(45), r = S(11);
    ImVec2 a(p.x + S(8), p.y + (S(60) - box) * .5f), b = a + ImVec2(box, box);
    float hv = hovered ? 0.15f : 0.0f;
    Glow(dl, a, b, r, S(6), 0.8f + hv);
    {
        Stop sts[3] = { {0, Brighten(Pal::BoxTop, hv)}, {.55f, Brighten(IM_COL32(0x13, 0x44, 0x66, 255), hv)}, {1, Brighten(Pal::BoxBot, hv)} };
        GradRect(dl, a, b, sts, 3, r);
    }
    InnerGlow(dl, a, b, r, S(4), IM_COL32(0, 210, 255, 255), 0.5f);
    Grad2(dl, ImVec2(a.x + S(4), (a.y + b.y) * .5f), ImVec2(b.x - S(4), b.y - S(3)), IM_COL32(80, 200, 255, 0), IM_COL32(80, 200, 255, 60), S(8), ImDrawFlags_RoundCornersBottom);
    dl->AddRect(a, b, C(Pal::Edge), r, 0, S(2.5f));
    Glints(dl, a, b, r, 0.75f);
    // overshoot like a spring
    float t = anim < 1.0f ? anim * (1.0f + 0.25f * sinf(anim * IM_PI)) : 1.0f;
    DrawCheck(dl, a + ImVec2((box - S(31)) * .5f, (box - S(31)) * .5f), S(31), t);

    const char* end = ImGui::FindRenderedTextEnd(label);
    ImFont* f = g_fonts.main ? g_fonts.main : ImGui::GetFont();
    ImVec2 ts = f->CalcTextSizeA(S(FS_MAIN), FLT_MAX, 0, label, end);
    Text(dl, f, FS_MAIN, ImVec2(b.x + S(12), p.y + (S(60) - ts.y) * .5f), Pal::Text, label, end);
    g_last = K_Row;
    return pressed;
}

static void Caption(const char* label, const char* value)
{
    if (g_last == K_Row) Gap(14);
    else if (g_last == K_Slider || g_last == K_Combo) Gap(6);
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    ImVec2 p = w->DC.CursorPos + ImVec2(S(6), 0);
    ImRect bb(w->DC.CursorPos, w->DC.CursorPos + ImVec2(S(367), S(26)));
    ImGui::ItemSize(bb);
    ImGui::ItemAdd(bb, 0);
    ImVec2 ts = TextSize(g_fonts.caption, FS_CAP, label);
    Text(w->DrawList, g_fonts.caption, FS_CAP, ImVec2(p.x + S(4), p.y + (S(26) - ts.y) * .5f), Pal::Caption, label);
    if (value)
    {
        ImVec2 vs = TextSize(g_fonts.caption, FS_CAP, value);
        Text(w->DrawList, g_fonts.caption, FS_CAP, ImVec2(p.x + S(361) - S(7) - vs.x, p.y + (S(26) - vs.y) * .5f), Pal::Caption, value);
    }
    Gap(2);
}

bool SliderFloat(const char* label, float* v, float v_min, float v_max, const char* fmt)
{
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    if (w->SkipItems) return false;
    char buf[64];
    ImFormatString(buf, IM_ARRAYSIZE(buf), fmt, *v);
    const char* end = ImGui::FindRenderedTextEnd(label);
    char lab[128];
    ImFormatString(lab, IM_ARRAYSIZE(lab), "%.*s", (int)(end - label), label);
    Caption(lab, buf);

    const ImGuiID id = w->GetID(label);
    ImVec2 p = w->DC.CursorPos + ImVec2(S(6), 0);
    ImRect bb(p, p + S2(361, 52));
    ImGui::ItemSize(ImRect(w->DC.CursorPos, bb.Max));
    if (!ImGui::ItemAdd(bb, id)) { g_last = K_Slider; return false; }
    bool hovered, held;
    ImGui::ButtonBehavior(bb, id, &hovered, &held, ImGuiButtonFlags_PressedOnClick);
    bool changed = false;
    const float R = S(25), border = S(2.5f), W = bb.GetWidth() - 2 * border;
    if (held)
    {
        g_sliderHeld = true;
        float t = ImSaturate((ImGui::GetIO().MousePos.x - (bb.Min.x + border + R)) / (W - 2 * R));
        float nv = v_min + t * (v_max - v_min);
        if (nv != *v) { *v = nv; changed = true; ImGui::MarkItemEdited(id); }
    }
    float t = ImSaturate((*v - v_min) / (v_max - v_min));
    float kx = bb.Min.x + border + R + t * (W - 2 * R);

    ImDrawList* dl = w->DrawList;
    const float r = S(26);
    float hv = hovered || held ? 0.1f : 0.0f;
    Glow(dl, bb.Min, bb.Max, r, S(9), 0.85f + hv);
    {
        Stop st[3] = { {0, Pal::TrackTop}, {.55f, Pal::TrackBot}, {1, IM_COL32(0x12, 0x39, 0x7A, 255)} };
        GradRect(dl, bb.Min, bb.Max, st, 3, r);
    }
    {
        Stop st[4] = { {0, Pal::FillTop}, {.4f, IM_COL32(0x23, 0x81, 0xB6, 255)}, {.75f, Pal::FillBot}, {1, IM_COL32(0x25, 0x85, 0xBB, 255)} };
        GradRect(dl, bb.Min + ImVec2(border * .5f, border * .5f), ImVec2(kx, bb.Max.y - border * .5f), st, 4, r - border * .5f, false, ImDrawFlags_RoundCornersLeft);
    }
    InnerGlow(dl, bb.Min, bb.Max, r, S(4), IM_COL32(0, 200, 255, 255), 0.45f);
    dl->AddRect(bb.Min, bb.Max, C(Pal::Edge), r, 0, S(2.5f));

    // knob
    float kr = S(25) * (held ? 1.06f : 1.0f);
    ImVec2 kc(kx, (bb.Min.y + bb.Max.y) * .5f);
    for (int i = 1; i <= 5; i++)
        dl->AddCircle(kc, kr + S(1.5f) * i, C(Pal::Glow, g_glowNow * 0.5f * (1.0f - i / 6.0f)), 40, S(2));
    RadialCircle(dl, kc, kr, Pal::KnobLight, Pal::KnobDark, kc + ImVec2(0, kr * 0.24f));
    dl->AddCircle(kc, kr - S(1), C(Pal::KnobRing), 48, S(2));
    dl->PathArcTo(kc, kr * 0.68f, IM_PI * 1.08f, IM_PI * 1.42f, 12);
    dl->PathStroke(C(Pal::Glint, 0.95f), 0, S(2.8f));
    dl->PathArcTo(kc, kr * 0.74f, IM_PI * 0.08f, IM_PI * 0.36f, 10);
    dl->PathStroke(C(IM_COL32(220, 250, 255, 255), 0.8f), 0, S(2.0f));

    g_last = K_Slider;
    return changed;
}

bool Combo(const char* label, int* current, const char* const items[], int count)
{
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    if (w->SkipItems) return false;
    const char* end = ImGui::FindRenderedTextEnd(label);
    char lab[128];
    ImFormatString(lab, IM_ARRAYSIZE(lab), "%.*s", (int)(end - label), label);
    Caption(lab, nullptr);

    const ImGuiID id = w->GetID(label);
    ImVec2 p = w->DC.CursorPos + ImVec2(S(6), 0);
    ImRect bb(p, p + S2(358, 48));
    ImGui::ItemSize(ImRect(w->DC.CursorPos, bb.Max));
    bool changed = false;
    char pid[160];
    ImFormatString(pid, IM_ARRAYSIZE(pid), "##ngpop_%s", label);

    if (ImGui::ItemAdd(bb, id))
    {
        bool hovered, held;
        if (ImGui::ButtonBehavior(bb, id, &hovered, &held))
            ImGui::OpenPopup(pid);
        const bool open = ImGui::IsPopupOpen(pid);
        ImDrawList* dl = w->DrawList;
        const float r = S(12);
        float hv = hovered ? 0.12f : 0.0f;
        Glow(dl, bb.Min, bb.Max, r, S(8), 0.85f + hv);
        {
            Stop st[3] = { {0, Brighten(Pal::ComboTop, hv)}, {.55f, Brighten(Pal::ComboBot, hv)}, {1, Brighten(IM_COL32(0x18, 0x3C, 0x78, 255), hv)} };
            GradRect(dl, bb.Min, bb.Max, st, 3, r);
        }
        InnerGlow(dl, bb.Min, bb.Max, r, S(4), IM_COL32(0, 200, 255, 255), 0.4f);
        ImVec2 aa(bb.Max.x - S(41), bb.Min.y + S(1.5f)), ab(bb.Max.x - S(1.5f), bb.Max.y - S(1.5f));
        dl->AddRectFilled(aa, ab, C(Pal::ComboArrowBg), S(10), ImDrawFlags_RoundCornersRight);
        dl->AddRect(bb.Min, bb.Max, C(Pal::Edge), r, 0, S(2.5f));
        ImVec2 ac = (aa + ab) * 0.5f;
        if (!open) DownTriangle(dl, ac, S(18), S(15), IM_COL32(0xF4, 0xFB, 0xFF, 255));
        else dl->AddTriangleFilled(ImVec2(ac.x - S(9), ac.y + S(7.5f)), ImVec2(ac.x + S(9), ac.y + S(7.5f)), ImVec2(ac.x, ac.y - S(7.5f)), C(IM_COL32(0xF4, 0xFB, 0xFF, 255)));
        const char* cur = (*current >= 0 && *current < count) ? items[*current] : "";
        ImVec2 ts = TextSize(g_fonts.main, FS_MAIN, cur);
        Text(dl, g_fonts.main, FS_MAIN, ImVec2(bb.Min.x + S(14), (bb.Min.y + bb.Max.y - ts.y) * .5f), Pal::Text, cur);
    }

    // popup list
    if (ImGui::IsPopupOpen(pid))
    {
        const float ih = S(42), ph = ih * count + S(4);
        float y = bb.Max.y + S(3);
        if (y + ph > g_origin.y + S(414)) y = ImMax(g_origin.y + S(52), bb.Min.y - ph - S(3));
        ImGui::SetNextWindowPos(ImVec2(bb.Min.x, y));
        ImGui::SetNextWindowSize(ImVec2(bb.GetWidth(), ph));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, S2(0, 2));
        ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, S(10));
        ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, S(2));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
        ImGui::PushStyleColor(ImGuiCol_PopupBg, ImGui::ColorConvertU32ToFloat4(C(Pal::PopupBg)));
        ImGui::PushStyleColor(ImGuiCol_Border, ImGui::ColorConvertU32ToFloat4(C(Pal::Edge)));
        if (ImGui::BeginPopup(pid, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar))
        {
            ImDrawList* pdl = ImGui::GetWindowDrawList();
            for (int i = 0; i < count; i++)
            {
                ImGui::PushID(i);
                if (ImGui::InvisibleButton("##it", ImVec2(bb.GetWidth(), ih))) { *current = i; changed = true; ImGui::CloseCurrentPopup(); }
                ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
                bool hov = ImGui::IsItemHovered();
                ImDrawFlags fl = (i == 0 ? ImDrawFlags_RoundCornersTop : 0) | (i == count - 1 ? ImDrawFlags_RoundCornersBottom : 0);
                if (fl == 0) fl = ImDrawFlags_RoundCornersNone;
                if (i == *current) pdl->AddRectFilled(a, b, C(Pal::PopupSel), S(8), fl);
                if (hov)           pdl->AddRectFilled(a, b, C(Pal::PopupHover), S(8), fl);
                ImVec2 ts = TextSize(g_fonts.main, FS_MAIN, items[i]);
                Text(pdl, g_fonts.main, FS_MAIN, ImVec2(a.x + S(14), (a.y + b.y - ts.y) * .5f),
                     (hov || i == *current) ? IM_COL32_WHITE : Pal::Caption, items[i]);
                ImGui::PopID();
            }
            ImGui::EndPopup();
        }
        ImGui::PopStyleColor(2);
        ImGui::PopStyleVar(4);
    }
    if (changed) ImGui::MarkItemEdited(id);
    g_last = K_Combo;
    return changed;
}

bool PillButton(const char* label)
{
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    if (w->SkipItems) return false;
    Gap(18);
    const ImGuiID id = w->GetID(label);
    ImVec2 p = w->DC.CursorPos + ImVec2(S(6), 0);
    ImRect bb(p, p + S2(361, 50));
    ImGui::ItemSize(ImRect(w->DC.CursorPos, bb.Max));
    if (!ImGui::ItemAdd(bb, id)) return false;
    bool hovered, held;
    bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);
    ImDrawList* dl = w->DrawList;
    ImVec2 a = bb.Min, b = bb.Max;
    if (held) { ImVec2 c = (a + b) * .5f; a = c + (a - c) * 0.985f; b = c + (b - c) * 0.985f; }
    const float r = S(25);
    float hv = hovered ? 0.16f : 0.0f;
    Glow(dl, a, b, r, S(8), 0.85f);
    Stop st[5] = { {0, Pal::NavTop}, {.3f, IM_COL32(0x1A, 0x53, 0x74, 255)}, {.62f, Pal::NavBot},
                   {.85f, IM_COL32(0x15, 0x4C, 0x6C, 255)}, {1, IM_COL32(0x1F, 0x66, 0x88, 255)} };
    for (auto& s : st) s.col = Brighten(s.col, hv);
    GradRect(dl, a, b, st, 5, r);
    InnerGlow(dl, a, b, r, S(4), IM_COL32(0, 215, 255, 255), 0.5f);
    dl->AddRect(a, b, C(Pal::Edge), r, 0, S(2.5f));
    Glints(dl, a, b, r);
    const char* end = ImGui::FindRenderedTextEnd(label);
    ImFont* f = g_fonts.main ? g_fonts.main : ImGui::GetFont();
    ImVec2 ts = f->CalcTextSizeA(S(FS_MAIN), FLT_MAX, 0, label, end);
    Text(dl, f, FS_MAIN, ImVec2((a.x + b.x - ts.x) * .5f, (a.y + b.y - ts.y) * .5f), Pal::Text, label, end);
    g_last = K_Pill;
    return pressed;
}

// ---------------------------------------------------------------------
//  Two-column checkbox grid
// ---------------------------------------------------------------------
void BeginGrid()
{
    if (g_last == K_Head) Gap(8);
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    g_inGrid = true; g_gridCol = 0;
    g_gridStart = w->DC.CursorPos;
    g_gridMaxY = g_gridStart.y;
    g_last = K_Row;
}
void NextGridColumn()
{
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    g_gridMaxY = ImMax(g_gridMaxY, w->DC.CursorPos.y);
    g_gridCol = 1;
    ImGui::Indent(S(226));
    ImGui::SetCursorScreenPos(ImVec2(g_gridStart.x + S(226), g_gridStart.y));
}
void EndGrid()
{
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    g_gridMaxY = ImMax(g_gridMaxY, w->DC.CursorPos.y);
    if (g_gridCol == 1) ImGui::Unindent(S(226));
    ImGui::SetCursorScreenPos(ImVec2(g_gridStart.x, g_gridMaxY));
    ImGui::Dummy(ImVec2(0, 0));
    g_inGrid = false; g_gridCol = 0;
    g_last = K_Row;
}

} // namespace NeonGlass
