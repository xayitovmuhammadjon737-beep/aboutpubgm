#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                            
                           
class UVehicleAvatarHandle_BP_VH_Dacia_C : public UVehicleAvatarHandleBase_BP_C
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass VehicleAvatarHandle_BP_VH_Dacia.VehicleAvatarHandle_BP_VH_Dacia_C");
		return pStaticClass;
	}

};


}

