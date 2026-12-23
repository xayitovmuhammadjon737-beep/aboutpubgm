#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                      
                           
class UScreenMarkManager_BP_C : public UScreenMarkManager
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass ScreenMarkManager_BP.ScreenMarkManager_BP_C");
		return pStaticClass;
	}

};


}

