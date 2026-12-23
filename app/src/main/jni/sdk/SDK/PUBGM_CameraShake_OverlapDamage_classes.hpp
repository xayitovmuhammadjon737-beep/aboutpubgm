#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                
                           
class UCameraShake_OverlapDamage_C : public UCameraShake
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass CameraShake_OverlapDamage.CameraShake_OverlapDamage_C");
		return pStaticClass;
	}

};


}

