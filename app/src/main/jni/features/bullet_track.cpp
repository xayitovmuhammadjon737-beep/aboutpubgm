#include "bullet_track.h"
#include "aim.h"
#include "esp_math.h"
#include "../core/app_finder.h"
#include "../core/offsets.h"
#include "../hooks/dobby/dobby.h"
#include "../ui/menu.h"
#include "../utils/log.h"
#include "../utils/memory.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <mutex>
#include <vector>

namespace BulletTrack {

    namespace {

        constexpr float kDegToRad = 3.14159265358979323846f / 180.0f;
        constexpr float kRadToDeg = 180.0f / 3.14159265358979323846f;

        bool s_hookInstalled = false;

        std::atomic<uintptr_t> s_cachedLocalPlayerPtr{0};
        std::atomic<uintptr_t> s_cachedLocalWeaponPtr{0};

        struct CachedTarget {
            bool         valid = false;
            SDK::FVector aimPos{};
            int64_t      updatedMs = 0;
        };

        std::mutex   s_targetMutex;
        CachedTarget s_cachedTarget{};

        struct TracerEntry {
            SDK::FVector start{};
            SDK::FVector end{};
            int64_t      createdMs = 0;
        };

        std::mutex               s_tracerMutex;
        std::vector<TracerEntry> s_tracers;

        using LaunchBP_Fn = void (*)(
            SDK::ASTExtraShootWeaponBulletBase *pBullet,
            float Speed,
            SDK::AActor *InOwningWeapon,
            SDK::AActor *InInstigator,
            SDK::FTransform *InTrans,
            SDK::FTransform *OutTrans
        );

        LaunchBP_Fn s_orig_LaunchBP = nullptr;

        inline SDK::FQuat RotatorToQuat(const SDK::FRotator &rotator) {
            float pitch = rotator.Pitch * kDegToRad * 0.5f;
            float yaw   = rotator.Yaw   * kDegToRad * 0.5f;
            float roll  = rotator.Roll  * kDegToRad * 0.5f;

            float sp = std::sin(pitch);
            float cp = std::cos(pitch);
            float sy = std::sin(yaw);
            float cy = std::cos(yaw);
            float sr = std::sin(roll);
            float cr = std::cos(roll);

            SDK::FQuat quat{};
            quat.X =  cr * sp * sy - sr * cp * cy;
            quat.Y = -cr * sp * cy - sr * cp * sy;
            quat.Z =  cr * cp * sy - sr * sp * cy;
            quat.W =  cr * cp * cy + sr * sp * sy;
            return quat;
        }

        inline SDK::FRotator DirectionToRotator(const SDK::FVector &from, const SDK::FVector &to) {
            float dx = to.X - from.X;
            float dy = to.Y - from.Y;
            float dz = to.Z - from.Z;
            float hyp = std::sqrt(dx * dx + dy * dy);

            SDK::FRotator rot{};
            rot.Pitch = std::atan2(dz, hyp) * kRadToDeg;
            rot.Yaw   = std::atan2(dy, dx)  * kRadToDeg;
            rot.Roll  = 0.0f;
            return rot;
        }

                                                                                                             
        void Hooked_LaunchBP(
            SDK::ASTExtraShootWeaponBulletBase *pBullet,
            float Speed,
            SDK::AActor *InOwningWeapon,
            SDK::AActor *InInstigator,
            SDK::FTransform *InTrans,
            SDK::FTransform *OutTrans
        ) {
            const uintptr_t localPtr  = s_cachedLocalPlayerPtr.load(std::memory_order_relaxed);
            const uintptr_t weaponPtr = s_cachedLocalWeaponPtr.load(std::memory_order_relaxed);

            bool isLocalShooter = false;
            if (localPtr != 0) {
                if (reinterpret_cast<uintptr_t>(InInstigator) == localPtr) {
                    isLocalShooter = true;
                } else if (weaponPtr != 0 && reinterpret_cast<uintptr_t>(InOwningWeapon) == weaponPtr) {
                    isLocalShooter = true;
                } else if (pBullet && reinterpret_cast<uintptr_t>(pBullet) >= 0x10000000 && Utils::IsPtrValid(pBullet)) {
                    if (reinterpret_cast<uintptr_t>(pBullet->Instigator) == localPtr ||
                        (weaponPtr != 0 && reinterpret_cast<uintptr_t>(pBullet->OwningShootWeapon) == weaponPtr)) {
                        isLocalShooter = true;
                    }
                }
            }

            bool hasOverride = false;
            SDK::FQuat overrideQuat{};
            SDK::FVector overrideTarget{};
            SDK::FTransform localInTrans{};
            SDK::FTransform *usedInTrans = InTrans;

            if (isLocalShooter && UI::Menu::IsBulletTrackEnabled() &&
                InTrans && reinterpret_cast<uintptr_t>(InTrans) >= 0x10000000 && Utils::IsPtrValid(InTrans)) {
                CachedTarget targetSnap{};
                {
                    std::lock_guard<std::mutex> lock(s_targetMutex);
                    targetSnap = s_cachedTarget;
                }

                SDK::FVector muzzleOrigin = InTrans->Translation;
                if (muzzleOrigin.X == 0.0f && muzzleOrigin.Y == 0.0f && muzzleOrigin.Z == 0.0f &&
                    OutTrans && reinterpret_cast<uintptr_t>(OutTrans) >= 0x10000000 && Utils::IsPtrValid(OutTrans)) {
                    muzzleOrigin = OutTrans->Translation;
                }

                if (targetSnap.valid && (muzzleOrigin.X != 0.0f || muzzleOrigin.Y != 0.0f || muzzleOrigin.Z != 0.0f)) {
                    SDK::FRotator aimRot = DirectionToRotator(muzzleOrigin, targetSnap.aimPos);
                    overrideQuat   = RotatorToQuat(aimRot);
                    overrideTarget = targetSnap.aimPos;
                    hasOverride    = true;

                    localInTrans          = *InTrans;
                    localInTrans.Rotation = overrideQuat;
                    usedInTrans           = &localInTrans;
                }
            }

            if (s_orig_LaunchBP) {
                s_orig_LaunchBP(pBullet, Speed, InOwningWeapon, InInstigator, usedInTrans, OutTrans);
            }

            if (!isLocalShooter || !OutTrans || reinterpret_cast<uintptr_t>(OutTrans) < 0x10000000 || !Utils::IsPtrValid(OutTrans)) {
                return;
            }

            if (hasOverride) {
                OutTrans->Rotation = overrideQuat;
            }

            SDK::FVector muzzlePos = OutTrans->Translation;
            if (muzzlePos.X == 0.0f && muzzlePos.Y == 0.0f && muzzlePos.Z == 0.0f &&
                usedInTrans && reinterpret_cast<uintptr_t>(usedInTrans) >= 0x10000000 && Utils::IsPtrValid(usedInTrans)) {
                muzzlePos = usedInTrans->Translation;
            }

            if (UI::Menu::IsBulletTracersEnabled()) {
                SDK::FVector endPos = overrideTarget;
                if (!hasOverride) {
                    SDK::FQuat q = OutTrans->Rotation;
                    SDK::FVector forward(
                        1.0f - 2.0f * (q.Y * q.Y + q.Z * q.Z),
                        2.0f * (q.X * q.Y + q.W * q.Z),
                        2.0f * (q.X * q.Z - q.W * q.Y)
                    );
                    constexpr float kTracerRange = 25000.0f;
                    endPos = SDK::FVector(
                        muzzlePos.X + forward.X * kTracerRange,
                        muzzlePos.Y + forward.Y * kTracerRange,
                        muzzlePos.Z + forward.Z * kTracerRange
                    );
                }

                std::lock_guard<std::mutex> lock(s_tracerMutex);
                if (s_tracers.size() >= 32) {
                    s_tracers.erase(s_tracers.begin());
                }
                s_tracers.push_back(TracerEntry{ muzzlePos, endPos, CornerBox::GetCurrentTimeMs() });
            }
        }

    }             

    void Initialize() {
        if (s_hookInstalled) return;

        if (!Core::g_UE4) {
            Core::g_UE4 = Utils::GetBaseAddress("libUE4.so");
        }
        if (!Core::g_UE4) return;

        uintptr_t targetAddr = Core::g_UE4 + Offsets::LaunchBP_Offset;
        if (Utils::IsPtrValid(reinterpret_cast<void *>(targetAddr))) {
            int status = DobbyHook(
                reinterpret_cast<void *>(targetAddr),
                reinterpret_cast<void *>(Hooked_LaunchBP),
                reinterpret_cast<void **>(&s_orig_LaunchBP)
            );
            if (status == 0) {
                s_hookInstalled = true;
                LOGI("BulletTrack: hooked LaunchBP at 0x%lx", static_cast<unsigned long>(Offsets::LaunchBP_Offset));
            } else {
                LOGE("BulletTrack: DobbyHook failed (%d)", status);
            }
        }
    }

    bool IsHookInstalled() {
        return s_hookInstalled;
    }

    void Render(ImDrawList *draw) {
        if ((UI::Menu::IsBulletTrackEnabled() || UI::Menu::IsBulletTracersEnabled()) && !s_hookInstalled) {
            Initialize();
        }
        auto localPlayer = CornerBox::GetLocalPlayer();
        uintptr_t weaponPtr = 0;

        if (localPlayer && !CornerBox::isObjectInvalid(localPlayer)) {
            s_cachedLocalPlayerPtr.store(reinterpret_cast<uintptr_t>(localPlayer), std::memory_order_relaxed);
            auto wm = localPlayer->WeaponManagerComponent;
            if (wm && !CornerBox::isObjectInvalid(wm) &&
                wm->CurrentWeaponReplicated && !CornerBox::isObjectInvalid(wm->CurrentWeaponReplicated)) {
                weaponPtr = reinterpret_cast<uintptr_t>(wm->CurrentWeaponReplicated);
            }
        } else {
            s_cachedLocalPlayerPtr.store(0, std::memory_order_relaxed);
        }
        s_cachedLocalWeaponPtr.store(weaponPtr, std::memory_order_relaxed);

        if (UI::Menu::IsBulletTrackEnabled()) {
            SDK::FVector aimPos{};
            bool ok = AimBot::FindBestTarget(aimPos);
            std::lock_guard<std::mutex> lock(s_targetMutex);
            s_cachedTarget.valid     = ok;
            s_cachedTarget.aimPos    = aimPos;
            s_cachedTarget.updatedMs = CornerBox::GetCurrentTimeMs();
        } else {
            std::lock_guard<std::mutex> lock(s_targetMutex);
            s_cachedTarget.valid = false;
        }

        if (!draw) return;

        std::vector<TracerEntry> snapshot;
        const int64_t nowMs = CornerBox::GetCurrentTimeMs();
        constexpr int64_t kTracerLifetimeMs = 650;

        {
            std::lock_guard<std::mutex> lock(s_tracerMutex);
            s_tracers.erase(
                std::remove_if(s_tracers.begin(), s_tracers.end(), [&](const TracerEntry &t) {
                    return (nowMs - t.createdMs) > kTracerLifetimeMs;
                }),
                s_tracers.end()
            );
            snapshot = s_tracers;
        }

        if (snapshot.empty()) return;

        for (const auto &t : snapshot) {
            float lifeFrac = 1.0f - static_cast<float>(nowMs - t.createdMs) / static_cast<float>(kTracerLifetimeMs);
            lifeFrac = std::clamp(lifeFrac, 0.0f, 1.0f);

            SDK::FVector2D s2{}, e2{};
            if (CornerBox::ProjectWorldToScreen(t.start, &s2) &&
                CornerBox::ProjectWorldToScreen(t.end, &e2)) {
                int alpha = static_cast<int>(std::round(220.0f * lifeFrac));
                draw->AddLine(ImVec2(s2.X, s2.Y), ImVec2(e2.X, e2.Y), IM_COL32(212, 212, 255, alpha), 1.6f);
            }
        }
    }

}                         
