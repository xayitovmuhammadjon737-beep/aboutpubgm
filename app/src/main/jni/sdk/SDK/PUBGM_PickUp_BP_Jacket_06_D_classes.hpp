#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                        
                           
class APickUp_BP_Jacket_06_D_C : public APickUpWrapperActor
{
public:
	class UStaticMeshComponent* Bag_03_icon;                                                                      

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass PickUp_BP_Jacket_06_D.PickUp_BP_Jacket_06_D_C");
		return pStaticClass;
	}


	void UserConstructionScript();
};


}

