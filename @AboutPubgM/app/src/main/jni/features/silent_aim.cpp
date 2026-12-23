#include "silent_aim.h"
#include "aim.h"
#include "esp_math.h"
#include "../ui/menu.h"
#include "../utils/memory.h"

#include <algorithm>
#include <cmath>

namespace SilentAim {

    namespace {

        constexpr float kPi = 3.14159265358979323846f;

        struct WeaponStateSnapshot {
            uintptr_t weaponPtr   = 0;
            int       bulletCount = -1;
            int       clientShoot = -1;
            uint32_t  shootID     = 0;
            bool      valid       = false;
        };

        WeaponStateSnapshot s_lastWeaponState{};
        bool                s_isShooting = false;
        SDK::FRotator       s_savedOriginalRotation{};
        int64_t             s_snapTimestampMs = 0;
        SDK::ASTExtraPlayerCharacter *s_currentTarget = nullptr;

        void NormalizeAngles(SDK::FRotator &angles) {
            while (angles.Pitch > 180.0f)  angles.Pitch -= 360.0f;
            while (angles.Pitch < -180.0f) angles.Pitch += 360.0f;
            while (angles.Yaw > 180.0f)    angles.Yaw   -= 360.0f;
            while (angles.Yaw < -180.0f)   angles.Yaw   += 360.0f;
        }

        SDK::FRotator ToRotator(const SDK::FVector &from, const SDK::FVector &to) {
            float dx = to.X - from.X;
            float dy = to.Y - from.Y;
            float dz = to.Z - from.Z;
            float hyp = std::sqrt(dx * dx + dy * dy);

            SDK::FRotator rot{};
            rot.Pitch = std::atan2(dz, hyp) * (180.0f / kPi);
            rot.Yaw   = std::atan2(dy, dx)  * (180.0f / kPi);
            rot.Roll  = 0.0f;
            return rot;
        }

        bool IsValidVector(const SDK::FVector &v) {
            return std::isfinite(v.X) && std::isfinite(v.Y) && std::isfinite(v.Z) &&
                   (v.X != 0.0f || v.Y != 0.0f || v.Z != 0.0f);
        }

        bool DetectWeaponShooting(SDK::ASTExtraPlayerCharacter *localPlayer) {
            if (!localPlayer || !Utils::IsPtrValid(localPlayer) || CornerBox::isObjectInvalid(localPlayer)) {
                s_lastWeaponState = WeaponStateSnapshot{};
                return false;
            }

            auto weaponManager = localPlayer->WeaponManagerComponent;
            if (!weaponManager || !Utils::IsPtrValid(weaponManager) || CornerBox::isObjectInvalid(weaponManager)) {
                s_lastWeaponState = WeaponStateSnapshot{};
                return false;
            }

            auto rawWeapon = weaponManager->CurrentWeaponReplicated;
            if (!rawWeapon || !Utils::IsPtrValid(rawWeapon) ||
                reinterpret_cast<uintptr_t>(rawWeapon) < 0x10000000 ||
                CornerBox::isObjectInvalid(rawWeapon) ||
                !rawWeapon->IsA(SDK::ASTExtraShootWeapon::StaticClass())) {
                s_lastWeaponState = WeaponStateSnapshot{};
                return false;
            }

            auto weapon = reinterpret_cast<SDK::ASTExtraShootWeapon *>(rawWeapon);
            uintptr_t curWeaponPtr = reinterpret_cast<uintptr_t>(weapon);

            int curBullet       = weapon->CurBulletInClip.CurBulletNumInClip;
            int curShootTimes   = weapon->ClientShootTimes;
            uint32_t curShootID = weapon->ShootID;

            if (!s_lastWeaponState.valid || s_lastWeaponState.weaponPtr != curWeaponPtr) {
                s_lastWeaponState.weaponPtr   = curWeaponPtr;
                s_lastWeaponState.bulletCount = curBullet;
                s_lastWeaponState.clientShoot = curShootTimes;
                s_lastWeaponState.shootID     = curShootID;
                s_lastWeaponState.valid       = true;
                return false;
            }

            bool isFiring = localPlayer->bIsWeaponFiring ||
                            weapon->CurShootWeaponState == SDK::EShootWeaponState::SWS_Shooting;

            if (curShootTimes > s_lastWeaponState.clientShoot && s_lastWeaponState.clientShoot >= 0) {
                isFiring = true;
            } else if (curBullet >= 0 && s_lastWeaponState.bulletCount >= 0 &&
                       curBullet < s_lastWeaponState.bulletCount) {
                isFiring = true;
            } else if (curShootID != s_lastWeaponState.shootID && localPlayer->bIsWeaponFiring) {
                isFiring = true;
            }

            s_lastWeaponState.bulletCount = curBullet;
            s_lastWeaponState.clientShoot = curShootTimes;
            s_lastWeaponState.shootID     = curShootID;

            return isFiring;
        }

    }             

    void Reset() {
        auto ctrl = CornerBox::GetLocalController();
        if (s_isShooting && ctrl && !CornerBox::isObjectInvalid(ctrl)) {
            if (!AimBot::IsAiming()) {
                ctrl->ControlRotation = s_savedOriginalRotation;
            }
        }
        s_isShooting      = false;
        s_lastWeaponState = WeaponStateSnapshot{};
        s_currentTarget   = nullptr;
        s_snapTimestampMs = 0;
    }

    SDK::ASTExtraPlayerCharacter *GetTarget() {
        return s_currentTarget;
    }

    void Update() {
        auto localPlayer     = CornerBox::GetLocalPlayer();
        auto localController = CornerBox::GetLocalController();

        if (!localPlayer || CornerBox::isObjectInvalid(localPlayer) ||
            !localController || CornerBox::isObjectInvalid(localController)) {
            Reset();
            return;
        }

        if (!UI::Menu::IsSilentAimEnabled() || !AimBot::HasShootWeapon(localPlayer)) {
            if (s_isShooting) {
                if (!AimBot::IsAiming()) {
                    localController->ControlRotation = s_savedOriginalRotation;
                }
                s_isShooting = false;
            }
            s_currentTarget = nullptr;
            return;
        }

        bool isShootingNow = DetectWeaponShooting(localPlayer);
        if (isShootingNow) {
            s_snapTimestampMs = CornerBox::GetCurrentTimeMs();
        } else {
            constexpr int64_t kFiringHoldTimeoutMs = 100;
            if (s_isShooting && (CornerBox::GetCurrentTimeMs() - s_snapTimestampMs < kFiringHoldTimeoutMs)) {
                isShootingNow = true;
            }
        }

        if (!isShootingNow && s_isShooting) {
            if (!AimBot::IsAiming()) {
                localController->ControlRotation = s_savedOriginalRotation;
            }
            s_isShooting = false;
        }

        SDK::FVector aimPos{};
        SDK::ASTExtraPlayerCharacter *targetPlayer = nullptr;
        bool hasTarget = AimBot::FindBestTarget(aimPos, &targetPlayer);
        s_currentTarget = hasTarget ? targetPlayer : nullptr;

        if (!hasTarget) {
            if (s_isShooting) {
                if (!AimBot::IsAiming()) {
                    localController->ControlRotation = s_savedOriginalRotation;
                }
                s_isShooting = false;
            }
            return;
        }

        if (isShootingNow) {
            auto cam = localController->PlayerCameraManager;
            if (!cam || CornerBox::isObjectInvalid(cam)) return;

            if (!s_isShooting) {
                s_savedOriginalRotation = localController->ControlRotation;
                s_isShooting = true;
            }

            SDK::FVector camLoc = cam->CameraCache.POV.Location;
            if (!IsValidVector(camLoc)) {
                camLoc = cam->GetCameraLocation();
            }

            SDK::FRotator camRot = cam->CameraCache.POV.Rotation;
            if (!std::isfinite(camRot.Pitch) || !std::isfinite(camRot.Yaw)) {
                camRot = cam->GetCameraRotation();
            }

            SDK::FRotator want = ToRotator(camLoc, aimPos);

            SDK::FRotator delta{};
            delta.Pitch = want.Pitch - camRot.Pitch;
            delta.Yaw   = want.Yaw   - camRot.Yaw;
            delta.Roll  = 0.0f;
            NormalizeAngles(delta);

            SDK::FRotator current = localController->ControlRotation;
            current.Pitch += delta.Pitch;
            current.Yaw   += delta.Yaw;
            current.Roll   = 0.0f;
            NormalizeAngles(current);

            current.Pitch = std::clamp(current.Pitch, -89.0f, 89.0f);
            localController->ControlRotation = current;
        }
    }

    void Render(ImDrawList *draw) {
        (void)draw;
        Update();
    }

}                       
