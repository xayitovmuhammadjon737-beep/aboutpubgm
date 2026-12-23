#include "esp_math.h"
#include "../../vendor/imgui/imgui_internal.h"
#include "../core/app_finder.h"
#include "../core/offsets.h"
#include "../utils/memory.h"
#include "../utils/log.h"

#include <cmath>
#include <algorithm>
#include <ctime>

namespace CornerBox {

    namespace {
        int s_screenWidth  = 0;
        int s_screenHeight = 0;
        float s_scale      = 1.0f;

        SDK::UEngine *s_cachedEngine = nullptr;
        SDK::UCanvas *s_cachedCanvas = nullptr;
    }

    int64_t GetCurrentTimeMs() {
        struct timespec ts{};
        clock_gettime(CLOCK_MONOTONIC, &ts);
        return static_cast<int64_t>(ts.tv_sec) * 1000 + ts.tv_nsec / 1000000;
    }

    void UpdateScreenDimensions(int w, int h) {
        s_screenWidth = w;
        s_screenHeight = h;
        float SC = (s_screenHeight > 0) ? (static_cast<float>(s_screenHeight) / 1080.0f) : 1.0f;
        s_scale = ImClamp(SC, 0.75f, 2.5f) * 1.4f;
    }

    int GetScreenWidth() { return s_screenWidth; }
    int GetScreenHeight() { return s_screenHeight; }
    float GetScreenScale() { return s_scale; }

    void ResetMatchState() {
        s_cachedCanvas = nullptr;
    }

    std::string FormatPlayerName(const SDK::FString &fstr) {
        if (!fstr.IsValid()) return "Player";
        const wchar_t *w = fstr.ToWString();
        if (!w) return "Player";
        std::string res;
        for (int i = 0; w[i] != 0; i++) {
            wchar_t c = w[i];
            if (c > 0 && c < 128) res += static_cast<char>(c);
            else res += '?';
        }
        delete[] w;
        return res.empty() ? "Player" : res;
    }

    D3DMatrix QuatToMatrix(const SDK::FQuat &quat) {
        D3DMatrix mat{};
        float magnitude = std::sqrt(quat.X * quat.X + quat.Y * quat.Y + quat.Z * quat.Z + quat.W * quat.W);
        if (magnitude < 0.00001f) return mat;

        float qx = quat.X / magnitude;
        float qy = quat.Y / magnitude;
        float qz = quat.Z / magnitude;
        float qw = quat.W / magnitude;

        float xx = qx * qx, xy = qx * qy, xz = qx * qz, xw = qx * qw;
        float yy = qy * qy, yz = qy * qz, yw = qy * qw;
        float zz = qz * qz, zw = qz * qw;

        mat._11 = 1.0f - 2.0f * (yy + zz);
        mat._12 = 2.0f * (xy - zw);
        mat._13 = 2.0f * (xz + yw);
        mat._14 = 0.0f;

        mat._21 = 2.0f * (xy + zw);
        mat._22 = 1.0f - 2.0f * (xx + zz);
        mat._23 = 2.0f * (yz - xw);
        mat._24 = 0.0f;

        mat._31 = 2.0f * (xz - yw);
        mat._32 = 2.0f * (yz + xw);
        mat._33 = 1.0f - 2.0f * (xx + yy);
        mat._34 = 0.0f;

        mat._41 = 0.0f; mat._42 = 0.0f; mat._43 = 0.0f; mat._44 = 1.0f;
        return mat;
    }

    Matrix GetMatrix() {
        static SDK::UCanvas *Canvas = nullptr;
        if (Canvas == nullptr || isObjectInvalid(Canvas)) {
            Canvas = SDK::UObject::FindObject<SDK::UCanvas>("Canvas Transient.DebugCanvasObject");
        }
        if (!Canvas || !Utils::IsPtrValid(Canvas)) {
            return Matrix{};
        }
        uintptr_t offset = 0x270;                                   
        void *matAddr = (void *)((uintptr_t)Canvas + offset);
        if (!Utils::IsPtrValid(matAddr)) {
            return Matrix{};
        }
        return *(Matrix *)matAddr;
    }

    bool ProjectWorldToScreen(const SDK::FVector &worldPos, SDK::FVector2D *outScreen, float screenWidth, float screenHeight) {
        if (!outScreen) return false;

        float screenW = (screenWidth > 0.0f) ? screenWidth : static_cast<float>(s_screenWidth);
        float screenH = (screenHeight > 0.0f) ? screenHeight : static_cast<float>(s_screenHeight);
        if (screenW <= 0.0f || screenH <= 0.0f) {
            ImGuiIO &io = ImGui::GetIO();
            screenW = io.DisplaySize.x;
            screenH = io.DisplaySize.y;
        }
        if (screenW <= 0.0f || screenH <= 0.0f) return false;

        return WorldToScreenBone(worldPos, outScreen, screenW, screenH);
    }

    bool WorldToScreenBone(SDK::FVector position, SDK::FVector2D *screen, float screenWidth, float screenHeight) {
        if (!screen) return false;
        float screenW = (screenWidth > 0.0f) ? screenWidth : static_cast<float>(s_screenWidth);
        float screenH = (screenHeight > 0.0f) ? screenHeight : static_cast<float>(s_screenHeight);
        if (screenW <= 0.0f || screenH <= 0.0f) return false;

        Matrix ViewMatrix = GetMatrix();
        float ScreenW = (ViewMatrix.m[0][3] * position.X) +
                        (ViewMatrix.m[1][3] * position.Y) +
                        (ViewMatrix.m[2][3] * position.Z + ViewMatrix.m[3][3]);

        if (ScreenW < 0.0001f) return false;

        float invW = 1.0f / ScreenW;
        float SightX = (screenW / 2.0f);
        float SightY = (screenH / 2.0f);

        screen->X = SightX + (ViewMatrix.m[0][0] * position.X +
                              ViewMatrix.m[1][0] * position.Y +
                              ViewMatrix.m[2][0] * position.Z +
                              ViewMatrix.m[3][0]) * invW * SightX;

        screen->Y = SightY - (ViewMatrix.m[0][1] * position.X +
                              ViewMatrix.m[1][1] * position.Y +
                              ViewMatrix.m[2][1] * position.Z +
                              ViewMatrix.m[3][1]) * invW * SightY;

        return true;
    }

    bool WorldToScreenPlayer(SDK::FVector pos, SDK::FVector &screen, int *distance, float screenWidth, float screenHeight) {
        float screenW = (screenWidth > 0.0f) ? screenWidth : static_cast<float>(s_screenWidth);
        float screenH = (screenHeight > 0.0f) ? screenHeight : static_cast<float>(s_screenHeight);
        if (screenW <= 0.0f || screenH <= 0.0f) return false;

        Matrix ViewMatrix = GetMatrix();
        screen = {};
        if (distance) *distance = 0;

        float ScreenW = (ViewMatrix.m[0][3] * pos.X) +
                        (ViewMatrix.m[1][3] * pos.Y) +
                        (ViewMatrix.m[2][3] * pos.Z + ViewMatrix.m[3][3]);
        if (ScreenW < 0.0001f) return false;

        if (distance) *distance = static_cast<int>(ScreenW / 100.0f);

        float screenY = (ViewMatrix.m[0][1] * pos.X) +
                        (ViewMatrix.m[1][1] * pos.Y) +
                        (ViewMatrix.m[2][1] * (pos.Z + 85.0f) + ViewMatrix.m[3][1]);

        float screenX = (ViewMatrix.m[0][0] * pos.X) +
                        (ViewMatrix.m[1][0] * pos.Y) +
                        (ViewMatrix.m[2][0] * pos.Z + ViewMatrix.m[3][0]);

        screen.Y = (screenH * 0.5f) - (screenH * 0.5f) * screenY / ScreenW;
        screen.X = (screenW * 0.5f) + (screenW * 0.5f) * screenX / ScreenW;

        float y1 = (screenH * 0.5f) - (ViewMatrix.m[0][1] * pos.X +
                                 ViewMatrix.m[1][1] * pos.Y +
                                 ViewMatrix.m[2][1] * (pos.Z - 95.0f) +
                                 ViewMatrix.m[3][1]) * (screenH * 0.5f) / ScreenW;
        screen.Z = y1 - screen.Y;

        return !(screen.X == 0.0f && screen.Y == 0.0f && screen.Z == 0.0f);
    }

    bool BoneSC(SDK::ASTExtraPlayerCharacter *player, const char *boneName, ImVec2 &out, float screenWidth, float screenHeight) {
        if (!player || isObjectInvalid(player) || !boneName) return false;

        SDK::FVector p = player->GetBonePos(boneName, {});
        if (!std::isfinite(p.X) || !std::isfinite(p.Y) || !std::isfinite(p.Z)) return false;
        if (p.X == 0.0f && p.Y == 0.0f && p.Z == 0.0f) return false;

        SDK::FVector2D sc{};
        if (WorldToScreenBone(p, &sc, screenWidth, screenHeight)) {
            out = ImVec2(sc.X, sc.Y);
            return true;
        }
        return false;
    }

    bool isObjectInvalid(SDK::UObject *obj) {
        if (!obj || !Utils::IsPtrValid(obj)) return true;
        if ((uintptr_t)obj < 0x10000000) return true;
        if ((uintptr_t)obj % sizeof(uintptr_t) != 0) return true;
        if (!Utils::IsPtrValid(obj->ClassPrivate)) return true;
        if ((uintptr_t)obj->ClassPrivate < 0x10000000) return true;
        if (obj->InternalIndex < 0) return true;
        if (SDK::UObject::GUObjectArray) {
            auto &g = SDK::UObject::GetGlobalObjects();
            if (obj->InternalIndex >= g.Num()) return true;
            if (g.GetByIndex(obj->InternalIndex) != obj) return true;
        }
        if (obj->NamePrivate.ComparisonIndex <= 0) return true;
        return false;
    }

    SDK::UWorld* GetWorld() {
        static SDK::UEngine *s_CachedEngine = nullptr;
        if (s_CachedEngine && !isObjectInvalid(s_CachedEngine)) {
            auto ViewPort = s_CachedEngine->GameViewport;
            if (ViewPort && !isObjectInvalid(ViewPort)) {
                return ViewPort->World;
            }
            s_CachedEngine = nullptr;
        }

        if (!SDK::UObject::GUObjectArray) return nullptr;
        auto &gobjects = SDK::UObject::GUObjectArray->ObjObjects;
        for (int i = 0; i < gobjects.Num(); i++) {
            auto obj = gobjects.GetByIndex(i);
            if (isObjectInvalid(obj)) continue;
            if (obj->IsA(SDK::UEngine::StaticClass())) {
                s_CachedEngine = (SDK::UEngine *)obj;
                auto ViewPort = s_CachedEngine->GameViewport;
                if (ViewPort && !isObjectInvalid(ViewPort)) {
                    return ViewPort->World;
                }
            }
        }
        return nullptr;
    }

    SDK::UEngine* GetEngine() {
        auto world = GetWorld();
        (void)world;
        if (!SDK::UObject::GUObjectArray) return nullptr;
        auto &gobjects = SDK::UObject::GUObjectArray->ObjObjects;
        for (int i = 0; i < gobjects.Num(); i++) {
            auto obj = gobjects.GetByIndex(i);
            if (isObjectInvalid(obj)) continue;
            if (obj->IsA(SDK::UEngine::StaticClass())) {
                return (SDK::UEngine *)obj;
            }
        }
        return nullptr;
    }

    std::vector<SDK::AActor*>& GetActors() {
        static std::vector<SDK::AActor*> s_actorCache;
        s_actorCache.clear();

        auto world = GetWorld();
        if (!world || isObjectInvalid(world)) return s_actorCache;

        auto persistentLevel = world->PersistentLevel;
        if (!persistentLevel || isObjectInvalid(persistentLevel)) return s_actorCache;

        auto *pActors = (SDK::TArray<SDK::AActor*> *)((uintptr_t)persistentLevel + Offsets::ActorsResolve);
        if (!Utils::IsPtrValid(pActors) || !Utils::IsPtrValid(pActors->Data)) return s_actorCache;
        if (pActors->Num() <= 0 || pActors->Num() > 5000) return s_actorCache;

        s_actorCache.reserve(pActors->Num());
        for (int i = 0; i < pActors->Num(); i++) {
            if (auto actor = (*pActors)[i]) {
                if (!isObjectInvalid(actor)) {
                    s_actorCache.push_back(actor);
                }
            }
        }
        return s_actorCache;
    }

    namespace {
        SDK::ASTExtraPlayerController *s_cachedLocalController = nullptr;
        SDK::ASTExtraPlayerCharacter  *s_cachedLocalPlayer     = nullptr;
    }

    void SetLocalPlayerAndController(SDK::ASTExtraPlayerCharacter *player, SDK::ASTExtraPlayerController *controller) {
        s_cachedLocalPlayer = player;
        s_cachedLocalController = controller;
    }

    SDK::ASTExtraPlayerController* GetLocalController() {
        if (s_cachedLocalController && !isObjectInvalid(s_cachedLocalController)) {
            return s_cachedLocalController;
        }
        return nullptr;
    }

    SDK::ASTExtraPlayerCharacter* GetLocalPlayer() {
        if (s_cachedLocalPlayer && !isObjectInvalid(s_cachedLocalPlayer)) {
            return s_cachedLocalPlayer;
        }

        auto &actors = GetActors();
        if (actors.empty()) return nullptr;

        auto ctrlClass = SDK::ASTExtraPlayerController::StaticClass();
        auto charClass = SDK::ASTExtraPlayerCharacter::StaticClass();

        for (auto actor : actors) {
            if (isObjectInvalid(actor)) continue;
            if (!s_cachedLocalController && actor->IsA(ctrlClass)) {
                s_cachedLocalController = reinterpret_cast<SDK::ASTExtraPlayerController*>(actor);
            }
            if (s_cachedLocalController && !s_cachedLocalPlayer && actor->IsA(charClass)) {
                auto character = reinterpret_cast<SDK::ASTExtraPlayerCharacter*>(actor);
                if (character->PlayerKey == s_cachedLocalController->PlayerKey) {
                    s_cachedLocalPlayer = character;
                }
            }
            if (s_cachedLocalController && s_cachedLocalPlayer) break;
        }

        if (s_cachedLocalController && !s_cachedLocalPlayer) {
            if (s_cachedLocalController->AcknowledgedPawn && !isObjectInvalid(s_cachedLocalController->AcknowledgedPawn)) {
                if (s_cachedLocalController->AcknowledgedPawn->IsA(charClass)) {
                    s_cachedLocalPlayer = reinterpret_cast<SDK::ASTExtraPlayerCharacter*>(s_cachedLocalController->AcknowledgedPawn);
                }
            }
        }

        return (s_cachedLocalPlayer && !isObjectInvalid(s_cachedLocalPlayer)) ? s_cachedLocalPlayer : nullptr;
    }

    bool SafeLineOfSightTo(SDK::ASTExtraPlayerController *ctrl, SDK::ASTExtraPlayerCharacter *targetPlayer, SDK::FVector pos) {
        if (!ctrl || !Utils::IsPtrValid(ctrl)) return true;
        if (!targetPlayer || !Utils::IsPtrValid(targetPlayer)) return false;
        if (isObjectInvalid(ctrl) || isObjectInvalid(targetPlayer)) return false;

        auto *cam = ctrl->PlayerCameraManager;
        if (!cam || !Utils::IsPtrValid(cam) || isObjectInvalid(cam)) return true;

        SDK::FVector viewPoint = cam->CameraCache.POV.Location;
        if (viewPoint.X == 0.0f && viewPoint.Y == 0.0f && viewPoint.Z == 0.0f) {
            viewPoint = cam->GetCameraLocation();
        }

        return ctrl->LineOfSightTo(targetPlayer, viewPoint, false);
    }

    bool CalculatePlayerCornerBox(
        SDK::ASTExtraPlayerCharacter *player,
        float screenW, float screenH,
        Rect &outBox,
        ImVec2 &outHeadSC,
        ImVec2 &outRootSC
    ) {
        if (!player || isObjectInvalid(player)) return false;

        if (!BoneSC(player, "Head", outHeadSC, screenW, screenH) ||
            !BoneSC(player, "Root", outRootSC, screenW, screenH)) {
            return false;
        }

        float boxHeight = std::fabs(outHeadSC.y - outRootSC.y);
        if (boxHeight < 1.0f) return false;

        float footY = outRootSC.y;

        ImVec2 fL{}, fR{};
        bool hasFL = BoneSC(player, "foot_l", fL, screenW, screenH);
        bool hasFR = BoneSC(player, "foot_r", fR, screenW, screenH);
        if (hasFL && hasFR) {
            footY = std::fmax(fL.y, fR.y);
        } else if (hasFL) {
            footY = fL.y;
        } else if (hasFR) {
            footY = fR.y;
        }

        float boxTop    = outHeadSC.y - boxHeight * 0.03f;
        float boxBottom = footY + boxHeight * 0.03f;
        float bh        = boxBottom - boxTop;
        float bw        = bh * 0.55f;
        float x0        = outHeadSC.x - bw * 0.5f;
        float y0        = boxTop;

        outBox = Rect(x0, y0, bw, bh);
        return true;
    }

    bool InitializeSDK() {
        if (!Core::g_UE4) {
            Core::g_UE4 = Utils::GetBaseAddress("libUE4.so");
        }
        if (!Core::g_UE4) return false;

        if (!SDK::FName::GNames) {
            uintptr_t gnamesAddr = Core::g_UE4 + Offsets::GNames_Offset;
            auto getGNames = reinterpret_cast<SDK::TNameEntryArray* (*)()>(gnamesAddr);
            SDK::FName::GNames = getGNames();
        }

        if (!SDK::UObject::GUObjectArray) {
            uintptr_t guobjAddr = Core::g_UE4 + Offsets::GUObject_Offset;
            SDK::UObject::GUObjectArray = reinterpret_cast<SDK::FUObjectArray*>(guobjAddr);
        }

        return (SDK::FName::GNames != nullptr && SDK::UObject::GUObjectArray != nullptr);
    }

}                       
