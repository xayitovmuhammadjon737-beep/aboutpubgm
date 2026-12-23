#pragma once

#include "../helper/Rect.h"
#include "../../vendor/imgui/imgui.h"
#include "../sdk/SDK.hpp"

#include <vector>
#include <string>
#include <cstdint>

namespace CornerBox {

    struct Matrix {
        float m[4][4];
    };

    struct D3DMatrix {
        float _11, _12, _13, _14;
        float _21, _22, _23, _24;
        float _31, _32, _33, _34;
        float _41, _42, _43, _44;
    };

    D3DMatrix QuatToMatrix(const SDK::FQuat &quat);
    Matrix    GetMatrix();

    bool ProjectWorldToScreen(const SDK::FVector &worldPos, SDK::FVector2D *outScreen, float screenWidth = 0.0f, float screenHeight = 0.0f);
    bool WorldToScreenBone(SDK::FVector position, SDK::FVector2D *screen, float screenWidth = 0.0f, float screenHeight = 0.0f);
    bool WorldToScreenPlayer(SDK::FVector pos, SDK::FVector &screen, int *distance = nullptr, float screenWidth = 0.0f, float screenHeight = 0.0f);
    bool BoneSC(SDK::ASTExtraPlayerCharacter *player, const char *boneName, ImVec2 &out, float screenWidth = 0.0f, float screenHeight = 0.0f);
    bool CalculatePlayerCornerBox(
        SDK::ASTExtraPlayerCharacter *player,
        float screenW, float screenH,
        Rect &outBox,
        ImVec2 &outHeadSC,
        ImVec2 &outRootSC
    );

    bool isObjectInvalid(SDK::UObject *obj);
    SDK::UEngine* GetEngine();
    SDK::UWorld* GetWorld();
    std::vector<SDK::AActor*>& GetActors();
    SDK::ASTExtraPlayerController* GetLocalController();
    SDK::ASTExtraPlayerCharacter*  GetLocalPlayer();
    void SetLocalPlayerAndController(SDK::ASTExtraPlayerCharacter *player, SDK::ASTExtraPlayerController *controller);
    bool SafeLineOfSightTo(SDK::ASTExtraPlayerController *ctrl, SDK::ASTExtraPlayerCharacter *targetPlayer, SDK::FVector pos = SDK::FVector{0.0f, 0.0f, 0.0f});
    bool InitializeSDK();

    void UpdateScreenDimensions(int w, int h);
    int GetScreenWidth();
    int GetScreenHeight();
    float GetScreenScale();
    void ResetMatchState();

    std::string FormatPlayerName(const SDK::FString &fstr);
    int64_t GetCurrentTimeMs();

}                       
