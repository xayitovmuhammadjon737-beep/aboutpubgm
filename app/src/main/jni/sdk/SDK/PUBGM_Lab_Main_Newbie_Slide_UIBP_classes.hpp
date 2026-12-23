#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                        
                           
class ULab_Main_Newbie_Slide_UIBP_C : public UUserWidget
{
public:
	class UWidgetAnimation* Slide;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	class UButton* Button_Skip;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Lab_Main_Newbie_Slide_UIBP.Lab_Main_Newbie_Slide_UIBP_C");
		return pStaticClass;
	}

};


}

