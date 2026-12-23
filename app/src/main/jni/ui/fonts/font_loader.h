#pragma once

#include "../../vendor/imgui/imgui.h"

namespace UI {

    class FontLoader {
    public:
        static bool LoadFonts(ImGuiIO &io, float fontScale = 1.0f);

        static ImFont *GetRegularFont() { return s_fontRegular; }
        static ImFont *GetMediumFont()  { return s_fontMedium; }
        static ImFont *GetIconFont()    { return s_fontIcons; }

    private:
        inline static ImFont *s_fontRegular = nullptr;
        inline static ImFont *s_fontMedium  = nullptr;
        inline static ImFont *s_fontIcons   = nullptr;
    };

}
