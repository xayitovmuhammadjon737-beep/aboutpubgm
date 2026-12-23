#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                        
                           
class UCharFollowExComponent_C : public USTCharFollowExComponent
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass CharFollowExComponent.CharFollowExComponent_C");
		return pStaticClass;
	}

};


}

