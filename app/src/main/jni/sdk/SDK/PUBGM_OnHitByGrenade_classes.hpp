#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                          
                           
class UOnHitByGrenade_C : public UInterface
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass OnHitByGrenade.OnHitByGrenade_C");
		return pStaticClass;
	}


	void OnHitByCake();
};


}

