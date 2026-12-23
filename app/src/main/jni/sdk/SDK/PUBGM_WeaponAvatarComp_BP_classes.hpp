#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                    
                           
class UWeaponAvatarComp_BP_C : public UWeaponAvatarComponent
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass WeaponAvatarComp_BP.WeaponAvatarComp_BP_C");
		return pStaticClass;
	}

};


}

