#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                          
                           
class UBattleItemHandle_BP_Pants_14_A_C : public UBattleItemHandle_AvatarBP_C
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BattleItemHandle_BP_Pants_14_A.BattleItemHandle_BP_Pants_14_A_C");
		return pStaticClass;
	}

};


}

