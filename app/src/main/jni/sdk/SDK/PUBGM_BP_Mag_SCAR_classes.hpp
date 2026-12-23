#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                    
                           
class UBP_Mag_SCAR_C : public UBattleItemHandle_WeapAttachment_C
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BP_Mag_SCAR.BP_Mag_SCAR_C");
		return pStaticClass;
	}

};


}

