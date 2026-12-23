#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                      
                           
class APickUp_BP_Shoes_02_C_C : public APickUpWrapperActor
{
public:
	class UStaticMeshComponent* ST_ShortShoes_Pickup;                                                                      

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass PickUp_BP_Shoes_02_C.PickUp_BP_Shoes_02_C_C");
		return pStaticClass;
	}


	void UserConstructionScript();
};


}

