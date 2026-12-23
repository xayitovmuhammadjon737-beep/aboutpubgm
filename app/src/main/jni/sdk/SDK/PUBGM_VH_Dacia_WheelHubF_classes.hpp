#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                  
                           
class UVH_Dacia_WheelHubF_C : public USTExtraVehicleWheel
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass VH_Dacia_WheelHubF.VH_Dacia_WheelHubF_C");
		return pStaticClass;
	}

};


}

