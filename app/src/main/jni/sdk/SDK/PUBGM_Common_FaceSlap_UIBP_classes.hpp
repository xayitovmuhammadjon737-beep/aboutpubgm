#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                            
                           
class UCommon_FaceSlap_UIBP_C : public UUserWidget
{
public:
	class UTextBlock* TextBlock_1;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Common_FaceSlap_UIBP.Common_FaceSlap_UIBP_C");
		return pStaticClass;
	}

};


}

