                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                                               
                                           
              
                                                                                

void ABP_GameState_MainCity_C::MulticastRPC_SwitchDS(uint64_t MulticastRPC_SwitchDS_param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_GameState_MainCity.BP_GameState_MainCity_C.MulticastRPC_SwitchDS");

	ABP_GameState_MainCity_C_MulticastRPC_SwitchDS_Params params;
	params.MulticastRPC_SwitchDS_param1 = MulticastRPC_SwitchDS_param1;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                              
                                           
              
                                                                          
                                                                                     
                                                                            

void ABP_GameState_MainCity_C::MultiCast_GenericRPC(int MultiCast_GenericRPC_param1, class UObject* MultiCast_GenericRPC_param2, TArray<unsigned char> MultiCast_GenericRPC_param3)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_GameState_MainCity.BP_GameState_MainCity_C.MultiCast_GenericRPC");

	ABP_GameState_MainCity_C_MultiCast_GenericRPC_Params params;
	params.MultiCast_GenericRPC_param1 = MultiCast_GenericRPC_param1;
	params.MultiCast_GenericRPC_param2 = MultiCast_GenericRPC_param2;
	params.MultiCast_GenericRPC_param3 = MultiCast_GenericRPC_param3;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                            
                                           

void ABP_GameState_MainCity_C::__FeatureRPC_ReviveState_MulticastRevivalTimeEnd__()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_GameState_MainCity.BP_GameState_MainCity_C.#[FeatureRPC(ReviveState.MulticastRevivalTimeEnd)]");

	ABP_GameState_MainCity_C___FeatureRPC_ReviveState_MulticastRevivalTimeEnd___Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                              
                                           
              
                                                       
                                                                                                                          
                                                       
                                                       
                                                                                                                            

void ABP_GameState_MainCity_C::__FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime__(const struct FString& StrProperty_5, int __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___param2, const struct FString& StrProperty_6, const struct FString& StrProperty_7, float __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___param5)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_GameState_MainCity.BP_GameState_MainCity_C.#[FeatureRPC(GameStateTipsFeature.MulticastRPC_ShowLuaTipsWithTime)]");

	ABP_GameState_MainCity_C___FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___Params params;
	params.StrProperty_5 = StrProperty_5;
	params.__FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___param2 = __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___param2;
	params.StrProperty_6 = StrProperty_6;
	params.StrProperty_7 = StrProperty_7;
	params.__FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___param5 = __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___param5;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                      
                                           
              
                                                       
                                                                                                                  
                                                       
                                                       

void ABP_GameState_MainCity_C::__FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTips__(const struct FString& StrProperty_2, int __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTips___param2, const struct FString& StrProperty_3, const struct FString& StrProperty_4)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_GameState_MainCity.BP_GameState_MainCity_C.#[FeatureRPC(GameStateTipsFeature.MulticastRPC_ShowLuaTips)]");

	ABP_GameState_MainCity_C___FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTips___Params params;
	params.StrProperty_2 = StrProperty_2;
	params.__FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTips___param2 = __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTips___param2;
	params.StrProperty_3 = StrProperty_3;
	params.StrProperty_4 = StrProperty_4;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                            
                                           
              
                                                       
                                                                                                                        
                                                                                                                          

void ABP_GameState_MainCity_C::__FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips__(const struct FString& StrProperty_1, int __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___param2, TArray<unsigned char> __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___param3)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_GameState_MainCity.BP_GameState_MainCity_C.#[FeatureRPC(GameStateTipsFeature.MulticastRPC_ShowCustomLuaTips)]");

	ABP_GameState_MainCity_C___FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___Params params;
	params.StrProperty_1 = StrProperty_1;
	params.__FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___param2 = __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___param2;
	params.__FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___param3 = __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___param3;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                                           
                                           
              
                                                                                                                                       
                                                                                                                                         

void ABP_GameState_MainCity_C::__FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua__(const struct FFatalDamageParameterCompress& __FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___param1, TArray<unsigned char> __FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___param2)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_GameState_MainCity.BP_GameState_MainCity_C.#[FeatureRPC(FatalDamageFeature.MulticastRPC_BroadcastFatalDamageToClientForLua)]");

	ABP_GameState_MainCity_C___FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___Params params;
	params.__FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___param1 = __FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___param1;
	params.__FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___param2 = __FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___param2;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                
                                                     

void ABP_GameState_MainCity_C::UserConstructionScript()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function BP_GameState_MainCity.BP_GameState_MainCity_C.UserConstructionScript");

	ABP_GameState_MainCity_C_UserConstructionScript_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

