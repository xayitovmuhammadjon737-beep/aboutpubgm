#pragma once

                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
            
                                                           

                                                                
struct ABP_LobbyWeapon_C_UnEquipWeaponPandent_Params
{
	EWeaponPendantSocketType PendantSocketType;                                                                                
};

                                                          
struct ABP_LobbyWeapon_C_HandleIdleAnim_Params
{
};

                                                                   
struct ABP_LobbyWeapon_C_OnDependentWeaponLoaded_Params
{
};

                                                                   
struct ABP_LobbyWeapon_C_SetForceForbideIdleAnim_Params
{
};

                                                                
struct ABP_LobbyWeapon_C_RequestWeaponDIYData_Params
{
	struct FString PlayerUID;                                                                
	int WeaponAvatarID;                                                                                
	int DIYPlanID;                                                                                
};

                                                                          
struct ABP_LobbyWeapon_C_OnAsyncLoadLobbyWeaponAnimDone_Params
{
};

                                                                      
struct ABP_LobbyWeapon_C_CheckWeaponAssetsAllLoaded_Params
{
};

                                                                   
struct ABP_LobbyWeapon_C_ResetWeaponLoadedStatus_Params
{
};

                                                                          
struct ABP_LobbyWeapon_C_OnAsyncLoadLobbyWeaponMeshDone_Params
{
};

                                                                                                  
struct ABP_LobbyWeapon_C_GetWeaponAttachToBackRelativeTransformByBagLevel_Lobby_Params
{
	int* Level;                                                                                
	int* SideType;                                                                                
	struct FTransform ReturnValue;                                               
};

                                                    
struct ABP_LobbyWeapon_C_InitMesh_Params
{
	class UBattleItemHandleBase* Handle;                                                                                
};

                                                                  
struct ABP_LobbyWeapon_C_UserConstructionScript_Params
{
};

                                                            
struct ABP_LobbyWeapon_C_ReceiveBeginPlay_Params
{
};

                                                       
struct ABP_LobbyWeapon_C_BPBeginPlay_Params
{
};

                                                                        
struct ABP_LobbyWeapon_C_AsyncLoadLobbyWeaponMeshDone_Params
{
};

                                                                        
struct ABP_LobbyWeapon_C_AsyncLoadLobbyWeaponAnimDone_Params
{
};

                                                                           
struct ABP_LobbyWeapon_C_ExecuteUbergraph_BP_LobbyWeapon_Params
{
	int EntryPoint;                                                                                
};

}

