#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                  
                           
class UVehicleAvatarHandleBase_BP_C : public UBackpackVehicleAvatarHandle
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass VehicleAvatarHandleBase_BP.VehicleAvatarHandleBase_BP_C");
		return pStaticClass;
	}

};


}

