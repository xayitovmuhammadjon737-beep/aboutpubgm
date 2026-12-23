#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                          
                           
class UBattleItemHandle_BP_Shoes_00_C_C : public UBattleItemHandle_AvatarBP_C
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BattleItemHandle_BP_Shoes_00_C.BattleItemHandle_BP_Shoes_00_C_C");
		return pStaticClass;
	}

};


}

