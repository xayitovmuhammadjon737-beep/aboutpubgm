#include "aim.h"
#include "esp_math.h"
#include "../ui/menu.h"

#include <algorithm>
#include <cfloat>
#include <cmath>

namespace AimBot {

    namespace {

        constexpr float kPi = 3.14159265358979323846f;
        constexpr float kMaxAimDistanceMeters = 500.0f;

        const char *const kClosestBones[] = {
            "Head", "neck_01", "spine_03", "pelvis", "upperarm_r", "upperarm_l"
        };

        SDK::ASTExtraPlayerCharacter  *s_localPlayer     = nullptr;
        SDK::ASTExtraPlayerController *s_localController = nullptr;
        SDK::ASTExtraPlayerCharacter  *s_lockedTarget    = nullptr;
        float                          s_alphaFov        = 0.0f;

        struct TargetInfo {
            SDK::ASTExtraPlayerCharacter *player = nullptr;
            SDK::FVector   bonePos{};
            SDK::FVector2D screen{};
            float          screenDistSq = FLT_MAX;
        };

        inline float Deg2Rad(float deg) { return deg * (kPi / 180.0f); }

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

        void GetScreenSize(float &w, float &h) {
            ImGuiIO &io = ImGui::GetIO();
            w = io.DisplaySize.x;
            h = io.DisplaySize.y;
            if (w <= 0.0f) w = static_cast<float>(CornerBox::GetScreenWidth());
            if (h <= 0.0f) h = static_cast<float>(CornerBox::GetScreenHeight());
        }

        float GetFovRadiusPx(float screenHeight) {
            float aimFov = UI::Menu::GetAimFov();
            if (aimFov <= 0.1f) return 0.0f;

            float radius = std::tan(Deg2Rad(aimFov) * 0.5f) * (screenHeight * 0.5f);

            if (s_localController && !CornerBox::isObjectInvalid(s_localController)) {
                auto cam = s_localController->PlayerCameraManager;
                if (cam && !CornerBox::isObjectInvalid(cam)) {
                    float fov = cam->CameraCache.POV.FOV;
                    if (fov > 1.0f && fov < 170.0f) {
                        radius = std::tan(Deg2Rad(aimFov) * 0.5f) /
                                 std::tan(Deg2Rad(fov) * 0.5f) * (screenHeight * 0.5f);
                    }
                }
            }

            if (radius < 4.0f) radius = 4.0f;
            return radius;
        }

        bool GetBonePosition(
            SDK::ASTExtraPlayerCharacter *player,
            int boneIndex,
            float screenW,
            float screenH,
            const ImVec2 &center,
            SDK::FVector &outPos,
            SDK::FVector2D &outScreen,
            float &outDistSq
        ) {
            if (!player) return false;

            if (boneIndex == 3) {
                bool found = false;
                float best = FLT_MAX;
                for (const char *name : kClosestBones) {
                    SDK::FVector pos = player->GetBonePos(name, SDK::FVector{});
                    if (!IsValidVector(pos)) continue;

                    SDK::FVector2D sc{};
                    if (!CornerBox::WorldToScreenBone(pos, &sc, screenW, screenH)) {
                        if (!CornerBox::ProjectWorldToScreen(pos, &sc, screenW, screenH)) continue;
                    }

                    float dx = sc.X - center.x;
                    float dy = sc.Y - center.y;
                    float d2 = dx * dx + dy * dy;
                    if (!found || d2 < best) {
                        found     = true;
                        best      = d2;
                        outPos    = pos;
                        outScreen = sc;
                    }
                }
                outDistSq = best;
                return found;
            }

            const char *bone = "Head";
            if (boneIndex == 1) bone = "neck_01";
            else if (boneIndex == 2) bone = "spine_03";

            SDK::FVector pos = player->GetBonePos(bone, SDK::FVector{});
            if (!IsValidVector(pos)) {
                pos = player->GetBonePos("Head", SDK::FVector{});
                if (!IsValidVector(pos)) return false;
            }

            SDK::FVector2D sc{};
            if (!CornerBox::WorldToScreenBone(pos, &sc, screenW, screenH)) {
                if (!CornerBox::ProjectWorldToScreen(pos, &sc, screenW, screenH)) return false;
            }

            float dx = sc.X - center.x;
            float dy = sc.Y - center.y;
            outPos    = pos;
            outScreen = sc;
            outDistSq = dx * dx + dy * dy;
            return true;
        }

        SDK::FVector PredictAimPoint(SDK::ASTExtraPlayerCharacter *target, const SDK::FVector &base) {
            SDK::FVector point = base;
            if (!s_localPlayer || !target) return point;
            if (CornerBox::isObjectInvalid(s_localPlayer) || CornerBox::isObjectInvalid(target)) return point;

            auto weaponManager = s_localPlayer->WeaponManagerComponent;
            if (!weaponManager || CornerBox::isObjectInvalid(weaponManager)) return point;

            auto rawWeapon = weaponManager->CurrentWeaponReplicated;
            if (!rawWeapon || CornerBox::isObjectInvalid(rawWeapon)) return point;
            if (!rawWeapon->IsA(SDK::ASTExtraShootWeapon::StaticClass())) return point;

            auto weapon = reinterpret_cast<SDK::ASTExtraShootWeapon *>(rawWeapon);

            SDK::UShootWeaponEntity *entity = nullptr;
            if (weapon->ShootWeaponComponent && !CornerBox::isObjectInvalid(weapon->ShootWeaponComponent)) {
                entity = weapon->ShootWeaponComponent->ShootWeaponEntityComponent;
            }
            if (!entity) entity = weapon->ShootWeaponEntityComp;
            if (!entity || CornerBox::isObjectInvalid(entity) || entity->BulletFireSpeed <= 1.0f) return point;

            SDK::FVector myLoc = s_localPlayer->RootComponent
                               ? s_localPlayer->RootComponent->RelativeLocation
                               : s_localPlayer->GetBonePos("pelvis", {});
            float ddx = myLoc.X - base.X;
            float ddy = myLoc.Y - base.Y;
            float ddz = myLoc.Z - base.Z;
            float distanceCm = std::sqrt(ddx * ddx + ddy * ddy + ddz * ddz);
            float travelTime = distanceCm / entity->BulletFireSpeed;

            SDK::FVector velocity{};
            if (target->CharacterMovement && !CornerBox::isObjectInvalid(target->CharacterMovement)) {
                velocity = target->CharacterMovement->Velocity;
            }
            point.X += velocity.X * travelTime;
            point.Y += velocity.Y * travelTime;
            point.Z += velocity.Z * travelTime;
            return point;
        }

        bool FindTargetInternal(TargetInfo &out, float maxRadiusPx, int boneIndex, bool visibleOnly) {
            out = TargetInfo{};
            if (!s_localPlayer || !s_localController) return false;

            float screenW = 0.0f, screenH = 0.0f;
            GetScreenSize(screenW, screenH);
            if (screenW <= 0.0f || screenH <= 0.0f) return false;

            ImVec2 center(screenW * 0.5f, screenH * 0.5f);
            float maxRadiusSq = maxRadiusPx * maxRadiusPx;

            float best = FLT_MAX;
            for (auto actor : CornerBox::GetActors()) {
                if (CornerBox::isObjectInvalid(actor)) continue;
                if (!actor->IsA(SDK::ASTExtraPlayerCharacter::StaticClass())) continue;

                auto player = reinterpret_cast<SDK::ASTExtraPlayerCharacter *>(actor);
                if (player == s_localPlayer) continue;
                if (player->bHidden || player->bDead) continue;
                if (player->PlayerKey == s_localController->PlayerKey) continue;
                if (player->TeamID == s_localController->TeamID) continue;

                float worldDist = s_localPlayer->GetDistanceTo(player) / 100.0f;
                if (worldDist > kMaxAimDistanceMeters) continue;

                SDK::FVector pos{};
                SDK::FVector2D sc{};
                float d2 = FLT_MAX;
                if (!GetBonePosition(player, boneIndex, screenW, screenH, center, pos, sc, d2)) continue;
                if (d2 > maxRadiusSq) continue;

                if (visibleOnly && !CornerBox::SafeLineOfSightTo(s_localController, player, pos)) continue;

                if (d2 < best) {
                    best             = d2;
                    out.player       = player;
                    out.bonePos      = pos;
                    out.screen       = sc;
                    out.screenDistSq = d2;
                }
            }

            return out.player != nullptr;
        }

        void ApplyAim(const TargetInfo &target) {
            if (!s_localController || !s_localPlayer) return;
            if (CornerBox::isObjectInvalid(s_localController) || CornerBox::isObjectInvalid(s_localPlayer)) return;

            auto cam = s_localController->PlayerCameraManager;
            if (!cam || CornerBox::isObjectInvalid(cam)) return;

            SDK::FVector camLoc = cam->CameraCache.POV.Location;
            if (!IsValidVector(camLoc)) {
                camLoc = cam->GetCameraLocation();
            }

            SDK::FRotator camRot = cam->CameraCache.POV.Rotation;
            if (!std::isfinite(camRot.Pitch) || !std::isfinite(camRot.Yaw)) {
                camRot = cam->GetCameraRotation();
            }

            SDK::FVector aimPos = PredictAimPoint(target.player, target.bonePos);
            SDK::FRotator want = ToRotator(camLoc, aimPos);

            SDK::FRotator delta{};
            delta.Pitch = want.Pitch - camRot.Pitch;
            delta.Yaw   = want.Yaw   - camRot.Yaw;
            delta.Roll  = 0.0f;
            NormalizeAngles(delta);

            float smooth = UI::Menu::GetAimSmooth();
            if (smooth < 1.0f) smooth = 1.0f;
            float alpha = std::clamp(1.0f / smooth, 0.0f, 1.0f);

            SDK::FRotator current = s_localController->ControlRotation;
            current.Pitch += delta.Pitch * alpha;
            current.Yaw   += delta.Yaw   * alpha;
            current.Roll   = 0.0f;
            NormalizeAngles(current);

            current.Pitch = std::clamp(current.Pitch, -89.0f, 89.0f);
            s_localController->ControlRotation = current;
        }

    }             

    void Update() {
        s_localPlayer     = CornerBox::GetLocalPlayer();
        s_localController = CornerBox::GetLocalController();

        if (!s_localPlayer || CornerBox::isObjectInvalid(s_localPlayer)) {
            s_localPlayer = nullptr;
        }
        if (!s_localController || CornerBox::isObjectInvalid(s_localController)) {
            s_localController = nullptr;
        }
    }

    bool HasShootWeapon(SDK::ASTExtraPlayerCharacter *player) {
        if (!player || CornerBox::isObjectInvalid(player)) return false;
        auto wm = player->WeaponManagerComponent;
        if (!wm || CornerBox::isObjectInvalid(wm)) return false;
        auto weapon = wm->CurrentWeaponReplicated;
        if (!weapon || CornerBox::isObjectInvalid(weapon)) return false;
        if (reinterpret_cast<uintptr_t>(weapon) < 0x10000000) return false;
        return weapon->IsA(SDK::ASTExtraShootWeapon::StaticClass());
    }

    bool IsAiming() {
        return (s_lockedTarget != nullptr && !CornerBox::isObjectInvalid(s_lockedTarget));
    }

    bool FindBestTarget(SDK::FVector &outAimPos, SDK::ASTExtraPlayerCharacter **outPlayer) {
        Update();
        if (!s_localPlayer || !s_localController) return false;

        float screenW = 0.0f, screenH = 0.0f;
        GetScreenSize(screenW, screenH);
        if (screenW <= 0.0f || screenH <= 0.0f) return false;

        float radius = GetFovRadiusPx(screenH);
        if (radius <= 1.0f) return false;

        TargetInfo target;
        if (!FindTargetInternal(target, radius, UI::Menu::GetAimTargetBone(), UI::Menu::IsAimVisibleOnlyEnabled())) {
            return false;
        }

        outAimPos = PredictAimPoint(target.player, target.bonePos);
        if (outPlayer) *outPlayer = target.player;
        return true;
    }

    SDK::ASTExtraPlayerCharacter *GetTarget() {
        return (s_lockedTarget && !CornerBox::isObjectInvalid(s_lockedTarget)) ? s_lockedTarget : nullptr;
    }

    void Reset() {
        s_localPlayer     = nullptr;
        s_localController = nullptr;
        s_lockedTarget    = nullptr;
    }

    void Render(ImDrawList *draw) {
        Update();

        const float dt = std::clamp(ImGui::GetIO().DeltaTime, 0.0f, 0.05f);
        const float speed = 1.0f - std::exp(-12.0f * dt);

        const bool anyCombat = UI::Menu::IsAimbotEnabled() ||
                               UI::Menu::IsSilentAimEnabled() ||
                               UI::Menu::IsBulletTrackEnabled();
        const bool wantFov = anyCombat && UI::Menu::IsAimShowFovEnabled();
        s_alphaFov += ((wantFov ? 1.0f : 0.0f) - s_alphaFov) * speed;

        if (draw && s_alphaFov > 0.01f) {
            float screenW = 0.0f, screenH = 0.0f;
            GetScreenSize(screenW, screenH);
            if (screenW > 0.0f && screenH > 0.0f) {
                ImVec2 center(screenW * 0.5f, screenH * 0.5f);
                float radius = GetFovRadiusPx(screenH);
                ImU32 fovCol = IM_COL32(212, 212, 216, static_cast<int>(std::round(95.0f * s_alphaFov)));
                draw->AddCircle(center, radius, fovCol, 64, 1.2f);
            }
        }

        if (!s_localPlayer || !s_localController || !HasShootWeapon(s_localPlayer)) {
            s_lockedTarget = nullptr;
            return;
        }

        if (!UI::Menu::IsAimbotEnabled()) {
            s_lockedTarget = nullptr;
            return;
        }

        float screenW = 0.0f, screenH = 0.0f;
        GetScreenSize(screenW, screenH);
        if (screenW <= 0.0f || screenH <= 0.0f) return;

        float radius = GetFovRadiusPx(screenH);
        TargetInfo target;
        if (FindTargetInternal(target, radius, UI::Menu::GetAimTargetBone(), UI::Menu::IsAimVisibleOnlyEnabled())) {
            s_lockedTarget = target.player;
            ApplyAim(target);
        } else {
            s_lockedTarget = nullptr;
        }
    }

}                    
