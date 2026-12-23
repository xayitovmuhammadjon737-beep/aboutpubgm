#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                      
                           
class APickUp_BP_Pants_14_A_C : public APickUpWrapperActor
{
public:
	class UStaticMeshComponent* Bag_03_icon;                                                                      

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass PickUp_BP_Pants_14_A.PickUp_BP_Pants_14_A_C");
		return pStaticClass;
	}


	void UserConstructionScript();
};


}

