#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                    
                           
class UVH_Dacia_WheelFront_C : public USTExtraVehicleWheel
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass VH_Dacia_WheelFront.VH_Dacia_WheelFront_C");
		return pStaticClass;
	}

};


}

