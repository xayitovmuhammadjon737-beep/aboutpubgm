#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                  
                           
class UVH_Dacia_WheelBack_C : public USTExtraVehicleWheel
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass VH_Dacia_WheelBack.VH_Dacia_WheelBack_C");
		return pStaticClass;
	}

};


}

