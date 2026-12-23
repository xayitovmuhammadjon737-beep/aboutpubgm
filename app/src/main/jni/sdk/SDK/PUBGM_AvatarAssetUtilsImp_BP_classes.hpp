#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                          
                           
class UAvatarAssetUtilsImp_BP_C : public UAvatarAssetBPUtils
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass AvatarAssetUtilsImp_BP.AvatarAssetUtilsImp_BP_C");
		return pStaticClass;
	}

};


}

