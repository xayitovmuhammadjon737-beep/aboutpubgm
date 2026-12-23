#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                                      
                           
class UIntimacyItemChildItem_Glow06_UIBP_C : public UUserWidget
{
public:
	class UWidgetAnimation* Time1;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	class UWidgetAnimation* Anim_in;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass IntimacyItemChildItem_Glow06_UIBP.IntimacyItemChildItem_Glow06_UIBP_C");
		return pStaticClass;
	}

};


}

