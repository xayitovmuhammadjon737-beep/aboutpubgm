#pragma once

#include "../sdk/SDK.hpp"
#include "../../vendor/imgui/imgui.h"

namespace BulletTrack {

    void Initialize();
    bool IsHookInstalled();
    void Render(ImDrawList *draw);

}                         
