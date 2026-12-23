#include "memory.h"
#include "esp_math.h"
#include "../core/app_finder.h"
#include "../core/offsets.h"
#include "../helper/kittymemory/MemoryPatch.h"
#include "../protection/oxorany/oxorany.h"
#include "../ui/menu.h"
#include "../utils/memory.h"

#include <algorithm>
#include <cstdint>
#include <unordered_map>

namespace Memory {

    namespace {

        struct WeaponBackup {
                     
            float AccessoriesVRecoilFactor   = 1.0f;
            float AccessoriesHRecoilFactor   = 1.0f;
            float AccessoriesRecoveryFactor  = 1.0f;
            float RecoilKickADS              = 0.0f;
            float AnimationKick              = 0.0f;
            float RecoilValueClimb           = 0.0f;
            float VerticalRecoilMin          = 0.0f;
            float VerticalRecoilMax          = 0.0f;
            float LeftMax                    = 0.0f;
            float RightMax                   = 0.0f;
            float RecoilSpeedVertical        = 0.0f;
            float RecoilSpeedHorizontal      = 0.0f;

                     
            float AccessoriesDeviationFactor = 1.0f;
            float GameDeviationFactor        = 1.0f;
            float GameDeviationAccuracy      = 1.0f;
            float ShotGunVerticalSpread      = 1.0f;
            float ShotGunHorizontalSpread    = 1.0f;
            float ShotGunCenterPerc          = 0.5f;
            float DeviationBase              = 0.0f;
            float DeviationRecoilGain        = 0.0f;
            float DeviationMax               = 0.0f;

                        
            float CrossHairInitialSize       = 0.0f;
            float CrossHairBurstIncreaseSpeed = 0.0f;

                                                        
            float BulletFireSpeed            = 70000.0f;
            float ReloadTime                 = 2.0f;
            float ReloadTimeTactical         = 1.8f;
            float ReloadTimeMagOut           = 1.0f;
            float ReloadTimeMagIn            = 1.0f;
            float PostReloadTime             = 0.3f;
            float ShootInterval              = 0.1f;
            float BurstShootInterval         = 0.1f;
            float WeaponAimInTime            = 0.2f;
            float ExtraHitPerformScale       = 1.0f;
        };

        std::unordered_map<uintptr_t, WeaponBackup> s_weaponBackups;

                                  
        uintptr_t s_lastPlayerPtr  = 0;
        float     s_origSwitchScale = 1.0f;
        float     s_origWalkSpeed   = 450.0f;
        float     s_origJumpVel     = 420.0f;

        uintptr_t s_lastCamPtr     = 0;
        float     s_origDefaultFov = 90.0f;

        MemoryPatch s_fpsPatch;
        bool        s_fpsPatched = false;

        WeaponBackup &GetOrSaveBackup(SDK::UShootWeaponEntity *entity) {
            uintptr_t key = reinterpret_cast<uintptr_t>(entity);
            auto it = s_weaponBackups.find(key);
            if (it != s_weaponBackups.end()) {
                return it->second;
            }

            WeaponBackup b{};
            b.AccessoriesVRecoilFactor    = entity->AccessoriesVRecoilFactor;
            b.AccessoriesHRecoilFactor    = entity->AccessoriesHRecoilFactor;
            b.AccessoriesRecoveryFactor   = entity->AccessoriesRecoveryFactor;
            b.RecoilKickADS               = entity->RecoilKickADS;
            b.AnimationKick               = entity->AnimationKick;
            b.RecoilValueClimb            = entity->RecoilInfo.RecoilValueClimb;
            b.VerticalRecoilMin           = entity->RecoilInfo.VerticalRecoilMin;
            b.VerticalRecoilMax           = entity->RecoilInfo.VerticalRecoilMax;
            b.LeftMax                     = entity->RecoilInfo.LeftMax;
            b.RightMax                    = entity->RecoilInfo.RightMax;
            b.RecoilSpeedVertical         = entity->RecoilInfo.RecoilSpeedVertical;
            b.RecoilSpeedHorizontal       = entity->RecoilInfo.RecoilSpeedHorizontal;

            b.AccessoriesDeviationFactor  = entity->AccessoriesDeviationFactor;
            b.GameDeviationFactor         = entity->GameDeviationFactor;
            b.GameDeviationAccuracy       = entity->GameDeviationAccuracy;
            b.ShotGunVerticalSpread       = entity->ShotGunVerticalSpread;
            b.ShotGunHorizontalSpread     = entity->ShotGunHorizontalSpread;
            b.ShotGunCenterPerc           = entity->ShotGunCenterPerc;
            b.DeviationBase               = entity->DeviationInfo.DeviationBase;
            b.DeviationRecoilGain         = entity->DeviationInfo.DeviationRecoilGain;
            b.DeviationMax                = entity->DeviationInfo.DeviationMax;

            b.CrossHairInitialSize        = entity->CrossHairInitialSize;
            b.CrossHairBurstIncreaseSpeed = entity->CrossHairBurstIncreaseSpeed;

            b.BulletFireSpeed             = entity->BulletFireSpeed;
            b.ReloadTime                  = entity->ReloadTime;
            b.ReloadTimeTactical          = entity->ReloadTimeTactical;
            b.ReloadTimeMagOut            = entity->ReloadTimeMagOut;
            b.ReloadTimeMagIn             = entity->ReloadTimeMagIn;
            b.PostReloadTime              = entity->PostReloadTime;
            b.ShootInterval               = entity->ShootInterval;
            b.BurstShootInterval          = entity->BurstShootInterval;
            b.WeaponAimInTime             = entity->WeaponAimInTime;
            b.ExtraHitPerformScale        = entity->ExtraHitPerformScale;

            auto res = s_weaponBackups.emplace(key, b);
            return res.first->second;
        }

        void UpdateWeaponEntity(SDK::ASTExtraPlayerCharacter *localPlayer) {
            if (!localPlayer || CornerBox::isObjectInvalid(localPlayer)) return;
            auto wm = localPlayer->WeaponManagerComponent;
            if (!wm || CornerBox::isObjectInvalid(wm)) return;

            auto rawW = wm->CurrentWeaponReplicated;
            if (!rawW || CornerBox::isObjectInvalid(rawW) || !rawW->IsA(SDK::ASTExtraShootWeapon::StaticClass())) {
                return;
            }

            auto weapon = reinterpret_cast<SDK::ASTExtraShootWeapon *>(rawW);
            SDK::UShootWeaponEntity *entity = nullptr;
            if (weapon->ShootWeaponComponent && !CornerBox::isObjectInvalid(weapon->ShootWeaponComponent)) {
                entity = weapon->ShootWeaponComponent->ShootWeaponEntityComponent;
            }
            if (!entity || CornerBox::isObjectInvalid(entity)) {
                entity = weapon->ShootWeaponEntityComp;
            }
            if (!entity || CornerBox::isObjectInvalid(entity)) return;

            const WeaponBackup &orig = GetOrSaveBackup(entity);

                           
            if (UI::Menu::IsMemNoRecoilEnabled()) {
                entity->AccessoriesVRecoilFactor         = 0.0f;
                entity->AccessoriesHRecoilFactor         = 0.0f;
                entity->AccessoriesRecoveryFactor        = 0.0f;
                entity->RecoilKickADS                    = 0.0f;
                entity->AnimationKick                    = 0.0f;
                entity->RecoilInfo.RecoilValueClimb      = 0.0f;
                entity->RecoilInfo.VerticalRecoilMin     = 0.0f;
                entity->RecoilInfo.VerticalRecoilMax     = 0.0f;
                entity->RecoilInfo.LeftMax               = 0.0f;
                entity->RecoilInfo.RightMax              = 0.0f;
                entity->RecoilInfo.RecoilSpeedVertical   = 0.0f;
                entity->RecoilInfo.RecoilSpeedHorizontal = 0.0f;
            } else {
                entity->AccessoriesVRecoilFactor         = orig.AccessoriesVRecoilFactor;
                entity->AccessoriesHRecoilFactor         = orig.AccessoriesHRecoilFactor;
                entity->AccessoriesRecoveryFactor        = orig.AccessoriesRecoveryFactor;
                entity->RecoilKickADS                    = orig.RecoilKickADS;
                entity->AnimationKick                    = orig.AnimationKick;
                entity->RecoilInfo.RecoilValueClimb      = orig.RecoilValueClimb;
                entity->RecoilInfo.VerticalRecoilMin     = orig.VerticalRecoilMin;
                entity->RecoilInfo.VerticalRecoilMax     = orig.VerticalRecoilMax;
                entity->RecoilInfo.LeftMax               = orig.LeftMax;
                entity->RecoilInfo.RightMax              = orig.RightMax;
                entity->RecoilInfo.RecoilSpeedVertical   = orig.RecoilSpeedVertical;
                entity->RecoilInfo.RecoilSpeedHorizontal = orig.RecoilSpeedHorizontal;
            }

                             
            if (UI::Menu::IsMemZeroSpreadEnabled()) {
                entity->AccessoriesDeviationFactor     = 0.0f;
                entity->GameDeviationFactor            = 0.0f;
                entity->GameDeviationAccuracy          = 0.0f;
                entity->ShotGunVerticalSpread          = 0.0f;
                entity->ShotGunHorizontalSpread        = 0.0f;
                entity->ShotGunCenterPerc              = 1.0f;
                entity->DeviationInfo.DeviationBase    = 0.0f;
                entity->DeviationInfo.DeviationRecoilGain = 0.0f;
                entity->DeviationInfo.DeviationMax     = 0.0f;
            } else {
                entity->AccessoriesDeviationFactor     = orig.AccessoriesDeviationFactor;
                entity->GameDeviationFactor            = orig.GameDeviationFactor;
                entity->GameDeviationAccuracy          = orig.GameDeviationAccuracy;
                entity->ShotGunVerticalSpread          = orig.ShotGunVerticalSpread;
                entity->ShotGunHorizontalSpread        = orig.ShotGunHorizontalSpread;
                entity->ShotGunCenterPerc              = orig.ShotGunCenterPerc;
                entity->DeviationInfo.DeviationBase    = orig.DeviationBase;
                entity->DeviationInfo.DeviationRecoilGain = orig.DeviationRecoilGain;
                entity->DeviationInfo.DeviationMax     = orig.DeviationMax;
            }

                                 
            if (UI::Menu::IsMemSmallCrosshairEnabled()) {
                entity->CrossHairInitialSize        = 0.0f;
                entity->CrossHairBurstIncreaseSpeed = 0.0f;
            } else {
                entity->CrossHairInitialSize        = orig.CrossHairInitialSize;
                entity->CrossHairBurstIncreaseSpeed = orig.CrossHairBurstIncreaseSpeed;
            }

                             
            entity->BulletFireSpeed = UI::Menu::IsMemInstantHitEnabled() ? 900000.0f : orig.BulletFireSpeed;

                             
            if (UI::Menu::IsMemFastReloadEnabled()) {
                entity->ReloadTime         = orig.ReloadTime * 0.35f;
                entity->ReloadTimeTactical = orig.ReloadTimeTactical * 0.35f;
                entity->ReloadTimeMagOut   = orig.ReloadTimeMagOut * 0.35f;
                entity->ReloadTimeMagIn    = orig.ReloadTimeMagIn * 0.35f;
                entity->PostReloadTime     = orig.PostReloadTime * 0.35f;
            } else {
                entity->ReloadTime         = orig.ReloadTime;
                entity->ReloadTimeTactical = orig.ReloadTimeTactical;
                entity->ReloadTimeMagOut   = orig.ReloadTimeMagOut;
                entity->ReloadTimeMagIn    = orig.ReloadTimeMagIn;
                entity->PostReloadTime     = orig.PostReloadTime;
            }

                            
            if (UI::Menu::IsMemRapidFireEnabled()) {
                entity->ShootInterval      = 0.025f;
                entity->BurstShootInterval = 0.025f;
            } else {
                entity->ShootInterval      = orig.ShootInterval;
                entity->BurstShootInterval = orig.BurstShootInterval;
            }

                                  
            entity->WeaponAimInTime = UI::Menu::IsMemFastScopeEnabled() ? 0.01f : orig.WeaponAimInTime;

                            
            entity->ExtraHitPerformScale = UI::Menu::IsMemHitEffectEnabled() ? 3.0f : orig.ExtraHitPerformScale;
        }

        void UpdatePlayerAndCamera(
            SDK::ASTExtraPlayerCharacter *localPlayer,
            SDK::ASTExtraPlayerController *localController
        ) {
            if (localPlayer && !CornerBox::isObjectInvalid(localPlayer)) {
                uintptr_t pPtr = reinterpret_cast<uintptr_t>(localPlayer);
                if (pPtr != s_lastPlayerPtr) {
                    s_lastPlayerPtr   = pPtr;
                    s_origSwitchScale = localPlayer->SwitchWeaponSpeedScale;
                    if (localPlayer->CharacterMovement && !CornerBox::isObjectInvalid(localPlayer->CharacterMovement)) {
                        s_origWalkSpeed = localPlayer->CharacterMovement->MaxWalkSpeed;
                        s_origJumpVel   = localPlayer->CharacterMovement->JumpZVelocity;
                    }
                }

                localPlayer->SwitchWeaponSpeedScale = UI::Menu::IsMemFastSwitchEnabled() ? 5.0f : s_origSwitchScale;

                if (localPlayer->CharacterMovement && !CornerBox::isObjectInvalid(localPlayer->CharacterMovement)) {
                    localPlayer->CharacterMovement->MaxWalkSpeed =
                        UI::Menu::IsMemSpeedBoostEnabled() ? 750.0f : s_origWalkSpeed;
                    localPlayer->CharacterMovement->JumpZVelocity =
                        UI::Menu::IsMemHighJumpEnabled() ? 650.0f : s_origJumpVel;
                }
            }

            if (localController && !CornerBox::isObjectInvalid(localController)) {
                auto cam = localController->PlayerCameraManager;
                if (cam && !CornerBox::isObjectInvalid(cam)) {
                    uintptr_t cPtr = reinterpret_cast<uintptr_t>(cam);
                    if (cPtr != s_lastCamPtr) {
                        s_lastCamPtr     = cPtr;
                        s_origDefaultFov = cam->DefaultFOV;
                    }
                    cam->DefaultFOV = UI::Menu::IsMemWideViewEnabled() ? UI::Menu::GetMemWideViewFov() : s_origDefaultFov;
                }
            }
        }

        void UpdateSystemAndWorld() {
            const bool wantFps = UI::Menu::IsMemUnlockFpsEnabled();
            if (wantFps) {
                if (!s_fpsPatched) {
                    if (!Core::g_UE4) Core::g_UE4 = Utils::GetBaseAddress("libUE4.so");
                    if (Core::g_UE4 && Offsets::OnlockFps_Offset) {
                        s_fpsPatch = MemoryPatch::createWithHex(
                            oxorany("libUE4.so"),
                            Offsets::OnlockFps_Offset,
                            oxorany("1F 20 03 D5")
                        );
                        s_fpsPatch.Modify();
                        s_fpsPatched = true;
                    }
                }

                auto engine = CornerBox::GetEngine();
                if (engine && !CornerBox::isObjectInvalid(engine)) {
                    uintptr_t enginePtr = reinterpret_cast<uintptr_t>(engine);
                    if (enginePtr >= 0x10000000) {
                        engine->SmoothedFrameRateRange.UpperBound.Value = 120.0f;
                        engine->SmoothedFrameRateRange.LowerBound.Value = 30.0f;
                        engine->FixedFrameRate = 120.0f;
                        *(reinterpret_cast<uint8_t *>(enginePtr + 0x0840)) |= 0x20;
                    }
                }

                auto userSettings = SDK::UGameUserSettings::GetGameUserSettings();
                if (userSettings && !CornerBox::isObjectInvalid(userSettings)) {
                    userSettings->FrameRateLimit = 120.0f;
                }
            } else if (s_fpsPatched) {
                s_fpsPatch.Restore();
                s_fpsPatched = false;
            }

            if (UI::Menu::IsMemNoFogEnabled()) {
                for (auto actor : CornerBox::GetActors()) {
                    if (!actor || CornerBox::isObjectInvalid(actor)) continue;
                    if (actor->IsA(SDK::AExponentialHeightFog::StaticClass())) {
                        auto fogActor = reinterpret_cast<SDK::AExponentialHeightFog *>(actor);
                        auto comp = fogActor->Component;
                        if (comp && !CornerBox::isObjectInvalid(comp)) {
                            comp->SetFogDensity(0.0f);
                            comp->FogMaxOpacity = 0.0f;
                            comp->StartDistance = 100000.0f;
                            for (int i = 0; i < comp->CustomHightFogDensity.Num(); ++i) {
                                comp->CustomHightFogDensity[i].DensityCoefficient = 0.0f;
                            }
                        }
                    }
                }
            }
        }

    }             

    void Reset() {
        s_weaponBackups.clear();
        s_lastPlayerPtr = 0;
        s_lastCamPtr    = 0;
    }

    void Update() {
        if (!SDK::UObject::GUObjectArray || !SDK::FName::GNames) {
            return;
        }

        auto localPlayer     = CornerBox::GetLocalPlayer();
        auto localController = CornerBox::GetLocalController();

        UpdateWeaponEntity(localPlayer);
        UpdatePlayerAndCamera(localPlayer, localController);
        UpdateSystemAndWorld();
    }

}                    
