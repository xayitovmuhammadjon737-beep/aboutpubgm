                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                                
                                              
              
                                                                                                                          

void ABP_LobbyWeapon_C::UnEquipWeaponPandent(EWeaponPendantSocketType PendantSocketType)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.UnEquipWeaponPandent");

	ABP_LobbyWeapon_C_UnEquipWeaponPandent_Params params;
	params.PendantSocketType = PendantSocketType;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                                              

void ABP_LobbyWeapon_C::HandleIdleAnim()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.HandleIdleAnim");

	ABP_LobbyWeapon_C_HandleIdleAnim_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                   
                                              

void ABP_LobbyWeapon_C::OnDependentWeaponLoaded()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.OnDependentWeaponLoaded");

	ABP_LobbyWeapon_C_OnDependentWeaponLoaded_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                   
                                              

void ABP_LobbyWeapon_C::SetForceForbideIdleAnim()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.SetForceForbideIdleAnim");

	ABP_LobbyWeapon_C_SetForceForbideIdleAnim_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                
                                              
              
                                                                                        
                                                                                                  
                                                                                             

void ABP_LobbyWeapon_C::RequestWeaponDIYData(const struct FString& PlayerUID, int WeaponAvatarID, int DIYPlanID)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.RequestWeaponDIYData");

	ABP_LobbyWeapon_C_RequestWeaponDIYData_Params params;
	params.PlayerUID = PlayerUID;
	params.WeaponAvatarID = WeaponAvatarID;
	params.DIYPlanID = DIYPlanID;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                          
                                              

void ABP_LobbyWeapon_C::OnAsyncLoadLobbyWeaponAnimDone()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.OnAsyncLoadLobbyWeaponAnimDone");

	ABP_LobbyWeapon_C_OnAsyncLoadLobbyWeaponAnimDone_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                      
                                              

void ABP_LobbyWeapon_C::CheckWeaponAssetsAllLoaded()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.CheckWeaponAssetsAllLoaded");

	ABP_LobbyWeapon_C_CheckWeaponAssetsAllLoaded_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                   
                                              

void ABP_LobbyWeapon_C::ResetWeaponLoadedStatus()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.ResetWeaponLoadedStatus");

	ABP_LobbyWeapon_C_ResetWeaponLoadedStatus_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                          
                                              

void ABP_LobbyWeapon_C::OnAsyncLoadLobbyWeaponMeshDone()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.OnAsyncLoadLobbyWeaponMeshDone");

	ABP_LobbyWeapon_C_OnAsyncLoadLobbyWeaponMeshDone_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                  
                                                                               
              
                                                                                          
                                                                                             
                                                                            

struct FTransform ABP_LobbyWeapon_C::GetWeaponAttachToBackRelativeTransformByBagLevel_Lobby(int* Level, int* SideType)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.GetWeaponAttachToBackRelativeTransformByBagLevel_Lobby");

	ABP_LobbyWeapon_C_GetWeaponAttachToBackRelativeTransformByBagLevel_Lobby_Params params;
	params.Level = Level;
	params.SideType = SideType;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                    
                                              
              
                                                                                                                   

void ABP_LobbyWeapon_C::InitMesh(class UBattleItemHandleBase* Handle)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.InitMesh");

	ABP_LobbyWeapon_C_InitMesh_Params params;
	params.Handle = Handle;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                  
                                                     

void ABP_LobbyWeapon_C::UserConstructionScript()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.UserConstructionScript");

	ABP_LobbyWeapon_C_UserConstructionScript_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                            
                                     

void ABP_LobbyWeapon_C::ReceiveBeginPlay()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.ReceiveBeginPlay");

	ABP_LobbyWeapon_C_ReceiveBeginPlay_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                       
                                      

void ABP_LobbyWeapon_C::BPBeginPlay()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.BPBeginPlay");

	ABP_LobbyWeapon_C_BPBeginPlay_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                        
                                                     

void ABP_LobbyWeapon_C::AsyncLoadLobbyWeaponMeshDone()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.AsyncLoadLobbyWeaponMeshDone");

	ABP_LobbyWeapon_C_AsyncLoadLobbyWeaponMeshDone_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                        
                                                     

void ABP_LobbyWeapon_C::AsyncLoadLobbyWeaponAnimDone()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.AsyncLoadLobbyWeaponAnimDone");

	ABP_LobbyWeapon_C_AsyncLoadLobbyWeaponAnimDone_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                           
     
              
                                                                                              

void ABP_LobbyWeapon_C::ExecuteUbergraph_BP_LobbyWeapon(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_LobbyWeapon.BP_LobbyWeapon_C.ExecuteUbergraph_BP_LobbyWeapon");

	ABP_LobbyWeapon_C_ExecuteUbergraph_BP_LobbyWeapon_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

