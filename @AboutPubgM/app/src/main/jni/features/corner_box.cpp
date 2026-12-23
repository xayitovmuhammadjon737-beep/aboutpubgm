#include "corner_box.h"
#include "../ui/menu.h"
#include "../ui/fonts/font_loader.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <unordered_map>
#include <utility>

namespace CornerBox {

    namespace {
        SDK::ASTExtraPlayerController *s_localController = nullptr;
        SDK::ASTExtraPlayerCharacter  *s_localPlayer     = nullptr;
        int s_enemyPlayerCount = 0;
        int s_enemyBotCount = 0;

        constexpr float kMaxPlayerDistance  = 450.0f;
        constexpr float kMaxVehicleDistance = 450.0f;
        constexpr float kMaxLootboxDistance = 150.0f;
        constexpr float kMaxAirDropDistance = 800.0f;
        constexpr float kMaxItemDistance    = 80.0f;
        constexpr float kMaxGrenadeDistance = 150.0f;

        float s_alphaCornerBox  = 0.0f;
        float s_alpha3DBox      = 0.0f;
        float s_alphaSkeleton   = 0.0f;
        float s_alphaPlayerInfo = 0.0f;
        float s_alphaHealthBar  = 0.0f;
        float s_alphaWeaponHeld = 0.0f;
        float s_alphaSnapline   = 0.0f;

        float s_alphaVehicle    = 0.0f;
        float s_alphaLootbox    = 0.0f;
        float s_alphaAirDrop    = 0.0f;
        float s_alphaItem       = 0.0f;
        float s_alphaGrenade    = 0.0f;

        struct GrenadeTrack {
            double firstSeenTime = 0.0;
            double lastSeenTime  = 0.0;
        };
        std::unordered_map<uintptr_t, GrenadeTrack> s_grenadeTracks;

        ImU32 ScaleAlpha(ImU32 col, float alpha) {
            float a = std::clamp(alpha, 0.0f, 1.0f);
            ImU32 origA = (col >> IM_COL32_A_SHIFT) & 0xFFu;
            ImU32 newA  = static_cast<ImU32>(std::round(static_cast<float>(origA) * a));
            return (col & ~IM_COL32_A_MASK) | (newA << IM_COL32_A_SHIFT);
        }

        std::string CleanWeaponName(const std::string &raw) {
            if (raw.empty() || raw == "Player") return "";
            static const std::pair<const char*, const char*> weaponMap[] = {
                { "M416", "M416" }, { "AKM", "AKM" }, { "M762", "Beryl M762" },
                { "SCAR", "SCAR-L" }, { "M16A4", "M16A4" }, { "Groza", "Groza" },
                { "AUG", "AUG" }, { "QBZ", "QBZ" }, { "G36", "G36C" },
                { "FAMAS", "FAMAS" }, { "ACE32", "ACE32" }, { "HoneyBadger", "Honey Badger" },
                { "AWM", "AWM" }, { "Kar98", "Kar98k" }, { "M24", "M24" },
                { "AMR", "AMR" }, { "Mosin", "Mosin" }, { "Win94", "Win94" },
                { "SKS", "SKS" }, { "Mini14", "Mini-14" }, { "SLR", "SLR" },
                { "VSS", "VSS" }, { "QBU", "QBU" }, { "Mk14", "Mk14" }, { "Mk47", "Mk47 Mutant" },
                { "UZI", "UZI" }, { "UMP", "UMP45" }, { "Vector", "Vector" },
                { "Tommy", "Tommy Gun" }, { "Bizon", "PP-19 Bizon" }, { "P90", "P90" },
                { "S686", "S686" }, { "S1897", "S1897" }, { "S12K", "S12K" },
                { "DBS", "DBS" }, { "M249", "M249" }, { "DP28", "DP-28" },
                { "MG3", "MG3" }, { "Flare", "Flare Gun" }, { "CrossBow", "Crossbow" },
                { "Pan", "Pan" }, { "Crowbar", "Crowbar" }, { "Machete", "Machete" },
                { "Sickle", "Sickle" }, { "Grenade", "Frag Grenade" }, { "Smoke", "Smoke" },
                { "Molotov", "Molotov" }, { "Flash", "Stun Grenade" }
            };
            for (const auto &pair : weaponMap) {
                if (raw.find(pair.first) != std::string::npos) {
                    return pair.second;
                }
            }
            std::string s = raw;
            if (s.rfind("BP_Rifle_", 0) == 0) s = s.substr(9);
            else if (s.rfind("BP_Sniper_", 0) == 0) s = s.substr(10);
            else if (s.rfind("BP_ShootWeapon_", 0) == 0) s = s.substr(15);
            else if (s.rfind("BP_Weapon_", 0) == 0) s = s.substr(10);
            else if (s.rfind("Weap", 0) == 0) s = s.substr(4);
            size_t wrapperPos = s.find("_Wrapper");
            if (wrapperPos != std::string::npos) s = s.substr(0, wrapperPos);
            size_t cPos = s.find("_C");
            if (cPos != std::string::npos) s = s.substr(0, cPos);
            return s;
        }

        const char* GetVehicleDisplayName(SDK::ASTExtraVehicleBase *V) {
            if (!V) return "Vehicle";
            switch (V->VehicleShapeType) {
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_UAZ:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_UAZ01:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_UAZ02:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_UAZ03:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_UAZ_PS:
                    return "UAZ";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Dacia:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_HeavyDacia:
                    return "Dacia";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Buggy:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_HeavyBuggy:
                    return "Buggy";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Motorbike:
                    return "Motorbike";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Motorbike_SideCart:
                    return "Sidecar";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Mirado:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Mirado01:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_GoldMirado:
                    return "Mirado";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_PickUp:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_PickUp01:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_HeavyPickup:
                    return "Pickup";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Rony:
                    return "Rony";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_MiniBus:
                    return "MiniBus";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Scooter:
                    return "Scooter";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_TukTukTuk:
                    return "TukTuk";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_SnowBike:
                    return "SnowBike";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_SnowMobile:
                    return "SnowMobile";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_LadaNiva:
                    return "Lada Niva";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_PG117:
                    return "Boat";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Aquarail:
                    return "JetSki";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Amphibious:
                    return "BRDM";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_UH60:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_HeavyUH60:
                    return "Helicopter";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Motorglider:
                    return "Glider";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_ATV:
                    return "ATV";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_ModelY:
                    return "Coupe RB";
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Lamborghini:
                case SDK::ESTExtraVehicleShapeType::ESTExtraVehicleShapeType__VST_Lamborghini01:
                    return "Supercar";
                default:
                    return "Vehicle";
            }
        }

        struct ItemInfo {
            const char *name;
            ImU32 color;
        };

        ItemInfo GetItemInfoByID(int id) {
            switch (id) {
                case 101001: return { "AKM",        IM_COL32(255, 165, 0, 255) };
                case 101002: return { "M16A4",      IM_COL32(255, 165, 0, 255) };
                case 101003: return { "SCAR-L",     IM_COL32(255, 165, 0, 255) };
                case 101004: return { "M416",       IM_COL32(255, 165, 0, 255) };
                case 101005: return { "Groza",      IM_COL32(255, 65, 65, 255) };
                case 101006: return { "AUG",        IM_COL32(255, 65, 65, 255) };
                case 101007: return { "QBZ",        IM_COL32(255, 165, 0, 255) };
                case 101008: return { "Beryl M762", IM_COL32(255, 165, 0, 255) };
                case 101009: return { "Mk47",       IM_COL32(255, 165, 0, 255) };
                case 101010: return { "G36C",       IM_COL32(255, 165, 0, 255) };
                case 101012: return { "Honey Badger", IM_COL32(255, 165, 0, 255) };
                case 103001: return { "Kar98k",     IM_COL32(255, 165, 0, 255) };
                case 103002: return { "M24",        IM_COL32(255, 165, 0, 255) };
                case 103003: return { "AWM",        IM_COL32(255, 65, 65, 255) };
                case 103004: return { "SKS",        IM_COL32(255, 165, 0, 255) };
                case 103005: return { "VSS",        IM_COL32(255, 165, 0, 255) };
                case 103006: return { "Mini-14",    IM_COL32(255, 165, 0, 255) };
                case 103007: return { "Mk14",       IM_COL32(255, 65, 65, 255) };
                case 103009: return { "SLR",        IM_COL32(255, 165, 0, 255) };
                case 103010: return { "QBU",        IM_COL32(255, 165, 0, 255) };
                case 103011: return { "AMR",        IM_COL32(255, 65, 65, 255) };
                case 103012: return { "Mosin",      IM_COL32(255, 165, 0, 255) };
                case 102001: return { "UZI",        IM_COL32(180, 220, 255, 255) };
                case 102002: return { "UMP45",      IM_COL32(180, 220, 255, 255) };
                case 102003: return { "Vector",     IM_COL32(180, 220, 255, 255) };
                case 102004: return { "Tommy Gun",  IM_COL32(180, 220, 255, 255) };
                case 102005: return { "Bizon",      IM_COL32(180, 220, 255, 255) };
                case 102007: return { "P90",        IM_COL32(255, 65, 65, 255) };
                case 105001: return { "M249",       IM_COL32(255, 165, 0, 255) };
                case 105002: return { "DP-28",      IM_COL32(255, 165, 0, 255) };
                case 105003: return { "MG3",        IM_COL32(255, 65, 65, 255) };
                case 107001: return { "Flare Gun",  IM_COL32(255, 65, 65, 255) };
                case 201004: return { "5.56mm",     IM_COL32(100, 230, 100, 255) };
                case 201005: return { "7.62mm",     IM_COL32(255, 180, 100, 255) };
                case 201006: return { ".300 Mag",   IM_COL32(255, 80, 80, 255) };
                case 501003:
                case 501006: return { "Helmet Lv.3",   IM_COL32(200, 110, 255, 255) };
                case 501002: return { "Helmet Lv.2",   IM_COL32(150, 200, 255, 255) };
                case 502003: return { "Vest Lv.3",     IM_COL32(200, 110, 255, 255) };
                case 502002: return { "Vest Lv.2",     IM_COL32(150, 200, 255, 255) };
                case 503003: return { "Backpack Lv.3", IM_COL32(200, 110, 255, 255) };
                case 503002: return { "Backpack Lv.2", IM_COL32(150, 200, 255, 255) };
                case 503004: return { "Ghillie Suit",  IM_COL32(75, 210, 95, 255) };
                case 601004: return { "First Aid Kit", IM_COL32(255, 130, 185, 255) };
                case 601005: return { "Medkit",        IM_COL32(255, 70, 70, 255) };
                case 601002: return { "Energy Drink",  IM_COL32(100, 200, 255, 255) };
                case 601003: return { "Painkiller",    IM_COL32(255, 200, 100, 255) };
                case 601006: return { "Adrenaline",    IM_COL32(230, 110, 255, 255) };
                case 203003: return { "3x Scope",      IM_COL32(120, 180, 255, 255) };
                case 203004: return { "4x Scope",      IM_COL32(150, 120, 255, 255) };
                case 203014: return { "6x Scope",      IM_COL32(180, 100, 255, 255) };
                case 203015: return { "8x Scope",      IM_COL32(255, 80, 255, 255) };
                case 602001: return { "Frag Grenade",  IM_COL32(255, 110, 80, 255) };
                case 602002: return { "Smoke Grenade", IM_COL32(220, 220, 220, 255) };
                case 602003: return { "Molotov",       IM_COL32(255, 120, 50, 255) };
                default:     return { nullptr,         IM_COL32(255, 255, 255, 200) };
            }
        }

        struct GrenadeSpec {
            const char *label;
            float fuseSeconds;
            float radiusUU;
            ImU32 color;
        };

        GrenadeSpec GetGrenadeSpec(SDK::ASTExtraGrenadeBase *grenade) {
            int id = grenade->ItemDefineID.TypeSpecificID;
            if (id == 602001) return { "Frag",    5.0f, 380.0f, IM_COL32(255, 65, 65, 255) };
            if (id == 602002) return { "Smoke",   3.0f, 450.0f, IM_COL32(180, 220, 240, 255) };
            if (id == 602003) return { "Molotov", 7.0f, 300.0f, IM_COL32(255, 135, 45, 255) };
            if (id == 602004) return { "Stun",    2.5f, 400.0f, IM_COL32(255, 220, 75, 255) };

            std::string name = grenade->GetName();
            if (name.find("Smoke") != std::string::npos)   return { "Smoke",   3.0f, 450.0f, IM_COL32(180, 220, 240, 255) };
            if (name.find("Molotov") != std::string::npos || name.find("Burn") != std::string::npos)
                return { "Molotov", 7.0f, 300.0f, IM_COL32(255, 135, 45, 255) };
            if (name.find("Stun") != std::string::npos || name.find("Flash") != std::string::npos)
                return { "Stun",    2.5f, 400.0f, IM_COL32(255, 220, 75, 255) };

            return { "Frag", 5.0f, 380.0f, IM_COL32(255, 65, 65, 255) };
        }

        void Draw3DWorldCircle(
            ImDrawList *draw,
            const SDK::FVector &center,
            float radiusUU,
            ImU32 color,
            float thickness,
            float screenW,
            float screenH
        ) {
            constexpr int kSegments = 36;
            constexpr float kTwoPi = 6.2831853f;
            ImVec2 pts[kSegments];
            bool valid[kSegments];

            for (int i = 0; i < kSegments; ++i) {
                float a = kTwoPi * (static_cast<float>(i) / static_cast<float>(kSegments));
                SDK::FVector wp(
                    center.X + std::cos(a) * radiusUU,
                    center.Y + std::sin(a) * radiusUU,
                    center.Z
                );
                SDK::FVector2D sc{};
                valid[i] = WorldToScreenBone(wp, &sc, screenW, screenH);
                pts[i] = ImVec2(sc.X, sc.Y);
            }

            for (int i = 0; i < kSegments; ++i) {
                int next = (i + 1) % kSegments;
                if (valid[i] && valid[next]) {
                    draw->AddLine(pts[i], pts[next], color, thickness);
                }
            }
        }

        void Draw3DBoxPlayer(
            ImDrawList *draw,
            SDK::ASTExtraPlayerCharacter *player,
            ImU32 color,
            float alpha,
            float thickness,
            float screenW,
            float screenH
        ) {
            SDK::FVector origin{}, extent{};
            player->GetActorBounds(true, &origin, &extent);
            if (extent.X < 10.0f || extent.Y < 10.0f || extent.Z < 20.0f) {
                origin = player->K2_GetActorLocation();
                extent = SDK::FVector(36.0f, 36.0f, 88.0f);
            } else {
                extent.X = std::clamp(extent.X, 24.0f, 65.0f);
                extent.Y = std::clamp(extent.Y, 24.0f, 65.0f);
                extent.Z = std::clamp(extent.Z, 45.0f, 105.0f);
            }

            SDK::FRotator rot = player->K2_GetActorRotation();
            float yaw = rot.Yaw * (3.14159265f / 180.0f);
            float cosY = std::cos(yaw);
            float sinY = std::sin(yaw);

            auto rotXY = [&](float lx, float ly, float lz) -> SDK::FVector {
                return SDK::FVector(
                    origin.X + lx * cosY - ly * sinY,
                    origin.Y + lx * sinY + ly * cosY,
                    origin.Z + lz
                );
            };

            SDK::FVector corners[8] = {
                rotXY(-extent.X, -extent.Y, -extent.Z),
                rotXY( extent.X, -extent.Y, -extent.Z),
                rotXY( extent.X,  extent.Y, -extent.Z),
                rotXY(-extent.X,  extent.Y, -extent.Z),
                rotXY(-extent.X, -extent.Y,  extent.Z),
                rotXY( extent.X, -extent.Y,  extent.Z),
                rotXY( extent.X,  extent.Y,  extent.Z),
                rotXY(-extent.X,  extent.Y,  extent.Z)
            };

            ImVec2 sc[8];
            for (int i = 0; i < 8; ++i) {
                SDK::FVector2D p{};
                if (!WorldToScreenBone(corners[i], &p, screenW, screenH)) {
                    return;
                }
                sc[i] = ImVec2(p.X, p.Y);
            }

            static constexpr int kEdges[12][2] = {
                {0, 1}, {1, 2}, {2, 3}, {3, 0},
                {4, 5}, {5, 6}, {6, 7}, {7, 4},
                {0, 4}, {1, 5}, {2, 6}, {3, 7}
            };

            ImU32 outlineCol = ScaleAlpha(IM_COL32(0, 0, 0, 175), alpha);
            ImU32 lineCol    = ScaleAlpha(color, alpha);

            for (int i = 0; i < 12; ++i) {
                draw->AddLine(sc[kEdges[i][0]], sc[kEdges[i][1]], outlineCol, thickness + 1.4f);
            }
            for (int i = 0; i < 12; ++i) {
                draw->AddLine(sc[kEdges[i][0]], sc[kEdges[i][1]], lineCol, thickness);
            }
        }
    }

    int GetEnemyPlayerCount() { return s_enemyPlayerCount; }
    int GetEnemyBotCount() { return s_enemyBotCount; }

    void DrawESP(ImDrawList *draw) {
        s_enemyPlayerCount = 0;
        s_enemyBotCount = 0;
        if (!draw) return;

        ImGuiIO &io = ImGui::GetIO();
        const float dt = std::clamp(io.DeltaTime, 0.0f, 0.05f);
        const float speed = 1.0f - std::exp(-12.0f * dt);

        const bool wantBox      = UI::Menu::IsCornerBoxEnabled();
        const bool want3DBox    = UI::Menu::Is3DBoxEnabled();
        const bool wantSkeleton = UI::Menu::IsSkeletonEnabled();
        const bool wantName   = UI::Menu::IsPlayerInfoNameEnabled();
        const bool wantHpText = UI::Menu::IsPlayerInfoHealthEnabled();
        const bool wantDist   = UI::Menu::IsPlayerInfoDistanceEnabled();
        const bool wantInfo   = UI::Menu::IsPlayerInfoEnabled() && (wantName || wantHpText || wantDist);
        const bool wantHpBar  = UI::Menu::IsHealthBarEnabled();
        const bool wantWeapon = UI::Menu::IsWeaponHeldEnabled();
        const bool wantSnap   = UI::Menu::IsSnaplineEnabled();

        const bool wantVeh    = UI::Menu::IsVehicleEspEnabled();
        const bool wantLoot   = UI::Menu::IsLootboxEspEnabled();
        const bool wantDrop   = UI::Menu::IsAirDropEspEnabled();
        const bool wantItem   = UI::Menu::IsItemEspEnabled();
        const bool wantNade   = UI::Menu::IsGrenadeEspEnabled();

        s_alphaCornerBox  += ((wantBox      ? 1.0f : 0.0f) - s_alphaCornerBox)  * speed;
        s_alpha3DBox      += ((want3DBox    ? 1.0f : 0.0f) - s_alpha3DBox)      * speed;
        s_alphaSkeleton   += ((wantSkeleton ? 1.0f : 0.0f) - s_alphaSkeleton)   * speed;
        s_alphaPlayerInfo += ((wantInfo   ? 1.0f : 0.0f) - s_alphaPlayerInfo) * speed;
        s_alphaHealthBar  += ((wantHpBar  ? 1.0f : 0.0f) - s_alphaHealthBar)  * speed;
        s_alphaWeaponHeld += ((wantWeapon ? 1.0f : 0.0f) - s_alphaWeaponHeld) * speed;
        s_alphaSnapline   += ((wantSnap   ? 1.0f : 0.0f) - s_alphaSnapline)   * speed;

        s_alphaVehicle    += ((wantVeh    ? 1.0f : 0.0f) - s_alphaVehicle)    * speed;
        s_alphaLootbox    += ((wantLoot   ? 1.0f : 0.0f) - s_alphaLootbox)    * speed;
        s_alphaAirDrop    += ((wantDrop   ? 1.0f : 0.0f) - s_alphaAirDrop)    * speed;
        s_alphaItem       += ((wantItem   ? 1.0f : 0.0f) - s_alphaItem)       * speed;
        s_alphaGrenade    += ((wantNade   ? 1.0f : 0.0f) - s_alphaGrenade)    * speed;

        const bool anyPlayerEsp = (s_alphaCornerBox >= 0.01f || s_alpha3DBox >= 0.01f ||
                                   s_alphaSkeleton >= 0.01f || s_alphaPlayerInfo >= 0.01f ||
                                   s_alphaHealthBar >= 0.01f || s_alphaWeaponHeld >= 0.01f ||
                                   s_alphaSnapline >= 0.01f);
        const bool anyWorldEsp  = (s_alphaVehicle >= 0.01f || s_alphaLootbox >= 0.01f ||
                                   s_alphaAirDrop >= 0.01f || s_alphaItem >= 0.01f ||
                                   s_alphaGrenade >= 0.01f);

        // Do not traverse game objects when all ESP features are inactive.
        if (!anyPlayerEsp && !anyWorldEsp) return;

        if (!SDK::UObject::GUObjectArray || !SDK::FName::GNames) {
            if (!InitializeSDK()) return;
        }

        int screenW = static_cast<int>(io.DisplaySize.x);
        int screenH = static_cast<int>(io.DisplaySize.y);
        if (screenW <= 0 || screenH <= 0) return;

        UpdateScreenDimensions(screenW, screenH);
        float SC = GetScreenScale();

        ImFont *font = UI::FontLoader::GetRegularFont();
        if (!font) font = ImGui::GetFont();

        auto &actors = GetActors();
        if (actors.empty()) {
            s_localController = nullptr;
            s_localPlayer     = nullptr;
            s_grenadeTracks.clear();
            return;
        }

        SDK::ASTExtraPlayerController *localController =
            (s_localController && !isObjectInvalid(s_localController)) ? s_localController : nullptr;
        SDK::ASTExtraPlayerCharacter *localPlayer =
            (s_localPlayer && !isObjectInvalid(s_localPlayer)) ? s_localPlayer : nullptr;

        if (!localController || !localPlayer) {
            auto ctrlClass = SDK::ASTExtraPlayerController::StaticClass();
            auto charClass = SDK::ASTExtraPlayerCharacter::StaticClass();

            for (auto actor : actors) {
                if (isObjectInvalid(actor)) continue;
                if (!localController && actor->IsA(ctrlClass)) {
                    localController = reinterpret_cast<SDK::ASTExtraPlayerController*>(actor);
                }
                if (localController && !localPlayer && actor->IsA(charClass)) {
                    auto character = reinterpret_cast<SDK::ASTExtraPlayerCharacter*>(actor);
                    if (character->PlayerKey == localController->PlayerKey) {
                        localPlayer = character;
                    }
                }
                if (localController && localPlayer) break;
            }

            if (localController && !localPlayer) {
                if (localController->AcknowledgedPawn && !isObjectInvalid(localController->AcknowledgedPawn)) {
                    if (localController->AcknowledgedPawn->IsA(charClass)) {
                        localPlayer = reinterpret_cast<SDK::ASTExtraPlayerCharacter*>(localController->AcknowledgedPawn);
                    }
                }
            }

            s_localController = localController;
            s_localPlayer     = localPlayer;
            SetLocalPlayerAndController(localPlayer, localController);
        }

        if (!localPlayer || !localController || isObjectInvalid(localPlayer) || isObjectInvalid(localController)) {
            return;
        }

        auto playerCharClass  = SDK::ASTExtraPlayerCharacter::StaticClass();

        auto vehicleClass     = SDK::ASTExtraVehicleBase::StaticClass();
        auto tombBoxClass     = SDK::APlayerTombBox::StaticClass();
        auto airDropBoxClass  = SDK::AAirDropBoxActor::StaticClass();
        auto airDropListClass = SDK::AAirDropListWrapperActor::StaticClass();
        auto pickWrapperClass = SDK::APickUpWrapperActor::StaticClass();
        auto grenadeClass     = SDK::ASTExtraGrenadeBase::StaticClass();

        const double nowTime = ImGui::GetTime();
        const float screenWf = static_cast<float>(screenW);
        const float screenHf = static_cast<float>(screenH);

        for (auto actor : actors) {
            if (isObjectInvalid(actor)) continue;

                                 
            if (actor->IsA(playerCharClass)) {
                auto player = reinterpret_cast<SDK::ASTExtraPlayerCharacter*>(actor);
                if (player->bHidden || player->bDead) continue;
                if (player->PlayerKey == localController->PlayerKey) continue;
                if (player->TeamID == localController->TeamID) continue;

                float distance = localPlayer->GetDistanceTo(player) / 100.0f;
                if (!std::isfinite(distance) || distance > kMaxPlayerDistance) continue;
                if (player->bEnsure) ++s_enemyBotCount;
                else ++s_enemyPlayerCount;
                if (!anyPlayerEsp) continue;

                Rect box{};
                ImVec2 headSC{}, rootSC{};
                if (!CalculatePlayerCornerBox(player, screenWf, screenHf, box, headSC, rootSC)) {
                    continue;
                }

                bool isBot     = player->bEnsure;
                bool isVisible = SafeLineOfSightTo(localController, player);
                float rawHp    = std::fmax(0.0f, player->Health);
                float rawMaxHp = player->HealthMax;
                if (rawMaxHp <= 1.0f) {
                    rawMaxHp = (rawHp > 100.0f) ? 1000.0f : 100.0f;
                }
                float hpPct    = std::clamp(rawHp / rawMaxHp, 0.0f, 1.0f);
                bool isKnocked = (player->bDying != 0) || (rawHp <= 0.0f);

                ImU32 espColor = isKnocked ? IM_COL32(255, 60, 110, 255)
                               : isBot     ? IM_COL32(255, 255, 255, 255)
                               : isVisible ? IM_COL32(255, 45, 45, 255)
                                           : IM_COL32(0, 230, 80, 255);

                if (s_alphaCornerBox > 0.01f) {
                    float cornerSize = box.width / 4.0f;
                    float thickness  = 1.5f * SC;
                    DrawCornerBox(
                        draw,
                        box,
                        ScaleAlpha(espColor, s_alphaCornerBox),
                        thickness,
                        cornerSize,
                        true,
                        ScaleAlpha(IM_COL32(0, 0, 0, 180), s_alphaCornerBox)
                    );
                }

                if (s_alpha3DBox > 0.01f) {
                    Draw3DBoxPlayer(draw, player, espColor, s_alpha3DBox, 1.4f * SC, screenWf, screenHf);
                }

                if (s_alphaSkeleton > 0.01f) {
                    static constexpr const char *kBoneNames[14] = {
                        "neck_01", "pelvis",
                        "upperarm_r", "lowerarm_r", "hand_r",
                        "upperarm_l", "lowerarm_l", "hand_l",
                        "thigh_r", "calf_r", "foot_r",
                        "thigh_l", "calf_l", "foot_l"
                    };
                    ImVec2 bPos[14]{};
                    bool   bOk[14]{};
                    for (int bi = 0; bi < 14; ++bi) {
                        bOk[bi] = BoneSC(player, kBoneNames[bi], bPos[bi], screenWf, screenHf);
                    }

                    float skTh = 1.4f * SC;
                    ImU32 skOut = ScaleAlpha(IM_COL32(0, 0, 0, 160), s_alphaSkeleton);
                    ImU32 skCol = ScaleAlpha(espColor, s_alphaSkeleton);

                    float boxH = std::fabs(headSC.y - rootSC.y);
                    float headR = std::fmin(5.0f * SC, boxH * 0.05f);
                    ImVec2 headCircle(headSC.x, headSC.y - headR * 1.15f);
                    draw->AddCircleFilled(headCircle, headR, skCol, 16);

                    auto drawBone = [&](int i1, int i2) {
                        if (bOk[i1] && bOk[i2]) {
                            draw->AddLine(bPos[i1], bPos[i2], skOut, skTh + 1.2f);
                            draw->AddLine(bPos[i1], bPos[i2], skCol, skTh);
                        }
                    };

                    if (bOk[0]) {
                        ImVec2 neckJoin(headCircle.x, headCircle.y + headR * 0.85f);
                        draw->AddLine(bPos[0], neckJoin, skOut, skTh + 1.2f);
                        draw->AddLine(bPos[0], neckJoin, skCol, skTh);
                    }

                    drawBone(0, 1);                    
                    drawBone(0, 2);                        
                    drawBone(2, 3);                              
                    drawBone(3, 4);                          
                    drawBone(0, 5);                        
                    drawBone(5, 6);                              
                    drawBone(6, 7);                          
                    drawBone(1, 8);                       
                    drawBone(8, 9);                       
                    drawBone(9, 10);                     
                    drawBone(1, 11);                      
                    drawBone(11, 12);                     
                    drawBone(12, 13);                    
                }

                float centerX = box.x + box.width * 0.5f;
                float topY    = box.y - 4.0f * SC;

                if (s_alphaHealthBar > 0.01f) {
                    float barW = std::fmax(box.width, 46.0f * SC);
                    float barH = 4.0f * SC;
                    float barR = barH * 0.5f;

                    ImVec2 hs(centerX - barW * 0.5f, topY - barH);
                    ImVec2 he(hs.x + barW, topY);

                    draw->AddRectFilled(hs, he, ScaleAlpha(IM_COL32(17, 17, 19, 225), s_alphaHealthBar), barR);
                    draw->AddRect(hs, he, ScaleAlpha(IM_COL32(39, 39, 42, 255), s_alphaHealthBar), barR, 0, 0.8f);

                    ImU32 hc = isKnocked        ? IM_COL32(255, 60, 110, 255)
                             : (hpPct > 0.5f)   ? IM_COL32(50, 220, 120, 255)
                             : (hpPct > 0.2f)   ? IM_COL32(255, 195, 45, 255)
                                                : IM_COL32(255, 60, 60, 255);

                    if (hpPct > 0.02f) {
                        draw->AddRectFilled(
                            hs,
                            ImVec2(hs.x + barW * hpPct, he.y),
                            ScaleAlpha(hc, s_alphaHealthBar),
                            barR
                        );
                    }

                    topY = hs.y - 4.0f * SC * s_alphaHealthBar;
                }

                if (s_alphaPlayerInfo > 0.01f) {
                    std::string infoText;

                    auto appendPart = [&](const std::string &part) {
                        if (part.empty()) return;
                        if (!infoText.empty()) infoText += "  |  ";
                        infoText += part;
                    };

                    if (wantName) {
                        if (isBot) {
                            appendPart("Bot");
                        } else {
                            std::string pName;
                            if (player->CustomPlayerName.IsValid()) {
                                pName = FormatPlayerName(player->CustomPlayerName);
                            }
                            if (pName.empty() || pName == "Player") {
                                if (player->PlayerName.IsValid()) {
                                    pName = FormatPlayerName(player->PlayerName);
                                }
                            }
                            appendPart((pName.empty() || pName == "Player") ? "Player" : pName);
                        }
                    }

                    if (wantHpText) {
                        int hpInt = static_cast<int>(std::round(hpPct * 100.0f));
                        appendPart(std::to_string(hpInt) + " HP");
                    }

                    if (wantDist) {
                        int distInt = static_cast<int>(std::round(distance));
                        appendPart(std::to_string(distInt) + "m");
                    }

                    if (!infoText.empty()) {
                        float fs = 11.5f * SC;
                        ImVec2 tsz = font->CalcTextSizeA(fs, FLT_MAX, 0.0f, infoText.c_str());
                        float padX = 8.0f * SC;
                        float padY = 3.5f * SC;
                        float badgeW = tsz.x + padX * 2.0f;
                        float badgeH = tsz.y + padY * 2.0f;
                        float badgeR = 6.0f * SC;

                        ImVec2 bMin(centerX - badgeW * 0.5f, topY - badgeH);
                        ImVec2 bMax(bMin.x + badgeW, bMin.y + badgeH);

                        draw->AddRectFilled(bMin, bMax, ScaleAlpha(IM_COL32(17, 17, 19, 225), s_alphaPlayerInfo), badgeR);
                        draw->AddRect(bMin, bMax, ScaleAlpha(IM_COL32(39, 39, 42, 255), s_alphaPlayerInfo), badgeR, 0, 1.0f);
                        draw->AddText(
                            font,
                            fs,
                            ImVec2(bMin.x + padX, bMin.y + padY),
                            ScaleAlpha(IM_COL32(228, 228, 231, 255), s_alphaPlayerInfo),
                            infoText.c_str()
                        );
                        topY = bMin.y - 3.0f * SC * s_alphaPlayerInfo;
                    }
                }

                if (s_alphaSnapline > 0.01f) {
                    ImVec2 lineStart(screenWf * 0.5f, 0.0f);
                    ImVec2 lineEnd(centerX, topY);
                    draw->AddLine(lineStart, lineEnd, ScaleAlpha(IM_COL32(0, 0, 0, 140), s_alphaSnapline), 2.2f * SC);
                    draw->AddLine(lineStart, lineEnd, ScaleAlpha(espColor, s_alphaSnapline), 1.2f * SC);
                }

                if (s_alphaWeaponHeld > 0.01f) {
                    auto WM = player->WeaponManagerComponent;
                    if (WM && !isObjectInvalid(WM)) {
                        auto rawW = WM->CurrentWeaponReplicated;
                        if (rawW && !isObjectInvalid(rawW) && rawW->IsA(SDK::ASTExtraShootWeapon::StaticClass())) {
                            auto W = reinterpret_cast<SDK::ASTExtraShootWeapon*>(rawW);
                            std::string wn = CleanWeaponName(W->GetName());
                            if (!wn.empty() && wn != "Player") {
                                int curAmmo = W->CurBulletInClip.CurBulletNumInClip;
                                int maxAmmo = W->CurMaxBulletNumInOneClip;
                                char wbuf[64];
                                if (maxAmmo > 0 && curAmmo >= 0 && curAmmo <= 300) {
                                    std::snprintf(wbuf, sizeof(wbuf), "%s (%d)", wn.c_str(), curAmmo);
                                } else {
                                    std::snprintf(wbuf, sizeof(wbuf), "%s", wn.c_str());
                                }

                                float wfs = 11.0f * SC;
                                ImVec2 wtsz = font->CalcTextSizeA(wfs, FLT_MAX, 0.0f, wbuf);
                                float padX = 8.0f * SC;
                                float padY = 3.0f * SC;
                                float wBoxW = wtsz.x + padX * 2.0f;
                                float wBoxH = wtsz.y + padY * 2.0f;
                                float wBoxR = 6.0f * SC;

                                ImVec2 wbMin(centerX - wBoxW * 0.5f, box.y + box.height + 4.0f * SC);
                                ImVec2 wbMax(wbMin.x + wBoxW, wbMin.y + wBoxH);

                                draw->AddRectFilled(wbMin, wbMax, ScaleAlpha(IM_COL32(17, 17, 19, 225), s_alphaWeaponHeld), wBoxR);
                                draw->AddRect(wbMin, wbMax, ScaleAlpha(IM_COL32(39, 39, 42, 255), s_alphaWeaponHeld), wBoxR, 0, 1.0f);
                                draw->AddText(
                                    font,
                                    wfs,
                                    ImVec2(wbMin.x + padX, wbMin.y + padY),
                                    ScaleAlpha(IM_COL32(212, 212, 216, 245), s_alphaWeaponHeld),
                                    wbuf
                                );
                            }
                        }
                    }
                }
                continue;
            }

                                  
            if (s_alphaVehicle > 0.01f && vehicleClass && actor->IsA(vehicleClass)) {
                auto V = reinterpret_cast<SDK::ASTExtraVehicleBase*>(actor);
                if (!V->Mesh) continue;
                float d = localPlayer->GetDistanceTo(V) / 100.0f;
                if (d > kMaxVehicleDistance) continue;

                SDK::FVector2D vp{};
                if (WorldToScreenBone(V->K2_GetActorLocation(), &vp, screenWf, screenHf)) {
                    const char *vName = GetVehicleDisplayName(V);
                    float curHP = 1000.0f;
                    float maxHP = 1000.0f;
                    bool hasHP = false;
                    if (V->VehicleCommon && !isObjectInvalid(V->VehicleCommon)) {
                        curHP = V->VehicleCommon->HP;
                        maxHP = V->VehicleCommon->HPMax;
                        if (maxHP > 0.0f) hasHP = true;
                    }
                    float hpPct = hasHP ? std::clamp(curHP / maxHP, 0.0f, 1.0f) : 1.0f;

                    char vbuf[64];
                    std::snprintf(vbuf, sizeof(vbuf), "%s  [%dm]", vName, static_cast<int>(std::round(d)));
                    float vfs = 11.5f * SC;
                    ImVec2 vtsz = font->CalcTextSizeA(vfs, FLT_MAX, 0.0f, vbuf);

                    float barW = std::clamp(vtsz.x + 16.0f * SC, 64.0f * SC, 140.0f * SC);
                    float barH = 3.0f * SC;
                    float cardPadH = hasHP ? (barH + 4.0f * SC) : 0.0f;
                    float totalCardH = vtsz.y + 7.0f * SC + cardPadH;
                    float cardR = 6.0f * SC;

                    ImVec2 vcMin(vp.X - barW * 0.5f, vp.Y - totalCardH * 0.5f);
                    ImVec2 vcMax(vcMin.x + barW, vcMin.y + totalCardH);

                    draw->AddRectFilled(vcMin, vcMax, ScaleAlpha(IM_COL32(17, 17, 19, 225), s_alphaVehicle), cardR);
                    draw->AddRect(vcMin, vcMax, ScaleAlpha(IM_COL32(39, 39, 42, 255), s_alphaVehicle), cardR, 0, 1.0f);
                    draw->AddText(
                        font,
                        vfs,
                        ImVec2(vp.X - vtsz.x * 0.5f, vcMin.y + 3.0f * SC),
                        ScaleAlpha(IM_COL32(255, 215, 75, 255), s_alphaVehicle),
                        vbuf
                    );

                    if (hasHP) {
                        float bx = vcMin.x + 8.0f * SC;
                        float bw = barW - 16.0f * SC;
                        float by = vcMin.y + vtsz.y + 5.0f * SC;
                        float br = barH * 0.5f;

                        draw->AddRectFilled(ImVec2(bx, by), ImVec2(bx + bw, by + barH), ScaleAlpha(IM_COL32(30, 32, 38, 255), s_alphaVehicle), br);
                        ImU32 vhc = (hpPct > 0.5f)  ? IM_COL32(50, 220, 120, 255)
                                  : (hpPct > 0.25f) ? IM_COL32(255, 195, 45, 255)
                                                    : IM_COL32(255, 60, 60, 255);
                        if (hpPct > 0.02f) {
                            draw->AddRectFilled(ImVec2(bx, by), ImVec2(bx + bw * hpPct, by + barH), ScaleAlpha(vhc, s_alphaVehicle), br);
                        }
                    }
                }
                continue;
            }

                                  
            if (s_alphaLootbox > 0.01f && tombBoxClass && actor->IsA(tombBoxClass)) {
                float d = localPlayer->GetDistanceTo(actor) / 100.0f;
                if (d <= kMaxLootboxDistance) {
                    SDK::FVector2D sp{};
                    if (WorldToScreenBone(actor->K2_GetActorLocation(), &sp, screenWf, screenHf)) {
                        char lbuf[48];
                        std::snprintf(lbuf, sizeof(lbuf), "Lootbox  [%dm]", static_cast<int>(std::round(d)));
                        float fs = 11.5f * SC;
                        ImVec2 tsz = font->CalcTextSizeA(fs, FLT_MAX, 0.0f, lbuf);
                        float padX = 8.0f * SC;
                        float padY = 3.0f * SC;
                        float cw = tsz.x + padX * 2.0f;
                        float ch = tsz.y + padY * 2.0f;
                        ImVec2 pMin(sp.X - cw * 0.5f, sp.Y - ch * 0.5f);
                        ImVec2 pMax(pMin.x + cw, pMin.y + ch);

                        draw->AddRectFilled(pMin, pMax, ScaleAlpha(IM_COL32(17, 17, 19, 225), s_alphaLootbox), 6.0f * SC);
                        draw->AddRect(pMin, pMax, ScaleAlpha(IM_COL32(139, 92, 246, 180), s_alphaLootbox), 6.0f * SC, 0, 1.0f);
                        draw->AddText(font, fs, ImVec2(pMin.x + padX, pMin.y + padY), ScaleAlpha(IM_COL32(228, 220, 255, 255), s_alphaLootbox), lbuf);
                    }
                }
                continue;
            }

                                  
            if (s_alphaAirDrop > 0.01f && ((airDropBoxClass && actor->IsA(airDropBoxClass)) || (airDropListClass && actor->IsA(airDropListClass)))) {
                float d = localPlayer->GetDistanceTo(actor) / 100.0f;
                if (d <= kMaxAirDropDistance) {
                    SDK::FVector2D sp{};
                    if (WorldToScreenBone(actor->K2_GetActorLocation(), &sp, screenWf, screenHf)) {
                        char abuf[48];
                        std::snprintf(abuf, sizeof(abuf), "AirDrop  [%dm]", static_cast<int>(std::round(d)));
                        float fs = 12.0f * SC;
                        ImVec2 tsz = font->CalcTextSizeA(fs, FLT_MAX, 0.0f, abuf);
                        float padX = 8.0f * SC;
                        float padY = 3.5f * SC;
                        float cw = tsz.x + padX * 2.0f;
                        float ch = tsz.y + padY * 2.0f;
                        ImVec2 pMin(sp.X - cw * 0.5f, sp.Y - ch * 0.5f);
                        ImVec2 pMax(pMin.x + cw, pMin.y + ch);

                        draw->AddRectFilled(pMin, pMax, ScaleAlpha(IM_COL32(200, 38, 60, 230), s_alphaAirDrop), 6.0f * SC);
                        draw->AddRect(pMin, pMax, ScaleAlpha(IM_COL32(255, 255, 255, 110), s_alphaAirDrop), 6.0f * SC, 0, 1.0f);
                        draw->AddText(font, fs, ImVec2(pMin.x + padX, pMin.y + padY), ScaleAlpha(IM_COL32(255, 255, 255, 255), s_alphaAirDrop), abuf);
                    }
                }
                continue;
            }

                               
            if (s_alphaItem > 0.01f && pickWrapperClass && actor->IsA(pickWrapperClass)) {
                auto wrap = reinterpret_cast<SDK::APickUpWrapperActor*>(actor);
                if (!actor->RootComponent || wrap->bIsInBox || wrap->bIsInAirDropBox) continue;

                float d = localPlayer->GetDistanceTo(wrap) / 100.0f;
                if (d > kMaxItemDistance) continue;

                ItemInfo info = GetItemInfoByID(wrap->DefineID.TypeSpecificID);
                if (!info.name) continue;

                SDK::FVector2D sp{};
                if (WorldToScreenBone(wrap->K2_GetActorLocation(), &sp, screenWf, screenHf)) {
                    char ibuf[64];
                    if (wrap->Count > 1) {
                        std::snprintf(ibuf, sizeof(ibuf), "%s x%d [%dm]", info.name, wrap->Count, static_cast<int>(std::round(d)));
                    } else {
                        std::snprintf(ibuf, sizeof(ibuf), "%s [%dm]", info.name, static_cast<int>(std::round(d)));
                    }
                    float fs = 11.0f * SC;
                    ImVec2 tsz = font->CalcTextSizeA(fs, FLT_MAX, 0.0f, ibuf);
                    float padX = 7.0f * SC;
                    float padY = 2.5f * SC;
                    float cw = tsz.x + padX * 2.0f;
                    float ch = tsz.y + padY * 2.0f;
                    ImVec2 pMin(sp.X - cw * 0.5f, sp.Y - ch * 0.5f);
                    ImVec2 pMax(pMin.x + cw, pMin.y + ch);

                    draw->AddRectFilled(pMin, pMax, ScaleAlpha(IM_COL32(17, 17, 19, 215), s_alphaItem), 5.0f * SC);
                    draw->AddRect(pMin, pMax, ScaleAlpha(IM_COL32(39, 39, 42, 235), s_alphaItem), 5.0f * SC, 0, 0.9f);
                    draw->AddText(font, fs, ImVec2(pMin.x + padX, pMin.y + padY), ScaleAlpha(info.color, s_alphaItem), ibuf);
                }
                continue;
            }

                                  
            if (s_alphaGrenade > 0.01f && grenadeClass && actor->IsA(grenadeClass)) {
                auto grenade = reinterpret_cast<SDK::ASTExtraGrenadeBase*>(actor);
                if (grenade->IsServerAlreadyExplodedCpp) continue;

                float d = localPlayer->GetDistanceTo(grenade) / 100.0f;
                if (d > kMaxGrenadeDistance) continue;

                uintptr_t key = reinterpret_cast<uintptr_t>(grenade);
                auto it = s_grenadeTracks.find(key);
                if (it == s_grenadeTracks.end()) {
                    s_grenadeTracks[key] = GrenadeTrack{ nowTime, nowTime };
                    it = s_grenadeTracks.find(key);
                } else {
                    it->second.lastSeenTime = nowTime;
                }

                GrenadeSpec spec = GetGrenadeSpec(grenade);
                double elapsed = nowTime - it->second.firstSeenTime;
                float remaining = std::fmax(0.0f, spec.fuseSeconds - static_cast<float>(elapsed));
                float frac = std::clamp(remaining / spec.fuseSeconds, 0.0f, 1.0f);

                SDK::FVector loc = grenade->K2_GetActorLocation();

                                             
                Draw3DWorldCircle(
                    draw,
                    loc,
                    spec.radiusUU,
                    ScaleAlpha(spec.color, s_alphaGrenade * 0.70f),
                    1.6f * SC,
                    screenWf,
                    screenHf
                );

                                                          
                SDK::FVector2D sp{};
                if (WorldToScreenBone(loc, &sp, screenWf, screenHf)) {
                    float markerR = 9.0f * SC;
                    ImVec2 center(sp.X, sp.Y);

                    draw->AddCircleFilled(center, markerR, ScaleAlpha(IM_COL32(17, 17, 19, 225), s_alphaGrenade), 24);
                    draw->AddCircle(center, markerR, ScaleAlpha(IM_COL32(39, 39, 42, 255), s_alphaGrenade), 24, 1.2f * SC);

                    if (frac > 0.01f) {
                        constexpr float kStartAng = -1.5707963f;
                        float endAng = kStartAng + 6.2831853f * frac;
                        draw->PathArcTo(center, markerR, kStartAng, endAng, 24);
                        draw->PathStroke(ScaleAlpha(spec.color, s_alphaGrenade), 0, 2.2f * SC);
                    }

                    char gbuf[64];
                    std::snprintf(gbuf, sizeof(gbuf), "%s  %.1fs  [%dm]", spec.label, remaining, static_cast<int>(std::round(d)));
                    float fs = 11.5f * SC;
                    ImVec2 tsz = font->CalcTextSizeA(fs, FLT_MAX, 0.0f, gbuf);
                    float padX = 8.0f * SC;
                    float padY = 3.0f * SC;
                    float cw = tsz.x + padX * 2.0f;
                    float ch = tsz.y + padY * 2.0f;

                    ImVec2 pMin(center.x - cw * 0.5f, center.y - markerR - ch - 4.0f * SC);
                    ImVec2 pMax(pMin.x + cw, pMin.y + ch);

                    draw->AddRectFilled(pMin, pMax, ScaleAlpha(IM_COL32(17, 17, 19, 230), s_alphaGrenade), 6.0f * SC);
                    draw->AddRect(pMin, pMax, ScaleAlpha(spec.color, s_alphaGrenade * 0.75f), 6.0f * SC, 0, 1.0f);
                    draw->AddText(font, fs, ImVec2(pMin.x + padX, pMin.y + padY), ScaleAlpha(IM_COL32(255, 255, 255, 255), s_alphaGrenade), gbuf);
                }
            }
        }

                                       
        for (auto it = s_grenadeTracks.begin(); it != s_grenadeTracks.end();) {
            if ((nowTime - it->second.lastSeenTime) > 1.5) {
                it = s_grenadeTracks.erase(it);
            } else {
                ++it;
            }
        }
    }

}                       
