#pragma once

                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
            
                                                           

                                                                               
struct ABP_GameState_MainCity_C_MulticastRPC_SwitchDS_Params
{
	uint64_t MulticastRPC_SwitchDS_param1;                                           
};

                                                                              
struct ABP_GameState_MainCity_C_MultiCast_GenericRPC_Params
{
	int MultiCast_GenericRPC_param1;                                           
	class UObject* MultiCast_GenericRPC_param2;                                           
	TArray<unsigned char> MultiCast_GenericRPC_param3;                           
};

                                                                                                            
struct ABP_GameState_MainCity_C___FeatureRPC_ReviveState_MulticastRevivalTimeEnd___Params
{
};

                                                                                                                              
struct ABP_GameState_MainCity_C___FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___Params
{
	struct FString StrProperty_5;                           
	int __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___param2;                                           
	struct FString StrProperty_6;                           
	struct FString StrProperty_7;                           
	float __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___param5;                                           
};

                                                                                                                      
struct ABP_GameState_MainCity_C___FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTips___Params
{
	struct FString StrProperty_2;                           
	int __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTips___param2;                                           
	struct FString StrProperty_3;                           
	struct FString StrProperty_4;                           
};

                                                                                                                            
struct ABP_GameState_MainCity_C___FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___Params
{
	struct FString StrProperty_1;                           
	int __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___param2;                                           
	TArray<unsigned char> __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___param3;                           
};

                                                                                                                                           
struct ABP_GameState_MainCity_C___FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___Params
{
	struct FFatalDamageParameterCompress __FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___param1;          
	TArray<unsigned char> __FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___param2;                           
};

                                                                                
struct ABP_GameState_MainCity_C_UserConstructionScript_Params
{
};

}

