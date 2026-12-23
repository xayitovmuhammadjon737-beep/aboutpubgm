#pragma once

#include "../sdk/SDK.hpp"
#include "../../vendor/imgui/imgui.h"

namespace SilentAim {

    void Update();
    void Render(ImDrawList *draw);

    SDK::ASTExtraPlayerCharacter *GetTarget();
    void Reset();

}                       
