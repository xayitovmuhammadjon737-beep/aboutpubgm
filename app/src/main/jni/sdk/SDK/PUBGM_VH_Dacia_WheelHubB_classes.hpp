#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                  
                           
class UVH_Dacia_WheelHubB_C : public USTExtraVehicleWheel
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass VH_Dacia_WheelHubB.VH_Dacia_WheelHubB_C");
		return pStaticClass;
	}

};


}

