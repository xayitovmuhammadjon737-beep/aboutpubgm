#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                                    
                           
class UBattleItemHandle_BP_Hair_OPTest01_A_C : public UBattleItemHandle_AvatarBP_C
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BattleItemHandle_BP_Hair_OPTest01_A.BattleItemHandle_BP_Hair_OPTest01_A_C");
		return pStaticClass;
	}

};


}

