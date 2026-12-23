#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                    
                           
class UBattleItemHandle_BP_Head_07_C : public UBattleItemHandle_HeadBP_C
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BattleItemHandle_BP_Head_07.BattleItemHandle_BP_Head_07_C");
		return pStaticClass;
	}

};


}

