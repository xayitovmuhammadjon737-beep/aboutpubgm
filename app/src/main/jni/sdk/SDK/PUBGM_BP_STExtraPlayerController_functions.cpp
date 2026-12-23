                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                                                              
                                                           
              
                                                                                         
                                                              

void ABP_STExtraPlayerController_C::PreShowTouchInterfaceCheck(bool Show, int* Result)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.PreShowTouchInterfaceCheck");

	ABP_STExtraPlayerController_C_PreShowTouchInterfaceCheck_Params params;
	params.Show = Show;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (Result != nullptr)
		*Result = params.Result;
}


                                                                                            
                                              
              
                                                                                          

void ABP_STExtraPlayerController_C::PostOnShowTouchInterface(bool bShow)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.PostOnShowTouchInterface");

	ABP_STExtraPlayerController_C_PostOnShowTouchInterface_Params params;
	params.bShow = bShow;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                  
                                                           
              
                                                                   

void ABP_STExtraPlayerController_C::NotCanShowTouchInterfaceHandle(bool* NotCanShow)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.NotCanShowTouchInterfaceHandle");

	ABP_STExtraPlayerController_C_NotCanShowTouchInterfaceHandle_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (NotCanShow != nullptr)
		*NotCanShow = params.NotCanShow;
}


                                                                                             
                                              
              
                                                                                             

void ABP_STExtraPlayerController_C::ReadAutoEquipMelleeConfig(bool NewParam)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadAutoEquipMelleeConfig");

	ABP_STExtraPlayerController_C_ReadAutoEquipMelleeConfig_Params params;
	params.NewParam = NewParam;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                      
                                              
              
                                                              

void ABP_STExtraPlayerController_C::TriggerInputAction(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.TriggerInputAction");

	ABP_STExtraPlayerController_C_TriggerInputAction_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                      
                                              

void ABP_STExtraPlayerController_C::SwitchFreeViewInOB()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.SwitchFreeViewInOB");

	ABP_STExtraPlayerController_C_SwitchFreeViewInOB_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                    
                                              
              
                                                                                               

void ABP_STExtraPlayerController_C::SwitchToTeammate(int TeammateIdx)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.SwitchToTeammate");

	ABP_STExtraPlayerController_C_SwitchToTeammate_Params params;
	params.TeammateIdx = TeammateIdx;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                               
                                                           
              
                                                                                          
                                                                   

void ABP_STExtraPlayerController_C::LuaShouldShowTouchInterface(bool bShow, bool* ShouldShow)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.LuaShouldShowTouchInterface");

	ABP_STExtraPlayerController_C_LuaShouldShowTouchInterface_Params params;
	params.bShow = bShow;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (ShouldShow != nullptr)
		*ShouldShow = params.ShouldShow;
}


                                                                                   
                                                           

void ABP_STExtraPlayerController_C::CreateTouchComp()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.CreateTouchComp");

	ABP_STExtraPlayerController_C_CreateTouchComp_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                     
                                              
              
                                                                                                  

void ABP_STExtraPlayerController_C::ReadSceenMoveXAdd(bool SceenMoveXAdd)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadSceenMoveXAdd");

	ABP_STExtraPlayerController_C_ReadSceenMoveXAdd_Params params;
	params.SceenMoveXAdd = SceenMoveXAdd;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                          
                                              

void ABP_STExtraPlayerController_C::ReadClientReplayConfig()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadClientReplayConfig");

	ABP_STExtraPlayerController_C_ReadClientReplayConfig_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                   
                                              
              
                                                                                                                     

void ABP_STExtraPlayerController_C::MapFromCBToESBH(class USettingConfig_C* SettingConfig)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.MapFromCBToESBH");

	ABP_STExtraPlayerController_C_MapFromCBToESBH_Params params;
	params.SettingConfig = SettingConfig;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                  
                                              

void ABP_STExtraPlayerController_C::ReceiveLuaTick()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReceiveLuaTick");

	ABP_STExtraPlayerController_C_ReceiveLuaTick_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                       
                                              

void ABP_STExtraPlayerController_C::ReceiveLuaBeginPlay()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReceiveLuaBeginPlay");

	ABP_STExtraPlayerController_C_ReceiveLuaBeginPlay_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                      
                                              

void ABP_STExtraPlayerController_C::StopAvatarDownload()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.StopAvatarDownload");

	ABP_STExtraPlayerController_C_StopAvatarDownload_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                  
                                              

void ABP_STExtraPlayerController_C::SetMultiVersionRedSwitchConfig()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.SetMultiVersionRedSwitchConfig");

	ABP_STExtraPlayerController_C_SetMultiVersionRedSwitchConfig_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                       
                                              
              
                                                                                                                     

void ABP_STExtraPlayerController_C::MapFromCBToESGlobal(class USettingConfig_C* SettingConfig)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.MapFromCBToESGlobal");

	ABP_STExtraPlayerController_C_MapFromCBToESGlobal_Params params;
	params.SettingConfig = SettingConfig;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                   
                                              
              
                                                                                                                     

void ABP_STExtraPlayerController_C::MapFromCBToESVN(class USettingConfig_C* SettingConfig)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.MapFromCBToESVN");

	ABP_STExtraPlayerController_C_MapFromCBToESVN_Params params;
	params.SettingConfig = SettingConfig;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                   
                                              
              
                                                                                                                     

void ABP_STExtraPlayerController_C::MapFromCBToESJK(class USettingConfig_C* SettingConfig)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.MapFromCBToESJK");

	ABP_STExtraPlayerController_C_MapFromCBToESJK_Params params;
	params.SettingConfig = SettingConfig;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                 
                                              

void ABP_STExtraPlayerController_C::MapFromCBToES()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.MapFromCBToES");

	ABP_STExtraPlayerController_C_MapFromCBToES_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                           
                                                            
              
                                                                                            

void ABP_STExtraPlayerController_C::ReadConfigEffectSettingColorSingleLayer(int NewParam)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadConfigEffectSettingColorSingleLayer");

	ABP_STExtraPlayerController_C_ReadConfigEffectSettingColorSingleLayer_Params params;
	params.NewParam = NewParam;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                          
                                                            
              
                                                                                            

void ABP_STExtraPlayerController_C::ReadConfigEffectSettingColorMultiLayer(int NewParam)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadConfigEffectSettingColorMultiLayer");

	ABP_STExtraPlayerController_C_ReadConfigEffectSettingColorMultiLayer_Params params;
	params.NewParam = NewParam;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                    
                                                           

void ABP_STExtraPlayerController_C::InitNewbieCounts()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InitNewbieCounts");

	ABP_STExtraPlayerController_C_InitNewbieCounts_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                            
                                              
              
                                                                                                                    

void ABP_STExtraPlayerController_C::AddIgnoreCameraMoveIndex(TEnumAsByte<enum ETouchIndex> _Index)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.AddIgnoreCameraMoveIndex");

	ABP_STExtraPlayerController_C_AddIgnoreCameraMoveIndex_Params params;
	params._Index = _Index;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                            
                                               
              
                                                                                             

void ABP_STExtraPlayerController_C::ReadConfigColorBlindnessTypeBoolDelegate(bool NewParam)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadConfigColorBlindnessTypeBoolDelegate");

	ABP_STExtraPlayerController_C_ReadConfigColorBlindnessTypeBoolDelegate_Params params;
	params.NewParam = NewParam;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                           
                                               
              
                                                                                            

void ABP_STExtraPlayerController_C::ReadConfigColorBlindnessTypeIntDelegate(int NewParam)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadConfigColorBlindnessTypeIntDelegate");

	ABP_STExtraPlayerController_C_ReadConfigColorBlindnessTypeIntDelegate_Params params;
	params.NewParam = NewParam;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                      
                                                            
              
                                                                                    
                                                               

void ABP_STExtraPlayerController_C::CheckGlobalReadRed(const struct FString& StrID, bool* bIsRed)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.CheckGlobalReadRed");

	ABP_STExtraPlayerController_C_CheckGlobalReadRed_Params params;
	params.StrID = StrID;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (bIsRed != nullptr)
		*bIsRed = params.bIsRed;
}


                                                                               
                                                            
              
                                                                                    
                                                                 

void ABP_STExtraPlayerController_C::CheckIsBood(const struct FString& StrID, bool* bIsBlood)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.CheckIsBood");

	ABP_STExtraPlayerController_C_CheckIsBood_Params params;
	params.StrID = StrID;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (bIsBlood != nullptr)
		*bIsBlood = params.bIsBlood;
}


                                                                                    
                                                            
              
                                                                                    
                                                               

void ABP_STExtraPlayerController_C::CheckJapnReadRed(const struct FString& StrID, bool* bIsRed)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.CheckJapnReadRed");

	ABP_STExtraPlayerController_C_CheckJapnReadRed_Params params;
	params.StrID = StrID;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (bIsRed != nullptr)
		*bIsRed = params.bIsRed;
}


                                                                                
                                                                         
              
                                                                                 
                                                              
                                                            

void ABP_STExtraPlayerController_C::GetJKCBColor(const struct FString& ID, bool* bFind, struct FLinearColor* Color)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.GetJKCBColor");

	ABP_STExtraPlayerController_C_GetJKCBColor_Params params;
	params.ID = ID;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (bFind != nullptr)
		*bFind = params.bFind;
	if (Color != nullptr)
		*Color = params.Color;
}


                                                                                
                                                                         
              
                                                                                 
                                                              
                                                            

void ABP_STExtraPlayerController_C::GetVNCBColor(const struct FString& ID, bool* bFind, struct FLinearColor* Color)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.GetVNCBColor");

	ABP_STExtraPlayerController_C_GetVNCBColor_Params params;
	params.ID = ID;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (bFind != nullptr)
		*bFind = params.bFind;
	if (Color != nullptr)
		*Color = params.Color;
}


                                                                              
                                                                         
              
                                                                                                     
                                                            

void ABP_STExtraPlayerController_C::GetCBColor(const struct FBP_STRUCT_ColorBlindnessConfig_type& tempCBData, struct FLinearColor* Color)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.GetCBColor");

	ABP_STExtraPlayerController_C_GetCBColor_Params params;
	params.tempCBData = tempCBData;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (Color != nullptr)
		*Color = params.Color;
}


                                                                                                
                                                            

void ABP_STExtraPlayerController_C::ReadConfigColorBlindnessType()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadConfigColorBlindnessType");

	ABP_STExtraPlayerController_C_ReadConfigColorBlindnessType_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                               
                                                           
              
                                                                

void ABP_STExtraPlayerController_C::CurGameMode(int* GameMode)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.CurGameMode");

	ABP_STExtraPlayerController_C_CurGameMode_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (GameMode != nullptr)
		*GameMode = params.GameMode;
}


                                                                         
                                                                          
              
                                                              

void ABP_STExtraPlayerController_C::IsFPP(bool* IsFPP)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.IsFPP");

	ABP_STExtraPlayerController_C_IsFPP_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (IsFPP != nullptr)
		*IsFPP = params.IsFPP;
}


                                                                                         
                                      

void ABP_STExtraPlayerController_C::OnRep_InWateringRange()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnRep_InWateringRange");

	ABP_STExtraPlayerController_C_OnRep_InWateringRange_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                      
                                                           

void ABP_STExtraPlayerController_C::LoadAllBattleSound()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.LoadAllBattleSound");

	ABP_STExtraPlayerController_C_LoadAllBattleSound_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                        
                                              
              
                                                                                                     
                                                                                           

void ABP_STExtraPlayerController_C::AsyncLoadBattleSound(class UObject* Object, int SoundID)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.AsyncLoadBattleSound");

	ABP_STExtraPlayerController_C_AsyncLoadBattleSound_Params params;
	params.Object = Object;
	params.SoundID = SoundID;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                   
                                                           
              
                                                                                       
                                                                                        
                                                                                           

void ABP_STExtraPlayerController_C::LoadBattleSound(const struct FString& BankName, const struct FString& EventName, int SoundID)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.LoadBattleSound");

	ABP_STExtraPlayerController_C_LoadBattleSound_Params params;
	params.BankName = BankName;
	params.EventName = EventName;
	params.SoundID = SoundID;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                               
                                              
              
                                                                                         

void ABP_STExtraPlayerController_C::SetAlwaysHideTouchInterface(bool Hide)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.SetAlwaysHideTouchInterface");

	ABP_STExtraPlayerController_C_SetAlwaysHideTouchInterface_Params params;
	params.Hide = Hide;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                       
                                              
              
                                                                                           

void ABP_STExtraPlayerController_C::PlayBattleSoundInBP(int SoundID)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.PlayBattleSoundInBP");

	ABP_STExtraPlayerController_C_PlayBattleSoundInBP_Params params;
	params.SoundID = SoundID;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                             
                                                                  
              
                                                                                  
                                                                                

bool ABP_STExtraPlayerController_C::IsReleasePosInAimBtnRange(struct FVector* Loc)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.IsReleasePosInAimBtnRange");

	ABP_STExtraPlayerController_C_IsReleasePosInAimBtnRange_Params params;
	params.Loc = Loc;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                                                      
                                                           

void ABP_STExtraPlayerController_C::ReadEmoteDataRowPC()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadEmoteDataRowPC");

	ABP_STExtraPlayerController_C_ReadEmoteDataRowPC_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                
                                                           
              
                                                                   

void ABP_STExtraPlayerController_C::IsAtaptation(bool* adaptation)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.IsAtaptation");

	ABP_STExtraPlayerController_C_IsAtaptation_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (adaptation != nullptr)
		*adaptation = params.adaptation;
}


                                                                                       
                                                           

void ABP_STExtraPlayerController_C::ReadAdaptationTable()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadAdaptationTable");

	ABP_STExtraPlayerController_C_ReadAdaptationTable_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                               
                                              

void ABP_STExtraPlayerController_C::InitWeather()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InitWeather");

	ABP_STExtraPlayerController_C_InitWeather_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                  
                                                           

void ABP_STExtraPlayerController_C::SetMotionParam()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.SetMotionParam");

	ABP_STExtraPlayerController_C_SetMotionParam_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                    
                                                                        
              
                                                        

void ABP_STExtraPlayerController_C::GetStickLeftSize(struct FVector2D* Size)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.GetStickLeftSize");

	ABP_STExtraPlayerController_C_GetStickLeftSize_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (Size != nullptr)
		*Size = params.Size;
}


                                                                                  
                                              

void ABP_STExtraPlayerController_C::ShowFightingUI()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ShowFightingUI");

	ABP_STExtraPlayerController_C_ShowFightingUI_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                            
                                                           
              
                                                                                            

void ABP_STExtraPlayerController_C::ReadConfigCrossHairColor(int NewParam)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadConfigCrossHairColor");

	ABP_STExtraPlayerController_C_ReadConfigCrossHairColor_Params params;
	params.NewParam = NewParam;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                           
                                              
              
                                                                                            

void ABP_STExtraPlayerController_C::ReadConfigMotionControl(int NewParam)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadConfigMotionControl");

	ABP_STExtraPlayerController_C_ReadConfigMotionControl_Params params;
	params.NewParam = NewParam;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                     
                                              
              
                                                                                             

void ABP_STExtraPlayerController_C::ReadConfigAutoAim(bool NewParam)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadConfigAutoAim");

	ABP_STExtraPlayerController_C_ReadConfigAutoAim_Params params;
	params.NewParam = NewParam;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                     
                                                           

void ABP_STExtraPlayerController_C::ReadConfigFromHUD()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReadConfigFromHUD");

	ABP_STExtraPlayerController_C_ReadConfigFromHUD_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                         
                                              

void ABP_STExtraPlayerController_C::DebugNotDrawGuideLine()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.DebugNotDrawGuideLine");

	ABP_STExtraPlayerController_C_DebugNotDrawGuideLine_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                 
                                              

void ABP_STExtraPlayerController_C::SwitchAimMode()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.SwitchAimMode");

	ABP_STExtraPlayerController_C_SwitchAimMode_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                           
                                              

void ABP_STExtraPlayerController_C::HandleJumpBtnPressEvent()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.HandleJumpBtnPressEvent");

	ABP_STExtraPlayerController_C_HandleJumpBtnPressEvent_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                
                                      

void ABP_STExtraPlayerController_C::OnRep_bInCar()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnRep_bInCar");

	ABP_STExtraPlayerController_C_OnRep_bInCar_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                             
                                              
              
                                                                                               

void ABP_STExtraPlayerController_C::RefreshUI(float DeltaTime)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.RefreshUI");

	ABP_STExtraPlayerController_C_RefreshUI_Params params;
	params.DeltaTime = DeltaTime;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                    
                                              

void ABP_STExtraPlayerController_C::UpdateInputPanel()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.UpdateInputPanel");

	ABP_STExtraPlayerController_C_UpdateInputPanel_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                      
                                              

void ABP_STExtraPlayerController_C::RefreshWeaponPanel()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.RefreshWeaponPanel");

	ABP_STExtraPlayerController_C_RefreshWeaponPanel_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                        
                                              
              
                                                                                             

void ABP_STExtraPlayerController_C::SetTouchInputEnabled(bool bEnabled)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.SetTouchInputEnabled");

	ABP_STExtraPlayerController_C_SetTouchInputEnabled_Params params;
	params.bEnabled = bEnabled;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                        
                                              
              
                                                                                          

void ABP_STExtraPlayerController_C::ShowMainInputControl(bool bShow)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ShowMainInputControl");

	ABP_STExtraPlayerController_C_ShowMainInputControl_Params params;
	params.bShow = bShow;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                      
                                                           
              
                                                                                          

void ABP_STExtraPlayerController_C::ShowTouchInterface(bool bShow)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ShowTouchInterface");

	ABP_STExtraPlayerController_C_ShowTouchInterface_Params params;
	params.bShow = bShow;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                   
                                              
              
                                                                                                 

void ABP_STExtraPlayerController_C::EnableDeathGray(float BlendWeight)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.EnableDeathGray");

	ABP_STExtraPlayerController_C_EnableDeathGray_Params params;
	params.BlendWeight = BlendWeight;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                         
                                              
              
                                                                                          

void ABP_STExtraPlayerController_C::SetDeathGrayLerpValue(float Lerp)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.SetDeathGrayLerpValue");

	ABP_STExtraPlayerController_C_SetDeathGrayLerpValue_Params params;
	params.Lerp = Lerp;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                        
                                              

void ABP_STExtraPlayerController_C::SetPostProcessVolume()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.SetPostProcessVolume");

	ABP_STExtraPlayerController_C_SetPostProcessVolume_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                          
                                                     

void ABP_STExtraPlayerController_C::UserConstructionScript()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.UserConstructionScript");

	ABP_STExtraPlayerController_C_UserConstructionScript_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                           
                   

void ABP_STExtraPlayerController_C::GrayToOne__FinishedFunc()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.GrayToOne__FinishedFunc");

	ABP_STExtraPlayerController_C_GrayToOne__FinishedFunc_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                         
                   

void ABP_STExtraPlayerController_C::GrayToOne__UpdateFunc()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.GrayToOne__UpdateFunc");

	ABP_STExtraPlayerController_C_GrayToOne__UpdateFunc_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                            
                   

void ABP_STExtraPlayerController_C::GrayToZero__FinishedFunc()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.GrayToZero__FinishedFunc");

	ABP_STExtraPlayerController_C_GrayToZero__FinishedFunc_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                          
                   

void ABP_STExtraPlayerController_C::GrayToZero__UpdateFunc()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.GrayToZero__UpdateFunc");

	ABP_STExtraPlayerController_C_GrayToZero__UpdateFunc_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                    
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSwimDown_K2Node_InputActionEvent_174(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSwimDown_K2Node_InputActionEvent_174");

	ABP_STExtraPlayerController_C_InpActEvt_PCSwimDown_K2Node_InputActionEvent_174_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                    
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSwimDown_K2Node_InputActionEvent_173(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSwimDown_K2Node_InputActionEvent_173");

	ABP_STExtraPlayerController_C_InpActEvt_PCSwimDown_K2Node_InputActionEvent_173_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                          
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSetMouseCursor_K2Node_InputActionEvent_172(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSetMouseCursor_K2Node_InputActionEvent_172");

	ABP_STExtraPlayerController_C_InpActEvt_PCSetMouseCursor_K2Node_InputActionEvent_172_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCFire_K2Node_InputActionEvent_171(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCFire_K2Node_InputActionEvent_171");

	ABP_STExtraPlayerController_C_InpActEvt_PCFire_K2Node_InputActionEvent_171_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCFire_K2Node_InputActionEvent_170(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCFire_K2Node_InputActionEvent_170");

	ABP_STExtraPlayerController_C_InpActEvt_PCFire_K2Node_InputActionEvent_170_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                               
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCAim_K2Node_InputActionEvent_169(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCAim_K2Node_InputActionEvent_169");

	ABP_STExtraPlayerController_C_InpActEvt_PCAim_K2Node_InputActionEvent_169_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                               
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCAim_K2Node_InputActionEvent_168(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCAim_K2Node_InputActionEvent_168");

	ABP_STExtraPlayerController_C_InpActEvt_PCAim_K2Node_InputActionEvent_168_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                                 
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSwitchWeaponShootType_K2Node_InputActionEvent_167(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSwitchWeaponShootType_K2Node_InputActionEvent_167");

	ABP_STExtraPlayerController_C_InpActEvt_PCSwitchWeaponShootType_K2Node_InputActionEvent_167_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCChangeThrowMode_K2Node_InputActionEvent_166(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCChangeThrowMode_K2Node_InputActionEvent_166");

	ABP_STExtraPlayerController_C_InpActEvt_PCChangeThrowMode_K2Node_InputActionEvent_166_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                      
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCFreeCamera_K2Node_InputActionEvent_165(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCFreeCamera_K2Node_InputActionEvent_165");

	ABP_STExtraPlayerController_C_InpActEvt_PCFreeCamera_K2Node_InputActionEvent_165_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                      
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCFreeCamera_K2Node_InputActionEvent_164(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCFreeCamera_K2Node_InputActionEvent_164");

	ABP_STExtraPlayerController_C_InpActEvt_PCFreeCamera_K2Node_InputActionEvent_164_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCEntireMapZoomIn_K2Node_InputActionEvent_163(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCEntireMapZoomIn_K2Node_InputActionEvent_163");

	ABP_STExtraPlayerController_C_InpActEvt_PCEntireMapZoomIn_K2Node_InputActionEvent_163_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                            
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCEntireMapZoomOut_K2Node_InputActionEvent_162(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCEntireMapZoomOut_K2Node_InputActionEvent_162");

	ABP_STExtraPlayerController_C_InpActEvt_PCEntireMapZoomOut_K2Node_InputActionEvent_162_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                  
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCReload_K2Node_InputActionEvent_161(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCReload_K2Node_InputActionEvent_161");

	ABP_STExtraPlayerController_C_InpActEvt_PCReload_K2Node_InputActionEvent_161_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                 
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCProne_K2Node_InputActionEvent_160(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCProne_K2Node_InputActionEvent_160");

	ABP_STExtraPlayerController_C_InpActEvt_PCProne_K2Node_InputActionEvent_160_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSwitchPMode_K2Node_InputActionEvent_159(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSwitchPMode_K2Node_InputActionEvent_159");

	ABP_STExtraPlayerController_C_InpActEvt_PCSwitchPMode_K2Node_InputActionEvent_159_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                      
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCAutoSprint_K2Node_InputActionEvent_158(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCAutoSprint_K2Node_InputActionEvent_158");

	ABP_STExtraPlayerController_C_InpActEvt_PCAutoSprint_K2Node_InputActionEvent_158_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                  
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCCrouch_K2Node_InputActionEvent_157(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCCrouch_K2Node_InputActionEvent_157");

	ABP_STExtraPlayerController_C_InpActEvt_PCCrouch_K2Node_InputActionEvent_157_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                            
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectNextWeapon_K2Node_InputActionEvent_156(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectNextWeapon_K2Node_InputActionEvent_156");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectNextWeapon_K2Node_InputActionEvent_156_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectPreWeapon_K2Node_InputActionEvent_155(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectPreWeapon_K2Node_InputActionEvent_155");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectPreWeapon_K2Node_InputActionEvent_155_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                          
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSetTeamSpeaker_K2Node_InputActionEvent_154(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSetTeamSpeaker_K2Node_InputActionEvent_154");

	ABP_STExtraPlayerController_C_InpActEvt_PCSetTeamSpeaker_K2Node_InputActionEvent_154_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSetTeamMicphone_K2Node_InputActionEvent_153(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSetTeamMicphone_K2Node_InputActionEvent_153");

	ABP_STExtraPlayerController_C_InpActEvt_PCSetTeamMicphone_K2Node_InputActionEvent_153_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                         
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectGrenade_K2Node_InputActionEvent_152(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectGrenade_K2Node_InputActionEvent_152");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectGrenade_K2Node_InputActionEvent_152_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                              
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectSmokeGrenade_K2Node_InputActionEvent_151(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectSmokeGrenade_K2Node_InputActionEvent_151");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectSmokeGrenade_K2Node_InputActionEvent_151_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                        
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectMedKit_K2Node_InputActionEvent_150(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectMedKit_K2Node_InputActionEvent_150");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectMedKit_K2Node_InputActionEvent_150_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                                              
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectMolotovCocktailOrStunGrenade_K2Node_InputActionEvent_149(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectMolotovCocktailOrStunGrenade_K2Node_InputActionEvent_149");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectMolotovCocktailOrStunGrenade_K2Node_InputActionEvent_149_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                             
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectFirstAidKit_K2Node_InputActionEvent_148(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectFirstAidKit_K2Node_InputActionEvent_148");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectFirstAidKit_K2Node_InputActionEvent_148_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                          
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectBandages_K2Node_InputActionEvent_147(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectBandages_K2Node_InputActionEvent_147");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectBandages_K2Node_InputActionEvent_147_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                             
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectEnergyDrink_K2Node_InputActionEvent_146(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectEnergyDrink_K2Node_InputActionEvent_146");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectEnergyDrink_K2Node_InputActionEvent_146_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectMelee_K2Node_InputActionEvent_145(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectMelee_K2Node_InputActionEvent_145");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectMelee_K2Node_InputActionEvent_145_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCCancelThrow_K2Node_InputActionEvent_144(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCCancelThrow_K2Node_InputActionEvent_144");

	ABP_STExtraPlayerController_C_InpActEvt_PCCancelThrow_K2Node_InputActionEvent_144_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                 
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVault_K2Node_InputActionEvent_143(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVault_K2Node_InputActionEvent_143");

	ABP_STExtraPlayerController_C_InpActEvt_PCVault_K2Node_InputActionEvent_143_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                 
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVault_K2Node_InputActionEvent_142(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVault_K2Node_InputActionEvent_142");

	ABP_STExtraPlayerController_C_InpActEvt_PCVault_K2Node_InputActionEvent_142_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                  
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSprint_K2Node_InputActionEvent_141(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSprint_K2Node_InputActionEvent_141");

	ABP_STExtraPlayerController_C_InpActEvt_PCSprint_K2Node_InputActionEvent_141_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                  
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSprint_K2Node_InputActionEvent_140(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSprint_K2Node_InputActionEvent_140");

	ABP_STExtraPlayerController_C_InpActEvt_PCSprint_K2Node_InputActionEvent_140_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                   
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCCloseUI_K2Node_InputActionEvent_139(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCCloseUI_K2Node_InputActionEvent_139");

	ABP_STExtraPlayerController_C_InpActEvt_PCCloseUI_K2Node_InputActionEvent_139_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                      
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCChangeSeat_K2Node_InputActionEvent_138(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCChangeSeat_K2Node_InputActionEvent_138");

	ABP_STExtraPlayerController_C_InpActEvt_PCChangeSeat_K2Node_InputActionEvent_138_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                      
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCChangeSeat_K2Node_InputActionEvent_137(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCChangeSeat_K2Node_InputActionEvent_137");

	ABP_STExtraPlayerController_C_InpActEvt_PCChangeSeat_K2Node_InputActionEvent_137_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCExitVehicle_K2Node_InputActionEvent_136(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCExitVehicle_K2Node_InputActionEvent_136");

	ABP_STExtraPlayerController_C_InpActEvt_PCExitVehicle_K2Node_InputActionEvent_136_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCBasicSkill1_K2Node_InputActionEvent_135(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCBasicSkill1_K2Node_InputActionEvent_135");

	ABP_STExtraPlayerController_C_InpActEvt_PCBasicSkill1_K2Node_InputActionEvent_135_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCBasicSkill1_K2Node_InputActionEvent_134(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCBasicSkill1_K2Node_InputActionEvent_134");

	ABP_STExtraPlayerController_C_InpActEvt_PCBasicSkill1_K2Node_InputActionEvent_134_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCBasicSkill2_K2Node_InputActionEvent_133(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCBasicSkill2_K2Node_InputActionEvent_133");

	ABP_STExtraPlayerController_C_InpActEvt_PCBasicSkill2_K2Node_InputActionEvent_133_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCBasicSkill2_K2Node_InputActionEvent_132(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCBasicSkill2_K2Node_InputActionEvent_132");

	ABP_STExtraPlayerController_C_InpActEvt_PCBasicSkill2_K2Node_InputActionEvent_132_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCBasicSkill3_K2Node_InputActionEvent_131(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCBasicSkill3_K2Node_InputActionEvent_131");

	ABP_STExtraPlayerController_C_InpActEvt_PCBasicSkill3_K2Node_InputActionEvent_131_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCBasicSkill3_K2Node_InputActionEvent_130(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCBasicSkill3_K2Node_InputActionEvent_130");

	ABP_STExtraPlayerController_C_InpActEvt_PCBasicSkill3_K2Node_InputActionEvent_130_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                          
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVehicleForward_K2Node_InputActionEvent_129(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVehicleForward_K2Node_InputActionEvent_129");

	ABP_STExtraPlayerController_C_InpActEvt_PCVehicleForward_K2Node_InputActionEvent_129_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                          
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVehicleForward_K2Node_InputActionEvent_128(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVehicleForward_K2Node_InputActionEvent_128");

	ABP_STExtraPlayerController_C_InpActEvt_PCVehicleForward_K2Node_InputActionEvent_128_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVehicleBackward_K2Node_InputActionEvent_127(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVehicleBackward_K2Node_InputActionEvent_127");

	ABP_STExtraPlayerController_C_InpActEvt_PCVehicleBackward_K2Node_InputActionEvent_127_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVehicleBackward_K2Node_InputActionEvent_126(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVehicleBackward_K2Node_InputActionEvent_126");

	ABP_STExtraPlayerController_C_InpActEvt_PCVehicleBackward_K2Node_InputActionEvent_126_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVehicleTurnLeft_K2Node_InputActionEvent_125(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVehicleTurnLeft_K2Node_InputActionEvent_125");

	ABP_STExtraPlayerController_C_InpActEvt_PCVehicleTurnLeft_K2Node_InputActionEvent_125_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVehicleTurnLeft_K2Node_InputActionEvent_124(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVehicleTurnLeft_K2Node_InputActionEvent_124");

	ABP_STExtraPlayerController_C_InpActEvt_PCVehicleTurnLeft_K2Node_InputActionEvent_124_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                            
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVehicleTurnRight_K2Node_InputActionEvent_123(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVehicleTurnRight_K2Node_InputActionEvent_123");

	ABP_STExtraPlayerController_C_InpActEvt_PCVehicleTurnRight_K2Node_InputActionEvent_123_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                            
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVehicleTurnRight_K2Node_InputActionEvent_122(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVehicleTurnRight_K2Node_InputActionEvent_122");

	ABP_STExtraPlayerController_C_InpActEvt_PCVehicleTurnRight_K2Node_InputActionEvent_122_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                          
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVehicleControl_K2Node_InputActionEvent_121(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVehicleControl_K2Node_InputActionEvent_121");

	ABP_STExtraPlayerController_C_InpActEvt_PCVehicleControl_K2Node_InputActionEvent_121_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                          
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCVehicleControl_K2Node_InputActionEvent_120(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCVehicleControl_K2Node_InputActionEvent_120");

	ABP_STExtraPlayerController_C_InpActEvt_PCVehicleControl_K2Node_InputActionEvent_120_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                          
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCAircraftThrust_K2Node_InputActionEvent_119(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCAircraftThrust_K2Node_InputActionEvent_119");

	ABP_STExtraPlayerController_C_InpActEvt_PCAircraftThrust_K2Node_InputActionEvent_119_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                          
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCAircraftThrust_K2Node_InputActionEvent_118(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCAircraftThrust_K2Node_InputActionEvent_118");

	ABP_STExtraPlayerController_C_InpActEvt_PCAircraftThrust_K2Node_InputActionEvent_118_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                                  
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCAircraftThrustBackward_K2Node_InputActionEvent_117(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCAircraftThrustBackward_K2Node_InputActionEvent_117");

	ABP_STExtraPlayerController_C_InpActEvt_PCAircraftThrustBackward_K2Node_InputActionEvent_117_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                                  
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCAircraftThrustBackward_K2Node_InputActionEvent_116(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCAircraftThrustBackward_K2Node_InputActionEvent_116");

	ABP_STExtraPlayerController_C_InpActEvt_PCAircraftThrustBackward_K2Node_InputActionEvent_116_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                                 
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_SwitchToTeam_PostTeamID_K2Node_InputActionEvent_115(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_SwitchToTeam_PostTeamID_K2Node_InputActionEvent_115");

	ABP_STExtraPlayerController_C_InpActEvt_SwitchToTeam_PostTeamID_K2Node_InputActionEvent_115_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                                  
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_SwitchToTeam_ClearTeamID_K2Node_InputActionEvent_114(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_SwitchToTeam_ClearTeamID_K2Node_InputActionEvent_114");

	ABP_STExtraPlayerController_C_InpActEvt_SwitchToTeam_ClearTeamID_K2Node_InputActionEvent_114_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                                
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_SwitchToTeam_DelOneNum_K2Node_InputActionEvent_113(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_SwitchToTeam_DelOneNum_K2Node_InputActionEvent_113");

	ABP_STExtraPlayerController_C_InpActEvt_SwitchToTeam_DelOneNum_K2Node_InputActionEvent_113_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                             
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_ToggleTeamListPanel_K2Node_InputActionEvent_112(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_ToggleTeamListPanel_K2Node_InputActionEvent_112");

	ABP_STExtraPlayerController_C_InpActEvt_ToggleTeamListPanel_K2Node_InputActionEvent_112_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                             
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_ToggleTeamListPanel_K2Node_InputActionEvent_111(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_ToggleTeamListPanel_K2Node_InputActionEvent_111");

	ABP_STExtraPlayerController_C_InpActEvt_ToggleTeamListPanel_K2Node_InputActionEvent_111_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                         
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_OBSkipOverPanel_K2Node_InputActionEvent_110(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_OBSkipOverPanel_K2Node_InputActionEvent_110");

	ABP_STExtraPlayerController_C_InpActEvt_OBSkipOverPanel_K2Node_InputActionEvent_110_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_SwitchToTeammate1_K2Node_InputActionEvent_109(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_SwitchToTeammate1_K2Node_InputActionEvent_109");

	ABP_STExtraPlayerController_C_InpActEvt_SwitchToTeammate1_K2Node_InputActionEvent_109_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_SwitchToTeammate2_K2Node_InputActionEvent_108(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_SwitchToTeammate2_K2Node_InputActionEvent_108");

	ABP_STExtraPlayerController_C_InpActEvt_SwitchToTeammate2_K2Node_InputActionEvent_108_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_SwitchToTeammate3_K2Node_InputActionEvent_107(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_SwitchToTeammate3_K2Node_InputActionEvent_107");

	ABP_STExtraPlayerController_C_InpActEvt_SwitchToTeammate3_K2Node_InputActionEvent_107_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                           
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_SwitchToTeammate4_K2Node_InputActionEvent_106(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_SwitchToTeammate4_K2Node_InputActionEvent_106");

	ABP_STExtraPlayerController_C_InpActEvt_SwitchToTeammate4_K2Node_InputActionEvent_106_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                          
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_OBSwitchFreeView_K2Node_InputActionEvent_105(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_OBSwitchFreeView_K2Node_InputActionEvent_105");

	ABP_STExtraPlayerController_C_InpActEvt_OBSwitchFreeView_K2Node_InputActionEvent_105_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                    
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCPeekLeft_K2Node_InputActionEvent_104(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCPeekLeft_K2Node_InputActionEvent_104");

	ABP_STExtraPlayerController_C_InpActEvt_PCPeekLeft_K2Node_InputActionEvent_104_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                    
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCPeekLeft_K2Node_InputActionEvent_103(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCPeekLeft_K2Node_InputActionEvent_103");

	ABP_STExtraPlayerController_C_InpActEvt_PCPeekLeft_K2Node_InputActionEvent_103_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCChangeSight_K2Node_InputActionEvent_102(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCChangeSight_K2Node_InputActionEvent_102");

	ABP_STExtraPlayerController_C_InpActEvt_PCChangeSight_K2Node_InputActionEvent_102_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                       
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCChangeSight_K2Node_InputActionEvent_101(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCChangeSight_K2Node_InputActionEvent_101");

	ABP_STExtraPlayerController_C_InpActEvt_PCChangeSight_K2Node_InputActionEvent_101_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                     
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCQuickSign_K2Node_InputActionEvent_100(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCQuickSign_K2Node_InputActionEvent_100");

	ABP_STExtraPlayerController_C_InpActEvt_PCQuickSign_K2Node_InputActionEvent_100_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                        
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectWeapon3_K2Node_InputActionEvent_99(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectWeapon3_K2Node_InputActionEvent_99");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectWeapon3_K2Node_InputActionEvent_99_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                        
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectWeapon2_K2Node_InputActionEvent_98(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectWeapon2_K2Node_InputActionEvent_98");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectWeapon2_K2Node_InputActionEvent_98_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                        
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSelectWeapon1_K2Node_InputActionEvent_97(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSelectWeapon1_K2Node_InputActionEvent_97");

	ABP_STExtraPlayerController_C_InpActEvt_PCSelectWeapon1_K2Node_InputActionEvent_97_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                        
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCQuickChatMenu_K2Node_InputActionEvent_96(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCQuickChatMenu_K2Node_InputActionEvent_96");

	ABP_STExtraPlayerController_C_InpActEvt_PCQuickChatMenu_K2Node_InputActionEvent_96_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                   
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCBackPack_K2Node_InputActionEvent_95(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCBackPack_K2Node_InputActionEvent_95");

	ABP_STExtraPlayerController_C_InpActEvt_PCBackPack_K2Node_InputActionEvent_95_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                    
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCEntireMap_K2Node_InputActionEvent_94(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCEntireMap_K2Node_InputActionEvent_94");

	ABP_STExtraPlayerController_C_InpActEvt_PCEntireMap_K2Node_InputActionEvent_94_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                 
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSwimup_K2Node_InputActionEvent_93(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSwimup_K2Node_InputActionEvent_93");

	ABP_STExtraPlayerController_C_InpActEvt_PCSwimup_K2Node_InputActionEvent_93_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                 
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCSwimup_K2Node_InputActionEvent_92(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCSwimup_K2Node_InputActionEvent_92");

	ABP_STExtraPlayerController_C_InpActEvt_PCSwimup_K2Node_InputActionEvent_92_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                    
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCPeekRight_K2Node_InputActionEvent_91(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCPeekRight_K2Node_InputActionEvent_91");

	ABP_STExtraPlayerController_C_InpActEvt_PCPeekRight_K2Node_InputActionEvent_91_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                    
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCPeekRight_K2Node_InputActionEvent_90(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCPeekRight_K2Node_InputActionEvent_90");

	ABP_STExtraPlayerController_C_InpActEvt_PCPeekRight_K2Node_InputActionEvent_90_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                               
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_GoBack_K2Node_InputActionEvent_89(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_GoBack_K2Node_InputActionEvent_89");

	ABP_STExtraPlayerController_C_InpActEvt_GoBack_K2Node_InputActionEvent_89_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                         
                   
              
                                                              

void ABP_STExtraPlayerController_C::InpActEvt_PCOBViewAttacker_K2Node_InputActionEvent_88(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InpActEvt_PCOBViewAttacker_K2Node_InputActionEvent_88");

	ABP_STExtraPlayerController_C_InpActEvt_PCOBViewAttacker_K2Node_InputActionEvent_88_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                         
                                  
              
                                                                                            
                                                                                              

void ABP_STExtraPlayerController_C::OnShowAnimationButton(bool* IsShow, int* NewUIType)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnShowAnimationButton");

	ABP_STExtraPlayerController_C_OnShowAnimationButton_Params params;
	params.IsShow = IsShow;
	params.NewUIType = NewUIType;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                   
                                  
              
                                                                                                      

void ABP_STExtraPlayerController_C::OnCharacterCurrentActivityIDRep(int* CurrentActivityID)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnCharacterCurrentActivityIDRep");

	ABP_STExtraPlayerController_C_OnCharacterCurrentActivityIDRep_Params params;
	params.CurrentActivityID = CurrentActivityID;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                    
                                     

void ABP_STExtraPlayerController_C::ReceiveBeginPlay()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReceiveBeginPlay");

	ABP_STExtraPlayerController_C_ReceiveBeginPlay_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                           
                                  
              
                                                                                          

void ABP_STExtraPlayerController_C::OnSpectatorCameraChange(bool* bDie)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnSpectatorCameraChange");

	ABP_STExtraPlayerController_C_OnSpectatorCameraChange_Params params;
	params.bDie = bDie;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                         
                                      

void ABP_STExtraPlayerController_C::OnStopFireEventHandle()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnStopFireEventHandle");

	ABP_STExtraPlayerController_C_OnStopFireEventHandle_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                             
                                      
              
                                                                                                                              

void ABP_STExtraPlayerController_C::OnSwitchCameraSatrtHandle(TEnumAsByte<enum EPlayerCameraMode> CameraMode)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnSwitchCameraSatrtHandle");

	ABP_STExtraPlayerController_C_OnSwitchCameraSatrtHandle_Params params;
	params.CameraMode = CameraMode;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                              
                                      
              
                                                                                                                         
                                                                                                         

void ABP_STExtraPlayerController_C::OnPlayerPutDownActorHandle(class ASTExtraBaseCharacter* TargetPlayer, class AActor* TargetActor)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnPlayerPutDownActorHandle");

	ABP_STExtraPlayerController_C_OnPlayerPutDownActorHandle_Params params;
	params.TargetPlayer = TargetPlayer;
	params.TargetActor = TargetActor;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                        
                                      

void ABP_STExtraPlayerController_C::OnSwitchWeaponHandle()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnSwitchWeaponHandle");

	ABP_STExtraPlayerController_C_OnSwitchWeaponHandle_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                               
                                  
              
                                                                                                   

void ABP_STExtraPlayerController_C::ReceiveTick(float* DeltaSeconds)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReceiveTick");

	ABP_STExtraPlayerController_C_ReceiveTick_Params params;
	params.DeltaSeconds = DeltaSeconds;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                            
                                      

void ABP_STExtraPlayerController_C::OnUseInventoryitemHandle()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnUseInventoryitemHandle");

	ABP_STExtraPlayerController_C_OnUseInventoryitemHandle_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                         
                                  
              
                                                                                                                           

void ABP_STExtraPlayerController_C::RefreshTopMostUIPanel(TEnumAsByte<enum ETopMostUIPanelType>* Type)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.RefreshTopMostUIPanel");

	ABP_STExtraPlayerController_C_RefreshTopMostUIPanel_Params params;
	params.Type = Type;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                             
                                      

void ABP_STExtraPlayerController_C::GameStart()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.GameStart");

	ABP_STExtraPlayerController_C_GameStart_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                       
                                      
              
                                                                                             

void ABP_STExtraPlayerController_C::SetMoveableAirborne(bool NewParam)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.SetMoveableAirborne");

	ABP_STExtraPlayerController_C_SetMoveableAirborne_Params params;
	params.NewParam = NewParam;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                   
                                  

void ABP_STExtraPlayerController_C::OnLandOnGroundAfterJumpPlaneEnd()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnLandOnGroundAfterJumpPlaneEnd");

	ABP_STExtraPlayerController_C_OnLandOnGroundAfterJumpPlaneEnd_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                             
                                                                  
              
                                                                                                                                        

void ABP_STExtraPlayerController_C::SetPanels(TArray<class UUAEUserWidget*>* panels)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.SetPanels");

	ABP_STExtraPlayerController_C_SetPanels_Params params;
	params.panels = panels;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                             
                                  
              
                                                                                                

void ABP_STExtraPlayerController_C::PressFire(int* FingerIndex)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.PressFire");

	ABP_STExtraPlayerController_C_PressFire_Params params;
	params.FingerIndex = FingerIndex;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                               
                                  
              
                                                                                           

void ABP_STExtraPlayerController_C::ShowFireBtn(bool* bShow)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ShowFireBtn");

	ABP_STExtraPlayerController_C_ShowFireBtn_Params params;
	params.bShow = bShow;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                
                                  
              
                                                                                             

void ABP_STExtraPlayerController_C::PressGrenade(bool* isThrow)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.PressGrenade");

	ABP_STExtraPlayerController_C_PressGrenade_Params params;
	params.isThrow = isThrow;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                               
                                  
              
                                                                                           
                                                                                           

void ABP_STExtraPlayerController_C::MemberVoice(int* Member, int* status)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.MemberVoice");

	ABP_STExtraPlayerController_C_MemberVoice_Params params;
	params.Member = Member;
	params.status = status;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                        
                                  

void ABP_STExtraPlayerController_C::ReceiveClientRestart()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReceiveClientRestart");

	ABP_STExtraPlayerController_C_ReceiveClientRestart_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                           
                                               
              
                                                                                                                                        
                                                                                                                
                                                                                            

void ABP_STExtraPlayerController_C::OnWeaponEquipAttachment(TEnumAsByte<enum ESurviveWeaponPropSlot>* WeaponPropSlot, struct FItemDefineID* DefineID, bool* bEquip)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnWeaponEquipAttachment");

	ABP_STExtraPlayerController_C_OnWeaponEquipAttachment_Params params;
	params.WeaponPropSlot = WeaponPropSlot;
	params.DefineID = DefineID;
	params.bEquip = bEquip;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                            
                                      

void ABP_STExtraPlayerController_C::MotionControlAndroidTick()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.MotionControlAndroidTick");

	ABP_STExtraPlayerController_C_MotionControlAndroidTick_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                            
                                     

void ABP_STExtraPlayerController_C::ReceiveBackpackComponent()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReceiveBackpackComponent");

	ABP_STExtraPlayerController_C_ReceiveBackpackComponent_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                       
                                               
              
                                                                                                                             
                                                                                                                              
                                                                                                
                                                                                                         

void ABP_STExtraPlayerController_C::InitNewbieComponent(TArray<int>* FinishedGuide, TArray<int>* FinishedCounts, int* PlayerLevel, int* PlayerExperienceType)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.InitNewbieComponent");

	ABP_STExtraPlayerController_C_InitNewbieComponent_Params params;
	params.FinishedGuide = FinishedGuide;
	params.FinishedCounts = FinishedCounts;
	params.PlayerLevel = PlayerLevel;
	params.PlayerExperienceType = PlayerExperienceType;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                  
                                      

void ABP_STExtraPlayerController_C::DebugOpenGuide()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.DebugOpenGuide");

	ABP_STExtraPlayerController_C_DebugOpenGuide_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                        
                                               
              
                                                                                                                                   
                                                                                                    

void ABP_STExtraPlayerController_C::BP_OceanSideDetected(struct FVector* OceansideLocation, bool* bDetectedRiver)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.BP_OceanSideDetected");

	ABP_STExtraPlayerController_C_BP_OceanSideDetected_Params params;
	params.OceansideLocation = OceansideLocation;
	params.bDetectedRiver = bDetectedRiver;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                          
                                  
              
                                                                                            

void ABP_STExtraPlayerController_C::CallShowTouchInterface(bool* InShow)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.CallShowTouchInterface");

	ABP_STExtraPlayerController_C_CallShowTouchInterface_Params params;
	params.InShow = InShow;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                          
                                  

void ABP_STExtraPlayerController_C::OnGameModeStateChanged()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnGameModeStateChanged");

	ABP_STExtraPlayerController_C_OnGameModeStateChanged_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                               
                                  

void ABP_STExtraPlayerController_C::ReleaseFire()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReleaseFire");

	ABP_STExtraPlayerController_C_ReleaseFire_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                           
                                  

void ABP_STExtraPlayerController_C::OnRep_InWateringRangeBP()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.OnRep_InWateringRangeBP");

	ABP_STExtraPlayerController_C_OnRep_InWateringRangeBP_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                       
                                      

void ABP_STExtraPlayerController_C::PlayerExitJumpEvent()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.PlayerExitJumpEvent");

	ABP_STExtraPlayerController_C_PlayerExitJumpEvent_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                              
                                      

void ABP_STExtraPlayerController_C::EnterFightingStateDelegate()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.EnterFightingStateDelegate");

	ABP_STExtraPlayerController_C_EnterFightingStateDelegate_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                              
                                      
              
                                                                                                   

void ABP_STExtraPlayerController_C::GameStartCountDownDelegate(float CountDownTime)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.GameStartCountDownDelegate");

	ABP_STExtraPlayerController_C_GameStartCountDownDelegate_Params params;
	params.CountDownTime = CountDownTime;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                       
                                      

void ABP_STExtraPlayerController_C::LuaReceiveBeginPlay()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.LuaReceiveBeginPlay");

	ABP_STExtraPlayerController_C_LuaReceiveBeginPlay_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                  
                                      
              
                                                                                              

void ABP_STExtraPlayerController_C::DynamicHoldGun(bool BoolValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.DynamicHoldGun");

	ABP_STExtraPlayerController_C_DynamicHoldGun_Params params;
	params.BoolValue = BoolValue;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                 
                                  

void ABP_STExtraPlayerController_C::ActivateDefaultTouchInterface()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ActivateDefaultTouchInterface");

	ABP_STExtraPlayerController_C_ActivateDefaultTouchInterface_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                               
                
              
                                                                                              

void ABP_STExtraPlayerController_C::ExecuteUbergraph_BP_STExtraPlayerController(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ExecuteUbergraph_BP_STExtraPlayerController");

	ABP_STExtraPlayerController_C_ExecuteUbergraph_BP_STExtraPlayerController_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                  
                                                        

void ABP_STExtraPlayerController_C::VaultFailDS__DelegateSignature()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.VaultFailDS__DelegateSignature");

	ABP_STExtraPlayerController_C_VaultFailDS__DelegateSignature_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                   
                                                        

void ABP_STExtraPlayerController_C::BindEventToBackpackComponent__DelegateSignature()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.BindEventToBackpackComponent__DelegateSignature");

	ABP_STExtraPlayerController_C_BindEventToBackpackComponent__DelegateSignature_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                       
                                                        
              
                                                                                             

void ABP_STExtraPlayerController_C::PlayerLeaveWater__DelegateSignature(bool HideLung)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.PlayerLeaveWater__DelegateSignature");

	ABP_STExtraPlayerController_C_PlayerLeaveWater__DelegateSignature_Params params;
	params.HideLung = HideLung;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                       
                                                        

void ABP_STExtraPlayerController_C::PlayerEnterWater__DelegateSignature()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.PlayerEnterWater__DelegateSignature");

	ABP_STExtraPlayerController_C_PlayerEnterWater__DelegateSignature_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                     
                                                        

void ABP_STExtraPlayerController_C::AirborneLanded__DelegateSignature()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.AirborneLanded__DelegateSignature");

	ABP_STExtraPlayerController_C_AirborneLanded__DelegateSignature_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                     
                                                        

void ABP_STExtraPlayerController_C::ReloadingCDEnd__DelegateSignature()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReloadingCDEnd__DelegateSignature");

	ABP_STExtraPlayerController_C_ReloadingCDEnd__DelegateSignature_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                       
                                                        
              
                                                                                        

void ABP_STExtraPlayerController_C::ReloadingCDStart__DelegateSignature(float CD)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_STExtraPlayerController.BP_STExtraPlayerController_C.ReloadingCDStart__DelegateSignature");

	ABP_STExtraPlayerController_C_ReloadingCDStart__DelegateSignature_Params params;
	params.CD = CD;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

