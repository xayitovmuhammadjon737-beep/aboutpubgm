#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                            
                           
class UBP_VehicleMusic_C : public UVehicleMusicComponent
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BP_VehicleMusic.BP_VehicleMusic_C");
		return pStaticClass;
	}

};


}

