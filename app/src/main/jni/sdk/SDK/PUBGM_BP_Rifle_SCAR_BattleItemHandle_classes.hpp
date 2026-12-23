#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                          
                           
class UBP_Rifle_SCAR_BattleItemHandle_C : public UBattleItemHandle_MainWeapon_C
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BP_Rifle_SCAR_BattleItemHandle.BP_Rifle_SCAR_BattleItemHandle_C");
		return pStaticClass;
	}

};


}

