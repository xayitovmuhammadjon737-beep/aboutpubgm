#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                        
                           
class ABP_GameState_MainCity_C : public AMainCityGameState
{
public:
	class USceneComponent* DefaultSceneRoot;                                                                      
	class ULevelDynamicComponent* LevelDynamic;                                                                      

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BP_GameState_MainCity.BP_GameState_MainCity_C");
		return pStaticClass;
	}


	void MulticastRPC_SwitchDS(uint64_t MulticastRPC_SwitchDS_param1);
	void MultiCast_GenericRPC(int MultiCast_GenericRPC_param1, class UObject* MultiCast_GenericRPC_param2, TArray<unsigned char> MultiCast_GenericRPC_param3);
	void __FeatureRPC_ReviveState_MulticastRevivalTimeEnd__();
	void __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime__(const struct FString& StrProperty_5, int __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___param2, const struct FString& StrProperty_6, const struct FString& StrProperty_7, float __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTipsWithTime___param5);
	void __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTips__(const struct FString& StrProperty_2, int __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowLuaTips___param2, const struct FString& StrProperty_3, const struct FString& StrProperty_4);
	void __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips__(const struct FString& StrProperty_1, int __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___param2, TArray<unsigned char> __FeatureRPC_GameStateTipsFeature_MulticastRPC_ShowCustomLuaTips___param3);
	void __FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua__(const struct FFatalDamageParameterCompress& __FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___param1, TArray<unsigned char> __FeatureRPC_FatalDamageFeature_MulticastRPC_BroadcastFatalDamageToClientForLua___param2);
	void UserConstructionScript();
};


}

