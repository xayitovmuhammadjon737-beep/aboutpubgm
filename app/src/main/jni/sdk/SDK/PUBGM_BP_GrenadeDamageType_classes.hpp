#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                      
                           
class UBP_GrenadeDamageType_C : public UDamageType
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BP_GrenadeDamageType.BP_GrenadeDamageType_C");
		return pStaticClass;
	}

};


}

