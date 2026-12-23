#pragma once

#include "../../vendor/imgui/imgui.h"

namespace UI {

    class Menu {
    public:
        static void InitShadow();
        static void Shutdown();
        static void Draw();

        static bool IsCornerBoxEnabled();
        static bool Is3DBoxEnabled();
        static bool IsSkeletonEnabled();
        static bool IsPlayerInfoEnabled();
        static bool IsPlayerInfoNameEnabled();
        static bool IsPlayerInfoHealthEnabled();
        static bool IsPlayerInfoDistanceEnabled();
        static bool IsHealthBarEnabled();
        static bool IsWeaponHeldEnabled();
        static bool IsSnaplineEnabled();

        static bool IsVehicleEspEnabled();
        static bool IsLootboxEspEnabled();
        static bool IsAirDropEspEnabled();
        static bool IsItemEspEnabled();
        static bool IsGrenadeEspEnabled();

        static bool IsAimbotEnabled();
        static bool IsAimShowFovEnabled();
        static bool IsAimVisibleOnlyEnabled();
        static int  GetAimTargetBone();
        static float GetAimFov();
        static float GetAimSmooth();

        static bool IsSilentAimEnabled();
        static bool IsBulletTrackEnabled();
        static bool IsBulletTracersEnabled();

        static bool IsMemNoRecoilEnabled();
        static bool IsMemZeroSpreadEnabled();
        static bool IsMemSmallCrosshairEnabled();
        static bool IsMemInstantHitEnabled();
        static bool IsMemFastReloadEnabled();
        static bool IsMemRapidFireEnabled();
        static bool IsMemFastScopeEnabled();
        static bool IsMemHitEffectEnabled();

        static bool IsMemFastSwitchEnabled();
        static bool IsMemWideViewEnabled();
        static float GetMemWideViewFov();
        static bool IsMemSpeedBoostEnabled();
        static bool IsMemHighJumpEnabled();
        static bool IsMemNoFogEnabled();
        static bool IsMemUnlockFpsEnabled();
    };

}
