#include "menu.h"
#include "style.h"
#include "fonts/font_loader.h"
#include "icons/IconsRemixIcon.h"
#include "imgui_internal.h"
#include "neon_glass.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <cstdio>

namespace CornerBox {
    int GetEnemyPlayerCount();
    int GetEnemyBotCount();
}

namespace UI {

    namespace {

        // ---- Feature State --------------------------------------------------------------
        bool  s_menuOpen = true;

        // Visuals (Players)
        bool  s_cornerBoxEnabled   = true;
        bool  s_threeDBoxEnabled   = false;
        bool  s_skeletonEnabled    = false;
        bool  s_playerInfoEnabled  = false;
        bool  s_playerInfoName     = true;
        bool  s_playerInfoHealth   = true;
        bool  s_playerInfoDistance = true;
        bool  s_healthBarEnabled   = false;
        bool  s_weaponHeldEnabled  = false;
        bool  s_snaplineEnabled    = false;

        // Visuals (World / Loot)
        bool  s_vehicleEspEnabled  = false;
        bool  s_lootboxEspEnabled  = false;
        bool  s_airDropEspEnabled  = false;
        bool  s_itemEspEnabled     = false;
        bool  s_grenadeEspEnabled  = false;

        // Aimbot
        bool  s_aimbotEnabled      = false;
        bool  s_aimShowFov         = true;
        bool  s_aimVisibleOnly     = true;
        int   s_aimBone            = 0;     // 0 Head, 1 Neck, 2 Chest, 3 Closest
        int   s_aimFov             = 60;    // 20..150
        int   s_aimSmooth          = 10;    // 1..10

        // Memory
        bool  s_memZeroSpread      = false;
        bool  s_memSmallCrosshair  = false;
        bool  s_memInstantHit      = false;
        bool  s_memFastReload      = false;
        bool  s_memRapidFire       = false;
        bool  s_memFastScope       = false;
        bool  s_memHitEffect       = false;

        bool  s_memFastSwitch      = false;
        bool  s_memWideView        = false;
        int   s_memWideViewFov     = 105;   // 90..130
        bool  s_memSpeedBoost      = false;
        bool  s_memHighJump        = false;
        bool  s_memNoFog           = false;

        // UI state
        int    s_activeTab = 0; // 0 Aimbot, 1 Visuals, 2 World, 3 Memory, 4 Settings
        float  s_bgOpacity = 0.78f;
        int    s_scaleMode = 1; // 0 Compact, 1 Default, 2 Large
        bool   s_showDots  = true;
        ImVec2 s_drag(0.0f, 0.0f);

        // ---- Palette (exact match to settings_menu.cpp) ---------------------------------
        constexpr ImU32 kAccent    = IM_COL32(243, 200, 100, 255); // #F3C864
        constexpr ImU32 kText      = IM_COL32(242, 242, 242, 255); // #F2F2F2
        constexpr ImU32 kMuted     = IM_COL32(255, 255, 255, 140); // 0.55
        constexpr ImU32 kLine      = IM_COL32(255, 255, 255, 26);  // 0.10
        constexpr ImU32 kCard      = IM_COL32(255, 255, 255, 13);  // 0.05
        constexpr ImU32 kDark      = IM_COL32(42, 36, 20, 255);    // #2A2414
        constexpr ImU32 kThumbRing = IM_COL32(28, 30, 34, 255);

        constexpr float kBaseW = 640.0f;
        constexpr float kBaseH = 416.0f;
        constexpr float kPi    = 3.14159265358979f;
        constexpr float kSizeMul[3] = { 0.88f, 1.0f, 1.12f };

        // ---- Helpers --------------------------------------------------------------------
        float Clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

        ImU32 LerpCol(ImU32 a, ImU32 b, float t) {
            ImVec4 ca = ImGui::ColorConvertU32ToFloat4(a);
            ImVec4 cb = ImGui::ColorConvertU32ToFloat4(b);
            return ImGui::ColorConvertFloat4ToU32(ImVec4(
                ca.x + (cb.x - ca.x) * t,
                ca.y + (cb.y - ca.y) * t,
                ca.z + (cb.z - ca.z) * t,
                ca.w + (cb.w - ca.w) * t));
        }

        ImU32 WithAlpha(ImU32 c, float a) {
            ImVec4 v = ImGui::ColorConvertU32ToFloat4(c);
            v.w *= Clamp01(a);
            return ImGui::ColorConvertFloat4ToU32(v);
        }

        float Anim(const char* key, float target, float speed = 16.0f) {
            float* v = ImGui::GetStateStorage()->GetFloatRef(ImGui::GetID(key), target);
            float k = ImGui::GetIO().DeltaTime * speed;
            if (k > 1.0f) k = 1.0f;
            *v += (target - *v) * k;
            return *v;
        }

        ImFont* PickFont(bool bold) {
            ImFont* f = bold ? FontLoader::GetMediumFont() : FontLoader::GetRegularFont();
            return f ? f : ImGui::GetFont();
        }

        ImVec2 TextSize(bool bold, float size, const char* s) {
            return PickFont(bold)->CalcTextSizeA(size, FLT_MAX, 0.0f, s);
        }

        void Text(ImDrawList* dl, bool bold, float size, ImVec2 pos, float lineH, ImU32 col, const char* s) {
            dl->AddText(PickFont(bold), size,
                        ImVec2(std::floor(pos.x), std::floor(pos.y + (lineH - size) * 0.5f)), col, s);
        }

        // ---- Vector Graphics (exact match to settings_menu.cpp) -------------------------
        ImVec2 Cubic(ImVec2 a, ImVec2 b, ImVec2 c, ImVec2 d, float t) {
            float u = 1.0f - t;
            float w0 = u * u * u, w1 = 3 * u * u * t, w2 = 3 * u * t * t, w3 = t * t * t;
            return ImVec2(a.x * w0 + b.x * w1 + c.x * w2 + d.x * w3,
                          a.y * w0 + b.y * w1 + c.y * w2 + d.y * w3);
        }

        void DrawStar(ImDrawList* dl, ImVec2 o, float sc, ImU32 col) {
            const ImVec2 seg[4][4] = {
                {{12, 1.5f}, {12.9f, 8.2f}, {15.8f, 11.1f}, {22.5f, 12}},
                {{22.5f, 12}, {15.8f, 12.9f}, {12.9f, 15.8f}, {12, 22.5f}},
                {{12, 22.5f}, {11.1f, 15.8f}, {8.2f, 12.9f}, {1.5f, 12}},
                {{1.5f, 12}, {8.2f, 11.1f}, {11.1f, 8.2f}, {12, 1.5f}},
            };
            const int kSteps = 12;
            ImVec2 pts[4 * kSteps];
            int n = 0;
            for (int s = 0; s < 4; ++s) {
                for (int i = 0; i < kSteps; ++i) {
                    ImVec2 p = Cubic(seg[s][0], seg[s][1], seg[s][2], seg[s][3], (float)i / kSteps);
                    pts[n++] = ImVec2(o.x + p.x * sc, o.y + p.y * sc);
                }
            }
            ImVec2 c(o.x + 12.0f * sc, o.y + 12.0f * sc);
            for (int i = 0; i < n; ++i) dl->AddTriangleFilled(c, pts[i], pts[(i + 1) % n], col);
            dl->AddPolyline(pts, n, col, ImDrawFlags_Closed, std::max(1.0f, sc));
        }

        void DrawIcon(ImDrawList* dl, int idx, ImVec2 c, float sc, ImU32 col) {
            const float s  = (18.0f / 24.0f) * sc;
            const float th = std::max(1.1f, 1.6f * s);
            auto P = [&](float x, float y) { return ImVec2(c.x + (x - 12.0f) * s, c.y + (y - 12.0f) * s); };
            auto L = [&](float x1, float y1, float x2, float y2) { dl->AddLine(P(x1, y1), P(x2, y2), col, th); };

            switch (idx) {
            case 0: // crosshair (Aimbot)
                dl->AddCircle(P(12, 12), 7.5f * s, col, 32, th);
                dl->AddCircle(P(12, 12), 2.0f * s, col, 16, th);
                L(12, 2, 12, 6); L(12, 18, 12, 22); L(2, 12, 6, 12); L(18, 12, 22, 12);
                break;
            case 1: // eye (Visuals)
                dl->PathLineTo(P(2, 12));
                dl->PathBezierCubicCurveTo(P(2, 12), P(5.6f, 5), P(12, 5));
                dl->PathBezierCubicCurveTo(P(18.4f, 5), P(22, 12), P(22, 12));
                dl->PathBezierCubicCurveTo(P(22, 12), P(18.4f, 19), P(12, 19));
                dl->PathBezierCubicCurveTo(P(5.6f, 19), P(2, 12), P(2, 12));
                dl->PathStroke(col, ImDrawFlags_Closed, th);
                dl->AddCircle(P(12, 12), 3.0f * s, col, 20, th);
                break;
            case 2: // chip (World / Loot)
                dl->AddRect(P(6, 6), P(18, 18), col, 2.0f * s, 0, th);
                dl->AddRect(P(9.5f, 9.5f), P(14.5f, 14.5f), col, 0.5f * s, 0, th);
                L(9, 2.5f, 9, 6);   L(15, 2.5f, 15, 6);   L(9, 18, 9, 21.5f);   L(15, 18, 15, 21.5f);
                L(2.5f, 9, 6, 9);   L(2.5f, 15, 6, 15);   L(18, 9, 21.5f, 9);   L(18, 15, 21.5f, 15);
                break;
            case 3: // sliders (Memory)
                L(4, 6, 13, 6);  L(17, 6, 20, 6);
                L(4, 12, 7, 12); L(11, 12, 20, 12);
                L(4, 18, 15, 18); L(19, 18, 20, 18);
                dl->AddCircle(P(15, 6), 2.0f * s, col, 16, th);
                dl->AddCircle(P(9, 12), 2.0f * s, col, 16, th);
                dl->AddCircle(P(17, 18), 2.0f * s, col, 16, th);
                break;
            case 4: { // gear (Settings)
                const float rIn = 7.0f, rOut = 9.6f;
                for (int k = 0; k < 8; ++k) {
                    float a = k * kPi / 4.0f;
                    const float off[4] = {-0.30f, -0.17f, 0.17f, 0.30f};
                    const float rad[4] = {rIn, rOut, rOut, rIn};
                    for (int j = 0; j < 4; ++j)
                        dl->PathLineTo(P(12 + std::cos(a + off[j]) * rad[j], 12 + std::sin(a + off[j]) * rad[j]));
                }
                dl->PathStroke(col, ImDrawFlags_Closed, th);
                dl->AddCircle(P(12, 12), 3.0f * s, col, 20, th);
                break;
            }
            default: break;
            }
        }

        // ---- Widgets (exact match to settings_menu.cpp) ---------------------------------
        void Card(ImDrawList* dl, ImVec2 a, ImVec2 b, float sc, const char* title, const char* sub) {
            dl->AddRectFilled(a, b, kCard, 12.0f * sc);
            dl->AddRect(ImVec2(a.x + 0.5f, a.y + 0.5f), ImVec2(b.x - 0.5f, b.y - 0.5f),
                        kLine, 12.0f * sc, 0, 1.0f);
            Text(dl, true,  14.0f * sc, ImVec2(a.x + 15.0f * sc, a.y + 13.0f * sc), 18.0f * sc, kText,  title);
            Text(dl, false, 10.0f * sc, ImVec2(a.x + 15.0f * sc, a.y + 31.0f * sc), 14.0f * sc, kMuted, sub);
        }

        void Toggle(ImDrawList* dl, const char* id, ImVec2 pos, float sc, bool* v) {
            const float w = 36.0f * sc, h = 20.0f * sc;
            ImGui::SetCursorScreenPos(pos);
            if (ImGui::InvisibleButton(id, ImVec2(w, h))) *v = !*v;

            ImGui::PushID(id);
            float t = Anim("##anim", *v ? 1.0f : 0.0f);
            ImGui::PopID();

            dl->AddRectFilled(pos, ImVec2(pos.x + w, pos.y + h),
                              LerpCol(IM_COL32(255, 255, 255, 46), kAccent, t), h * 0.5f);
            ImVec2 kc(pos.x + 10.0f * sc + 16.0f * sc * t, pos.y + h * 0.5f);
            dl->AddCircleFilled(ImVec2(kc.x, kc.y + sc), 7.5f * sc, IM_COL32(0, 0, 0, 70), 24);
            dl->AddCircleFilled(kc, 7.0f * sc, IM_COL32_WHITE, 24);
        }

        void Segmented(ImDrawList* dl, const char* id, ImVec2 pos, float w, float sc,
                       const char* const* items, int count, int* current) {
            const float h = 30.0f * sc;
            dl->AddRectFilled(pos, ImVec2(pos.x + w, pos.y + h), IM_COL32(0, 0, 0, 64), h * 0.5f);
            dl->AddRect(ImVec2(pos.x + 0.5f, pos.y + 0.5f), ImVec2(pos.x + w - 0.5f, pos.y + h - 0.5f),
                        kLine, h * 0.5f, 0, 1.0f);

            const float pad  = 4.0f * sc;
            const float gap  = 2.0f * sc;
            const float segW = (w - pad * 2.0f - gap * (count - 1)) / count;
            const float segH = h - pad * 2.0f;

            ImGui::PushID(id);
            float pill = Anim("##pill", (float)*current, 18.0f);
            ImVec2 pa(pos.x + pad + pill * (segW + gap), pos.y + pad);
            dl->AddRectFilled(pa, ImVec2(pa.x + segW, pa.y + segH), kAccent, segH * 0.5f);

            for (int i = 0; i < count; ++i) {
                ImVec2 a(pos.x + pad + i * (segW + gap), pos.y + pad);
                ImGui::SetCursorScreenPos(a);
                ImGui::PushID(i);
                if (ImGui::InvisibleButton("##seg", ImVec2(segW, segH))) *current = i;
                bool hovered = ImGui::IsItemHovered();
                ImGui::PopID();

                bool active = (*current == i);
                ImU32 tc = active ? kDark : (hovered ? kText : kMuted);
                ImVec2 ts = TextSize(active, 11.0f * sc, items[i]);
                Text(dl, active, 11.0f * sc, ImVec2(a.x + (segW - ts.x) * 0.5f, a.y), segH, tc, items[i]);
            }
            ImGui::PopID();
        }

        void SliderInt(ImDrawList* dl, const char* id, ImVec2 pos, float w, float sc, int* v, int vmin, int vmax) {
            const float h = 14.0f * sc;
            const float r = 7.0f * sc;
            ImGui::SetCursorScreenPos(pos);
            ImGui::InvisibleButton(id, ImVec2(w, h));
            if (ImGui::IsItemActive()) {
                float t = Clamp01((ImGui::GetIO().MousePos.x - (pos.x + r)) / std::max(1.0f, w - h));
                *v = vmin + (int)std::lround(t * (float)(vmax - vmin));
            }

            float t  = Clamp01((float)(*v - vmin) / (float)std::max(1, vmax - vmin));
            float cy = pos.y + r;
            float cx = pos.x + r + (w - h) * t;
            dl->AddRectFilled(ImVec2(pos.x, cy - 2.0f * sc), ImVec2(pos.x + w, cy + 2.0f * sc),
                              IM_COL32(255, 255, 255, 36), 2.0f * sc);
            if (cx > pos.x)
                dl->AddRectFilled(ImVec2(pos.x, cy - 2.0f * sc), ImVec2(cx, cy + 2.0f * sc), kAccent, 2.0f * sc);
            dl->AddCircleFilled(ImVec2(cx, cy), 8.0f * sc, IM_COL32(255, 255, 255, 64), 24);
            dl->AddCircleFilled(ImVec2(cx, cy), 7.0f * sc, kThumbRing, 24);
            dl->AddCircleFilled(ImVec2(cx, cy), 4.0f * sc, IM_COL32_WHITE, 24);
        }

        void SliderFloat(ImDrawList* dl, const char* id, ImVec2 pos, float w, float sc, float* v, float vmin, float vmax) {
            const float h = 14.0f * sc;
            const float r = 7.0f * sc;
            ImGui::SetCursorScreenPos(pos);
            ImGui::InvisibleButton(id, ImVec2(w, h));
            if (ImGui::IsItemActive()) {
                float t = Clamp01((ImGui::GetIO().MousePos.x - (pos.x + r)) / std::max(1.0f, w - h));
                *v = vmin + t * (vmax - vmin);
            }

            float t  = Clamp01((*v - vmin) / std::max(0.0001f, vmax - vmin));
            float cy = pos.y + r;
            float cx = pos.x + r + (w - h) * t;
            dl->AddRectFilled(ImVec2(pos.x, cy - 2.0f * sc), ImVec2(pos.x + w, cy + 2.0f * sc),
                              IM_COL32(255, 255, 255, 36), 2.0f * sc);
            if (cx > pos.x)
                dl->AddRectFilled(ImVec2(pos.x, cy - 2.0f * sc), ImVec2(cx, cy + 2.0f * sc), kAccent, 2.0f * sc);
            dl->AddCircleFilled(ImVec2(cx, cy), 8.0f * sc, IM_COL32(255, 255, 255, 64), 24);
            dl->AddCircleFilled(ImVec2(cx, cy), 7.0f * sc, kThumbRing, 24);
            dl->AddCircleFilled(ImVec2(cx, cy), 4.0f * sc, IM_COL32_WHITE, 24);
        }

        void Checkbox(ImDrawList* dl, const char* label, ImVec2 pos, float sc, bool* v) {
            const float sz = 16.0f * sc;
            ImVec2 ts = TextSize(false, 12.0f * sc, label);
            ImGui::SetCursorScreenPos(pos);
            if (ImGui::InvisibleButton(label, ImVec2(26.0f * sc + ts.x, sz))) *v = !*v;
            bool hovered = ImGui::IsItemHovered();

            ImGui::PushID(label);
            float t = Anim("##anim", *v ? 1.0f : 0.0f);
            ImGui::PopID();

            ImU32 border = *v ? kAccent : (hovered ? IM_COL32(255, 255, 255, 102) : IM_COL32(255, 255, 255, 64));
            dl->AddRectFilled(pos, ImVec2(pos.x + sz, pos.y + sz),
                              LerpCol(IM_COL32(255, 255, 255, 10), kAccent, t), 4.0f * sc);
            dl->AddRect(ImVec2(pos.x + 0.5f, pos.y + 0.5f), ImVec2(pos.x + sz - 0.5f, pos.y + sz - 0.5f),
                        LerpCol(border, kAccent, t), 4.0f * sc, 0, 1.0f);

            if (t > 0.01f) {
                const float k = (10.0f / 12.0f) * sc;
                ImVec2 pts[3] = {
                    ImVec2(pos.x + 3.0f * sc + 2.5f * k, pos.y + 3.0f * sc + 6.2f * k),
                    ImVec2(pos.x + 3.0f * sc + 5.0f * k, pos.y + 3.0f * sc + 8.5f * k),
                    ImVec2(pos.x + 3.0f * sc + 9.5f * k, pos.y + 3.0f * sc + 3.5f * k),
                };
                dl->AddPolyline(pts, 3, WithAlpha(kDark, t), ImDrawFlags_None, std::max(1.4f, 2.0f * sc));
            }
            Text(dl, false, 12.0f * sc, ImVec2(pos.x + 26.0f * sc, pos.y), sz, kText, label);
        }

        void DrawWindowShadow(ImDrawList* dl, ImVec2 o, float w, float h, float sc) {
            const int kLayers = 18;
            for (int i = kLayers; i >= 1; --i) {
                float e = 30.0f * sc * (float)i / kLayers;
                dl->AddRectFilled(ImVec2(o.x - e, o.y + 20.0f * sc - e),
                                  ImVec2(o.x + w + e, o.y + h + 20.0f * sc + e),
                                  IM_COL32(0, 0, 0, 9), 16.0f * sc + e);
            }
        }

        // ---- Watermark (only trigger to open/close menu) --------------------------------
        void DrawWatermark(float s) {
            const char* label = "@AboutPubgM";
            ImFont* mediumFont = FontLoader::GetMediumFont();
            if (mediumFont) ImGui::PushFont(mediumFont);

            const ImVec2 textSize = ImGui::CalcTextSize(label);
            const float padX = 16.0f * s;
            const float padY = 7.0f * s;
            const int players = CornerBox::GetEnemyPlayerCount();
            const int bots = CornerBox::GetEnemyBotCount();
            static int shownPlayers = 0, shownBots = 0;
            static float playerAlpha = 0.0f, botAlpha = 0.0f, labelAlpha = 1.0f;
            static float contentWidth = 0.0f;
            if (players > 0) shownPlayers = players;
            if (bots > 0) shownBots = bots;

            const float dt = std::clamp(ImGui::GetIO().DeltaTime, 0.0005f, 0.05f);
            const float blend = 1.0f - std::exp(-12.0f * dt);
            playerAlpha += ((players > 0 ? 1.0f : 0.0f) - playerAlpha) * blend;
            botAlpha    += ((bots > 0 ? 1.0f : 0.0f) - botAlpha) * blend;
            labelAlpha  += (((players == 0 && bots == 0) ? 1.0f : 0.0f) - labelAlpha) * blend;

            char playerText[16], botText[16];
            std::snprintf(playerText, sizeof(playerText), "%d", shownPlayers);
            std::snprintf(botText, sizeof(botText), "%d", shownBots);

            ImFont* iconFont = FontLoader::GetIconFont();
            const float iconSize = textSize.y;
            const float iconGap = 5.0f * s;
            const float groupGap = 14.0f * s;
            const float playerWidth = iconSize + iconGap + ImGui::CalcTextSize(playerText).x;
            const float botWidth = iconSize + iconGap + ImGui::CalcTextSize(botText).x;
            const float countersWidth = playerWidth * playerAlpha + botWidth * botAlpha
                                      + groupGap * playerAlpha * botAlpha;
            const float targetWidth = textSize.x * labelAlpha + countersWidth;
            if (contentWidth <= 0.0f) contentWidth = textSize.x;
            contentWidth += (targetWidth - contentWidth) * blend;

            const ImVec2 pillSize(contentWidth + padX * 2.0f, textSize.y + padY * 2.0f);
            const ImGuiIO& io = ImGui::GetIO();
            const ImVec2 pillPos((io.DisplaySize.x - pillSize.x) * 0.5f, 14.0f * s);

            ImGui::SetNextWindowPos(pillPos, ImGuiCond_Always);
            ImGui::SetNextWindowSize(pillSize, ImGuiCond_Always);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

            const ImGuiWindowFlags wmFlags =
                ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoBackground;

            if (ImGui::Begin("###Watermark", nullptr, wmFlags)) {
                ImDrawList* dl = ImGui::GetWindowDrawList();
                const ImVec2 pMin = pillPos;
                const ImVec2 pMax(pillPos.x + pillSize.x, pillPos.y + pillSize.y);
                const float rounding = pillSize.y * 0.5f;

                dl->AddRectFilled(pMin, pMax, IM_COL32(28, 30, 34, 215), rounding);
                dl->AddRect(pMin, pMax, kLine, rounding, 0, 1.0f);

                if (labelAlpha > 0.005f) {
                    const ImVec2 textPos(pillPos.x + (pillSize.x - textSize.x) * 0.5f,
                                         pillPos.y + padY + (1.0f - labelAlpha) * 4.0f * s);
                    const int vtxStart = dl->VtxBuffer.Size;
                    dl->AddText(textPos, WithAlpha(kText, labelAlpha), label);
                    const int vtxEnd = dl->VtxBuffer.Size;
                    const float t = 0.5f + 0.5f * std::sin(static_cast<float>(ImGui::GetTime()) * 1.6f);
                    const float span = textSize.x * 1.15f;
                    const float startX = textPos.x - span * 0.5f + t * span;
                    ImGui::ShadeVertsLinearColorGradientKeepAlpha(
                        dl, vtxStart, vtxEnd,
                        ImVec2(startX, textPos.y), ImVec2(startX + span, textPos.y),
                        kMuted, kAccent
                    );
                }

                float x = pillPos.x + (pillSize.x - countersWidth) * 0.5f;
                auto drawCounter = [&](const char* icon, const char* number, float alpha, float width) {
                    if (alpha > 0.005f) {
                        const ImU32 color = WithAlpha(kText, alpha);
                        const float y = pillPos.y + padY + (1.0f - alpha) * 4.0f * s;
                        if (iconFont) dl->AddText(iconFont, iconSize, ImVec2(x, y), color, icon);
                        dl->AddText(ImVec2(x + iconSize + iconGap, y), color, number);
                    }
                    x += width * alpha;
                };
                drawCounter(ICON_RI_USER_LINE, playerText, playerAlpha, playerWidth);
                x += groupGap * playerAlpha * botAlpha;
                drawCounter(ICON_RI_ROBOT_LINE, botText, botAlpha, botWidth);

                ImGui::SetCursorScreenPos(pillPos);
                if (ImGui::InvisibleButton("##watermark_toggle", pillSize)) {
                    s_menuOpen = !s_menuOpen;
                }
            }
            ImGui::End();
            ImGui::PopStyleVar(2);
            if (mediumFont) ImGui::PopFont();
        }

    } // namespace

    // ---- Public API -----------------------------------------------------------------
    void Menu::InitShadow() {}
    void Menu::Shutdown() {}

    bool Menu::IsCornerBoxEnabled()          { return s_cornerBoxEnabled; }
    bool Menu::Is3DBoxEnabled()              { return s_threeDBoxEnabled; }
    bool Menu::IsSkeletonEnabled()           { return s_skeletonEnabled; }
    bool Menu::IsPlayerInfoEnabled()         { return s_playerInfoEnabled; }
    bool Menu::IsPlayerInfoNameEnabled()     { return s_playerInfoName; }
    bool Menu::IsPlayerInfoHealthEnabled()   { return s_playerInfoHealth; }
    bool Menu::IsPlayerInfoDistanceEnabled() { return s_playerInfoDistance; }
    bool Menu::IsHealthBarEnabled()          { return s_healthBarEnabled; }
    bool Menu::IsWeaponHeldEnabled()         { return s_weaponHeldEnabled; }
    bool Menu::IsSnaplineEnabled()           { return s_snaplineEnabled; }

    bool Menu::IsVehicleEspEnabled()         { return s_vehicleEspEnabled; }
    bool Menu::IsLootboxEspEnabled()         { return s_lootboxEspEnabled; }
    bool Menu::IsAirDropEspEnabled()         { return s_airDropEspEnabled; }
    bool Menu::IsItemEspEnabled()            { return s_itemEspEnabled; }
    bool Menu::IsGrenadeEspEnabled()         { return s_grenadeEspEnabled; }

    bool Menu::IsAimbotEnabled()             { return s_aimbotEnabled; }
    bool Menu::IsAimShowFovEnabled()         { return s_aimShowFov; }
    bool Menu::IsAimVisibleOnlyEnabled()     { return s_aimVisibleOnly; }
    int  Menu::GetAimTargetBone()            { return s_aimBone; }
    float Menu::GetAimFov()                  { return static_cast<float>(s_aimFov); }
    float Menu::GetAimSmooth()               { return static_cast<float>(s_aimSmooth); }

    // Disabled / removed crashing features (kept returning false for safe linking)
    bool Menu::IsSilentAimEnabled()          { return false; }
    bool Menu::IsBulletTrackEnabled()        { return false; }
    bool Menu::IsBulletTracersEnabled()      { return false; }
    bool Menu::IsMemNoRecoilEnabled()        { return false; }
    bool Menu::IsMemUnlockFpsEnabled()       { return false; }

    bool Menu::IsMemZeroSpreadEnabled()      { return s_memZeroSpread; }
    bool Menu::IsMemSmallCrosshairEnabled()  { return s_memSmallCrosshair; }
    bool Menu::IsMemInstantHitEnabled()      { return s_memInstantHit; }
    bool Menu::IsMemFastReloadEnabled()      { return s_memFastReload; }
    bool Menu::IsMemRapidFireEnabled()       { return s_memRapidFire; }
    bool Menu::IsMemFastScopeEnabled()       { return s_memFastScope; }
    bool Menu::IsMemHitEffectEnabled()       { return s_memHitEffect; }

    bool Menu::IsMemFastSwitchEnabled()      { return s_memFastSwitch; }
    bool Menu::IsMemWideViewEnabled()        { return s_memWideView; }
    float Menu::GetMemWideViewFov()          { return static_cast<float>(s_memWideViewFov); }
    bool Menu::IsMemSpeedBoostEnabled()      { return s_memSpeedBoost; }
    bool Menu::IsMemHighJumpEnabled()        { return s_memHighJump; }
    bool Menu::IsMemNoFogEnabled()           { return s_memNoFog; }

    void Menu::Draw() {
        // Do not create fonts or mutate the global ImGui style here:
        // Menu::Draw() runs inside an active ImGui frame, when the font atlas
        // is locked. Use the already-built default font; NeonGlass widgets
        // automatically fall back to ImGui::GetFont().
        static bool collapsed = false;
        NeonGlass::GetTheme().glow = 1.0f;
        NeonGlass::GetTheme().animate = true;

        NeonGlass::GetTheme().scale = std::max(0.65f, UI::Style::GetScale() * kSizeMul[std::clamp(s_scaleMode, 0, 2)]);
        NeonGlass::GetTheme().alpha = s_bgOpacity;
        DrawWatermark(std::max(0.75f, UI::Style::GetScale()));
        if (!s_menuOpen) return;

        const char* tabs[5] = { "AIM MENU", "VISUAL", "VEHICLE", "Extras", "Tools" };
        if (NeonGlass::BeginMenu("##fix67_neonglass", "ZoloCheat-PUBG MOBILE-ESP+AIM2.0", &collapsed)) {
            for (int i = 0; i < 5; ++i)
                if (NeonGlass::NavButton(tabs[i], s_activeTab == i, i))
                    s_activeTab = i;

            NeonGlass::BeginContent(s_activeTab);
            char fps[32];
            std::snprintf(fps, sizeof(fps), "FPS: %.1f", ImGui::GetIO().Framerate);

            if (s_activeTab == 0) {
                NeonGlass::Header("AIM MENU", fps);
                NeonGlass::Checkbox("Aimbot", &s_aimbotEnabled);
                NeonGlass::Checkbox("Show FOV", &s_aimShowFov);
                NeonGlass::Checkbox("Visible Only", &s_aimVisibleOnly);
                static const char* bones[] = { "Head", "Neck", "Chest", "Closest" };
                NeonGlass::Combo("Target Bone", &s_aimBone, bones, 4);
                float fov = (float)s_aimFov;
                if (NeonGlass::SliderFloat("FOV", &fov, 20.0f, 150.0f, "%.0f"))
                    s_aimFov = (int)std::lround(fov);
                float smooth = (float)s_aimSmooth;
                if (NeonGlass::SliderFloat("Smoothing", &smooth, 1.0f, 10.0f, "%.0f"))
                    s_aimSmooth = (int)std::lround(smooth);
            } else if (s_activeTab == 1) {
                NeonGlass::Header("VISUAL", fps);
                NeonGlass::BeginGrid();
                NeonGlass::Checkbox("Corner Box", &s_cornerBoxEnabled);
                NeonGlass::Checkbox("3D Box", &s_threeDBoxEnabled);
                NeonGlass::Checkbox("Skeleton", &s_skeletonEnabled);
                NeonGlass::Checkbox("Health Bar", &s_healthBarEnabled);
                NeonGlass::NextGridColumn();
                NeonGlass::Checkbox("Player Info", &s_playerInfoEnabled);
                NeonGlass::Checkbox("Name", &s_playerInfoName);
                NeonGlass::Checkbox("Health", &s_playerInfoHealth);
                NeonGlass::Checkbox("Distance", &s_playerInfoDistance);
                NeonGlass::Checkbox("Weapon Held", &s_weaponHeldEnabled);
                NeonGlass::Checkbox("Snapline", &s_snaplineEnabled);
                NeonGlass::EndGrid();
            } else if (s_activeTab == 2) {
                NeonGlass::Header("VEHICLE", fps);
                NeonGlass::BeginGrid();
                NeonGlass::Checkbox("Vehicle ESP", &s_vehicleEspEnabled);
                NeonGlass::Checkbox("Lootbox ESP", &s_lootboxEspEnabled);
                NeonGlass::Checkbox("AirDrop ESP", &s_airDropEspEnabled);
                NeonGlass::NextGridColumn();
                NeonGlass::Checkbox("Item ESP", &s_itemEspEnabled);
                NeonGlass::Checkbox("Grenade ESP", &s_grenadeEspEnabled);
                NeonGlass::EndGrid();
            } else if (s_activeTab == 3) {
                NeonGlass::Header("Extras", fps);
                NeonGlass::BeginGrid();
                NeonGlass::Checkbox("Zero Spread", &s_memZeroSpread);
                NeonGlass::Checkbox("Small Crosshair", &s_memSmallCrosshair);
                NeonGlass::Checkbox("Instant Hit", &s_memInstantHit);
                NeonGlass::Checkbox("Fast Reload", &s_memFastReload);
                NeonGlass::NextGridColumn();
                NeonGlass::Checkbox("Rapid Fire", &s_memRapidFire);
                NeonGlass::Checkbox("Fast Scope", &s_memFastScope);
                NeonGlass::Checkbox("Hit Effect", &s_memHitEffect);
                NeonGlass::Checkbox("Fast Switch", &s_memFastSwitch);
                NeonGlass::Checkbox("Wide View", &s_memWideView);
                NeonGlass::Checkbox("Speed Boost", &s_memSpeedBoost);
                NeonGlass::Checkbox("High Jump", &s_memHighJump);
                NeonGlass::Checkbox("No Fog", &s_memNoFog);
                NeonGlass::EndGrid();
                float wideFov = (float)s_memWideViewFov;
                if (NeonGlass::SliderFloat("Wide View FOV", &wideFov, 90.0f, 130.0f, "%.0f"))
                    s_memWideViewFov = (int)std::lround(wideFov);
            } else {
                NeonGlass::Header("Tools", fps);
                NeonGlass::SliderFloat("Menu opacity", &s_bgOpacity, 0.50f, 1.0f, "%.2f");
                NeonGlass::GetTheme().alpha = s_bgOpacity;
                static const char* scales[] = { "Compact", "Default", "Large" };
                NeonGlass::Combo("Menu scale", &s_scaleMode, scales, 3);
                static const char* glowModes[] = { "On", "Off" };
                static int glowMode = 0;
                if (NeonGlass::Combo("Neon glow", &glowMode, glowModes, 2))
                    NeonGlass::GetTheme().glow = glowMode == 0 ? 1.0f : 0.0f;
                static const char* animModes[] = { "On", "Off" };
                static int animMode = 0;
                if (NeonGlass::Combo("Animation", &animMode, animModes, 2))
                    NeonGlass::GetTheme().animate = animMode == 0;
                NeonGlass::Checkbox("Show subtle dots", &s_showDots);
            }
            NeonGlass::EndContent();
        }
        NeonGlass::EndMenu();
    }

}
