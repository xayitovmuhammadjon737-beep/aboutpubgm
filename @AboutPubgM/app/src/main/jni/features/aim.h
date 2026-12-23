#pragma once

#include "../sdk/SDK.hpp"
#include "../../vendor/imgui/imgui.h"

namespace AimBot {

    void Update();
    void Render(ImDrawList *draw);

    bool IsAiming();
    bool HasShootWeapon(SDK::ASTExtraPlayerCharacter *player);
    bool FindBestTarget(SDK::FVector &outAimPos, SDK::ASTExtraPlayerCharacter **outPlayer = nullptr);

    SDK::ASTExtraPlayerCharacter *GetTarget();
    void Reset();

}                    
