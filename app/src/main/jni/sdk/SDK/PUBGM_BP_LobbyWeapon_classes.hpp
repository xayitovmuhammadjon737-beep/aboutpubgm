#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                          
                           
class ABP_LobbyWeapon_C : public ASTExtraLobbyWeapon
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  
	class UWeaponAvatarComp_BP_C* WeaponAvatarComp_BP;                                                                      
	bool bHoldBack;                                                                                                   
	unsigned char UnknownData00[0x7];                                
	TMap<struct FString, struct FTransform> WeaponAttachRelativeTransformMap;                                                                                   
	bool WeaponMeshAndMatLoaded;                                                                                                   
	bool WeaponAnimLoaded;                                                                                                   
	bool ForbiddenWeaponIdleAnim;                                                                                                   
	unsigned char UnknownData01[0x1];                                
	int ShowType;                                                                            

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BP_LobbyWeapon.BP_LobbyWeapon_C");
		return pStaticClass;
	}


	void UnEquipWeaponPandent(EWeaponPendantSocketType PendantSocketType);
	void HandleIdleAnim();
	void OnDependentWeaponLoaded();
	void SetForceForbideIdleAnim();
	void RequestWeaponDIYData(const struct FString& PlayerUID, int WeaponAvatarID, int DIYPlanID);
	void OnAsyncLoadLobbyWeaponAnimDone();
	void CheckWeaponAssetsAllLoaded();
	void ResetWeaponLoadedStatus();
	void OnAsyncLoadLobbyWeaponMeshDone();
	struct FTransform GetWeaponAttachToBackRelativeTransformByBagLevel_Lobby(int* Level, int* SideType);
	void InitMesh(class UBattleItemHandleBase* Handle);
	void UserConstructionScript();
	void ReceiveBeginPlay();
	void BPBeginPlay();
	void AsyncLoadLobbyWeaponMeshDone();
	void AsyncLoadLobbyWeaponAnimDone();
	void ExecuteUbergraph_BP_LobbyWeapon(int EntryPoint);
};


}

