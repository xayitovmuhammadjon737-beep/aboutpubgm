#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                            
                           
class UBP_NightVisionComponent_C : public UNightVisionComponent
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BP_NightVisionComponent.BP_NightVisionComponent_C");
		return pStaticClass;
	}

};


}

