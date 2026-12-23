#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                        
                           
class UDynamicOptimizeCharacterComps_C : public UDynamicOptimizeActorComponents
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass DynamicOptimizeCharacterComps.DynamicOptimizeCharacterComps_C");
		return pStaticClass;
	}

};


}

