#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                            
                           
class UBattleItemHandle_BP_Jacket_06_D_C : public UBattleItemHandle_AvatarBP_C
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BattleItemHandle_BP_Jacket_06_D.BattleItemHandle_BP_Jacket_06_D_C");
		return pStaticClass;
	}

};


}

