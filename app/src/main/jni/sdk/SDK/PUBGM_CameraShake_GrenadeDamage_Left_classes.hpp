#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                          
                           
class UCameraShake_GrenadeDamage_Left_C : public UCameraShake
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass CameraShake_GrenadeDamage_Left.CameraShake_GrenadeDamage_Left_C");
		return pStaticClass;
	}

};


}

