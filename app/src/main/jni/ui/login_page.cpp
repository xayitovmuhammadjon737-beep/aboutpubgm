#include "login_page.h"
#include "style.h"
#include "fonts/font_loader.h"
#include "widgets/checkbox.h"
#include "../core/clipboard.h"
#include "../core/login/login.h"
#include "imgui.h"
#include "imgui_internal.h"

#include <GLES3/gl3.h>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace UI {

    namespace {

        GLuint s_loginShadowTex = 0;
        constexpr float kShadowMargin  = 54.0f;
        constexpr float kShadowOffsetY = 12.0f;
        constexpr float kLoginWidth    = 440.0f;
        constexpr float kLoginHeight   = 295.0f;

        char s_licenseKey[256]    = "";
        bool s_rememberKey        = true;
        bool s_loggedIn           = false;
        bool s_initialized        = false;

        Auth::State s_lastAuthState = Auth::State::Idle;
        int   s_statusType          = 0;                                 
        char  s_statusMsg[192]      = "";
        float s_statusAlpha         = 0.0f;
        float s_dissolveAlpha       = 1.0f;
        float s_successTimer        = 0.0f;
        float s_spinnerTime         = 0.0f;

        GLuint CreateShadowTex(float winW, float winH, float rounding, float sigma, float margin) {
            const float scale = 0.5f;
            const int m  = static_cast<int>(std::ceil(margin * scale));
            const int rw = static_cast<int>(std::round(winW * scale));
            const int rh = static_cast<int>(std::round(winH * scale));
            const int w  = rw + m * 2;
            const int h  = rh + m * 2;
            const float r = rounding * scale;
            const float s = sigma * scale;

            std::vector<float> mask(static_cast<size_t>(w) * h, 0.0f);
            const float cx = static_cast<float>(w) * 0.5f;
            const float cy = static_cast<float>(h) * 0.5f;
            const float halfW = static_cast<float>(rw) * 0.5f;
            const float halfH = static_cast<float>(rh) * 0.5f;

            for (int y = 0; y < h; ++y) {
                for (int x = 0; x < w; ++x) {
                    const float px = static_cast<float>(x) + 0.5f;
                    const float py = static_cast<float>(y) + 0.5f;
                    const float qx = std::fabs(px - cx) - (halfW - r);
                    const float qy = std::fabs(py - cy) - (halfH - r);
                    const float dist = std::hypot((std::max)(qx, 0.0f), (std::max)(qy, 0.0f))
                                     + (std::min)((std::max)(qx, qy), 0.0f) - r;
                    mask[static_cast<size_t>(y) * w + x] = std::clamp(0.5f - dist, 0.0f, 1.0f);
                }
            }

            const int radius = static_cast<int>(std::ceil(s * 3.0f));
            std::vector<float> kernel(static_cast<size_t>(radius) * 2 + 1);
            float sum = 0.0f;
            for (int k = -radius; k <= radius; ++k) {
                const float val = std::exp(-static_cast<float>(k * k) / (2.0f * s * s));
                kernel[static_cast<size_t>(k + radius)] = val;
                sum += val;
            }
            for (float &v : kernel) v /= sum;

            std::vector<float> temp(static_cast<size_t>(w) * h, 0.0f);
            for (int y = 0; y < h; ++y) {
                const size_t row = static_cast<size_t>(y) * w;
                for (int x = 0; x < w; ++x) {
                    float acc = 0.0f;
                    for (int k = -radius; k <= radius; ++k) {
                        const int sx = std::clamp(x + k, 0, w - 1);
                        acc += mask[row + sx] * kernel[static_cast<size_t>(k + radius)];
                    }
                    temp[row + x] = acc;
                }
            }

            std::vector<std::uint8_t> rgba(static_cast<size_t>(w) * h * 4, 0);
            for (int y = 0; y < h; ++y) {
                for (int x = 0; x < w; ++x) {
                    float acc = 0.0f;
                    for (int k = -radius; k <= radius; ++k) {
                        const int sy = std::clamp(y + k, 0, h - 1);
                        acc += temp[static_cast<size_t>(sy) * w + x] * kernel[static_cast<size_t>(k + radius)];
                    }
                    const float alphaF = std::clamp(acc, 0.0f, 1.0f);
                    const size_t idx = (static_cast<size_t>(y) * w + x) * 4;
                    rgba[idx + 3] = static_cast<std::uint8_t>(std::round(alphaF * 255.0f));
                }
            }

            GLuint tex = 0;
            glGenTextures(1, &tex);
            if (!tex) return 0;

            glBindTexture(GL_TEXTURE_2D, tex);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
            glBindTexture(GL_TEXTURE_2D, 0);
            return tex;
        }

        std::string TrimKey(const char *value) {
            std::string text = value ? value : "";
            size_t begin = 0;
            size_t end   = text.size();
            while (begin < end && std::isspace(static_cast<unsigned char>(text[begin]))) ++begin;
            while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) --end;
            return text.substr(begin, end - begin);
        }

        void SetStatus(const char *msg, int type) {
            std::snprintf(s_statusMsg, sizeof(s_statusMsg), "%s", msg ? msg : "");
            s_statusType  = type;
            s_statusAlpha = 1.0f;
        }

        void DrawGradientTitle(ImDrawList *drawList, const ImVec2 &textPos, const ImVec2 &textSize, const char *text) {
            const int vtxStart = drawList->VtxBuffer.Size;
            drawList->AddText(textPos, IM_COL32(255, 255, 255, 255), text);
            const int vtxEnd = drawList->VtxBuffer.Size;

            const float t = 0.5f + 0.5f * std::sin(static_cast<float>(ImGui::GetTime()) * 1.6f);
            const float span = textSize.x * 1.15f;
            const float startX = textPos.x - span * 0.5f + t * span;

            ImGui::ShadeVertsLinearColorGradientKeepAlpha(
                drawList,
                vtxStart,
                vtxEnd,
                ImVec2(startX, textPos.y),
                ImVec2(startX + span, textPos.y),
                IM_COL32(82, 82, 91, 255),
                IM_COL32(212, 212, 216, 255)
            );
        }

    }             

    void LoginPage::Init() {
        if (s_loginShadowTex) {
            glDeleteTextures(1, &s_loginShadowTex);
            s_loginShadowTex = 0;
        }
        const float s = UI::Style::GetScale();
        s_loginShadowTex = CreateShadowTex(kLoginWidth * s, kLoginHeight * s, 8.0f * s, 18.0f * s, kShadowMargin * s);

        if (!s_initialized) {
            s_initialized   = true;
            s_loggedIn      = false;
            s_rememberKey   = true;
            s_dissolveAlpha = 1.0f;
            s_successTimer  = 0.0f;
            s_statusMsg[0]  = '\0';

            Auth::Initialize();

            const std::string saved = Auth::GetSavedKey();
            if (!saved.empty()) {
                std::snprintf(s_licenseKey, sizeof(s_licenseKey), "%s", saved.c_str());
                s_rememberKey = true;
            }
        }
    }

    void LoginPage::Shutdown() {
        if (s_loginShadowTex) {
            glDeleteTextures(1, &s_loginShadowTex);
            s_loginShadowTex = 0;
        }
    }

    bool LoginPage::IsLoggedIn() {
        return s_loggedIn;
    }

    void LoginPage::Draw() {
        if (s_loggedIn) return;

        const float s  = UI::Style::GetScale();
        const float dt = std::clamp(ImGui::GetIO().DeltaTime, 0.0f, 0.05f);
        s_spinnerTime += dt;

        const Auth::State curState = Auth::GetState();
        if (curState != s_lastAuthState) {
            s_lastAuthState = curState;
            const std::string msg = Auth::GetMessage();
            if (curState == Auth::State::Connecting) {
                SetStatus(msg.empty() ? "Connecting..." : msg.c_str(), 0);
            } else if (curState == Auth::State::Verifying) {
                SetStatus(msg.empty() ? "Verifying license key..." : msg.c_str(), 0);
            } else if (curState == Auth::State::Success) {
                if (s_rememberKey) {
                    const std::string trimmed = TrimKey(s_licenseKey);
                    if (!trimmed.empty()) Auth::SaveKey(trimmed);
                } else {
                    Auth::ClearSavedKey();
                }
                SetStatus(msg.empty() ? "Login successful" : msg.c_str(), 1);
                s_successTimer = 0.0f;
            } else if (curState == Auth::State::Failed) {
                SetStatus(msg.empty() ? "Invalid license key" : msg.c_str(), 2);
            }
        }

        if (curState == Auth::State::Success) {
            s_successTimer += dt;
            if (s_successTimer > 0.25f) {
                s_dissolveAlpha = std::max(0.0f, s_dissolveAlpha - dt * 3.5f);
                if (s_dissolveAlpha <= 0.01f) {
                    s_loggedIn = true;
                    return;
                }
            }
        }

        const ImGuiIO &io = ImGui::GetIO();
        const ImVec2 winSize(kLoginWidth * s, kLoginHeight * s);
        const ImVec2 centerPos(
            (io.DisplaySize.x - winSize.x) * 0.5f,
            (io.DisplaySize.y - winSize.y) * 0.5f
        );

        ImGui::SetNextWindowSize(winSize, ImGuiCond_Always);
        ImGui::SetNextWindowPos(centerPos, ImGuiCond_FirstUseEver);
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, s_dissolveAlpha);

        ImFont *mediumFont = FontLoader::GetMediumFont();
        if (mediumFont) ImGui::PushFont(mediumFont);

        const ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;
        if (ImGui::Begin("###Login", nullptr, flags)) {
            const char *title = "@AboutPubgM";
            const ImVec2 winPos = ImGui::GetWindowPos();
            const ImVec2 curSize = ImGui::GetWindowSize();
            ImDrawList *drawList = ImGui::GetWindowDrawList();

            if (s_loginShadowTex) {
                const float margin = kShadowMargin * s;
                const float offsetY = kShadowOffsetY * s;
                ImGui::GetBackgroundDrawList()->AddImage(
                    reinterpret_cast<ImTextureID>(static_cast<std::uintptr_t>(s_loginShadowTex)),
                    ImVec2(winPos.x - margin, winPos.y - margin + offsetY),
                    ImVec2(winPos.x + curSize.x + margin, winPos.y + curSize.y + margin + offsetY),
                    ImVec2(0.0f, 0.0f),
                    ImVec2(1.0f, 1.0f),
                    IM_COL32(0, 0, 0, static_cast<int>(195.0f * s_dissolveAlpha))
                );
            }

            const float titleBarHeight = ImGui::GetFrameHeight();
            const ImVec2 textSize = ImGui::CalcTextSize(title);
            const ImVec2 textPos(
                winPos.x + (curSize.x - textSize.x) * 0.5f,
                winPos.y + (titleBarHeight - textSize.y) * 0.5f
            );

            drawList->PushClipRect(winPos, ImVec2(winPos.x + curSize.x, winPos.y + titleBarHeight), false);
            DrawGradientTitle(drawList, textPos, textSize, title);
            drawList->PopClipRect();

            ImFont *regularFont = FontLoader::GetRegularFont();
            if (regularFont) ImGui::PushFont(regularFont);

            const float pad = 12.0f * s;
            ImGui::SetCursorPos(ImVec2(pad + 6.0f * s, titleBarHeight + 14.0f * s));
            ImGui::TextColored(ImVec4(0.89f, 0.89f, 0.91f, 1.0f), "Authorization");
            ImGui::SetCursorPosX(pad + 6.0f * s);
            ImGui::TextColored(ImVec4(0.55f, 0.55f, 0.60f, 1.0f), "Enter your license key to continue");

            ImGui::Dummy(ImVec2(0.0f, 10.0f * s));

            const float availW = ImGui::GetContentRegionAvail().x - 12.0f * s;
            const float pasteW = 72.0f * s;
            const float gap    = 8.0f * s;
            const float inputW = availW - pasteW - gap;

            ImGui::SetCursorPosX(pad + 6.0f * s);
            ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(24, 24, 27, 255));
            ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(39, 39, 42, 255));
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f * s);
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f * s, 9.0f * s));

            ImGui::SetNextItemWidth(inputW);
            const bool busy = Auth::IsBusy();
            if (busy) ImGui::BeginDisabled();
            ImGui::InputTextWithHint("##license_key", "License Key", s_licenseKey, sizeof(s_licenseKey));

            ImGui::SameLine(0.0f, gap);
            ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(34, 34, 38, 255));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(48, 48, 54, 255));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(60, 60, 68, 255));
            if (ImGui::Button("Paste", ImVec2(pasteW, 0.0f))) {
                const std::string clip = Core::Clipboard::GetText();
                std::string cleaned;
                cleaned.reserve(clip.size());
                for (unsigned char c : clip) {
                    if (!std::isspace(c)) cleaned.push_back(static_cast<char>(c));
                }
                if (!cleaned.empty()) {
                    std::snprintf(s_licenseKey, sizeof(s_licenseKey), "%s", cleaned.c_str());
                } else {
                    SetStatus("Clipboard is empty", 2);
                }
            }
            ImGui::PopStyleColor(3);
            if (busy) ImGui::EndDisabled();

            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor(2);

            ImGui::Dummy(ImVec2(0.0f, 6.0f * s));
            ImGui::SetCursorPosX(pad + 6.0f * s);
            Widgets::Checkbox("Auto-save key", &s_rememberKey);

            ImGui::Dummy(ImVec2(0.0f, 8.0f * s));

                             
            ImGui::SetCursorPosX(pad + 6.0f * s);
            const float btnH = 38.0f * s;
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f * s);
            ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(212, 212, 216, 255));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(235, 235, 240, 255));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(180, 180, 188, 255));
            ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(17, 17, 19, 255));

            if (busy) ImGui::BeginDisabled();
            if (ImGui::Button(busy ? "Verifying..." : "Sign In", ImVec2(availW, btnH))) {
                const std::string key = TrimKey(s_licenseKey);
                if (key.empty()) {
                    SetStatus("Please enter a license key", 2);
                } else {
                    if (s_rememberKey) Auth::SaveKey(key);
                    else Auth::ClearSavedKey();
                    Auth::Login(key, s_rememberKey);
                }
            }
            if (busy) ImGui::EndDisabled();

            ImGui::PopStyleColor(4);
            ImGui::PopStyleVar();

            if (s_statusMsg[0] != '\0') {
                ImGui::Dummy(ImVec2(0.0f, 6.0f * s));
                ImGui::SetCursorPosX(pad + 6.0f * s);
                ImVec4 stCol = (s_statusType == 1) ? ImVec4(0.20f, 0.86f, 0.47f, 1.0f)
                             : (s_statusType == 2) ? ImVec4(0.95f, 0.30f, 0.35f, 1.0f)
                                                   : ImVec4(0.65f, 0.65f, 0.70f, 1.0f);
                ImGui::TextColored(stCol, "%s", s_statusMsg);
            }

            if (regularFont) ImGui::PopFont();
        }
        ImGui::End();

        if (mediumFont) ImGui::PopFont();
        ImGui::PopStyleVar();
    }

}                
