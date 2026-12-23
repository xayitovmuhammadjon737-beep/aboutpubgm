#include "font_loader.h"
#include "SuisseIntl_Regular.h"
#include "SuisseIntl_Medium.h"
#include "../icons/IconsRemixIcon.h"
#include "../icons/RemixIcon_Font.h"
#include "../../utils/log.h"

namespace UI {

    bool FontLoader::LoadFonts(ImGuiIO &io, float fontScale) {
        if (fontScale < 0.75f) fontScale = 0.75f;
        if (fontScale > 2.5f)  fontScale = 2.5f;

        const float baseSize = 24.0f * fontScale;

        static const ImWchar glyphRanges[] = {
            0x0020, 0x00FF, 
            0x0100, 0x017F, 
            0x0180, 0x024F, 
            0x0400, 0x04FF, 
            0x0500, 0x052F, 
            0x2010, 0x205E, 
            0x20A0, 0x20BE, 
            0x2100, 0x21FF, 
            0x2200, 0x22FF, 
            0,
        };

        ImFontConfig config;
        config.FontDataOwnedByAtlas = false;
        config.OversampleH = 2;
        config.OversampleV = 1;
        config.PixelSnapH  = false;
        config.RasterizerMultiply = 1.0f;

        s_fontRegular = io.Fonts->AddFontFromMemoryTTF(
            const_cast<unsigned char *>(SuisseIntl_Regular),
            static_cast<int>(SuisseIntl_Regular_len),
            baseSize,
            &config,
            glyphRanges
        );

        ImFontConfig configMedium = config;
        s_fontMedium = io.Fonts->AddFontFromMemoryTTF(
            const_cast<unsigned char *>(SuisseIntl_Medium),
            static_cast<int>(SuisseIntl_Medium_len),
            baseSize * 1.15f,
            &configMedium,
            glyphRanges
        );

        if (!s_fontRegular || !s_fontMedium) {
            LOGW("FontLoader: Failed to build SuisseIntl font, falling back to default font");
            ImFontConfig defConfig;
            defConfig.SizePixels = baseSize;
            s_fontRegular = io.Fonts->AddFontDefault(&defConfig);
            s_fontMedium  = s_fontRegular;
            return false;
        }

        static const ImWchar iconRanges[] = {
            ICON_MIN_RI, ICON_MAX_RI,
            0,
        };

        ImFontConfig iconConfig;
        iconConfig.FontDataOwnedByAtlas = false;
        iconConfig.OversampleH = 2;
        iconConfig.OversampleV = 1;
        iconConfig.PixelSnapH  = true;

        s_fontIcons = io.Fonts->AddFontFromMemoryTTF(
            _home_lonxzsy_code_imgui_assets_fonts_remixicon_ttf,
            static_cast<int>(_home_lonxzsy_code_imgui_assets_fonts_remixicon_ttf_len),
            24.0f * fontScale,
            &iconConfig,
            iconRanges
        );

        if (!s_fontIcons) {
            LOGW("FontLoader: Failed to build RemixIcon font");
        }

        io.FontDefault = s_fontRegular;
        LOGI("FontLoader: SuisseIntl Custom Fonts loaded successfully (Size: %.1f px)", baseSize);
        return true;
    }

}
