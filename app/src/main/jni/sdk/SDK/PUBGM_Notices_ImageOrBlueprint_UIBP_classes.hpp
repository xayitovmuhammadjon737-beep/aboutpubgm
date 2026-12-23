#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                              
                           
class UNotices_ImageOrBlueprint_UIBP_C : public UUserWidget
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  
	class UWidgetAnimation* FadeIn;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	class UButton* Button_Close;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UButton* Button_Jump;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UCanvasPanel* CanvasPanel_Blueprint;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UCommon_BackgroundBlur_C* Common_BackgroundBlur;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UCommon_FaceSlap_UIBP_C* Common_FaceSlap_UIBP;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UCommon_UIPopupBG_C* Common_UIPopupBG;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* Image_Default;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* Image_Pure;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UWidgetSwitcher* WidgetSwitcher_2;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Notices_ImageOrBlueprint_UIBP.Notices_ImageOrBlueprint_UIBP_C");
		return pStaticClass;
	}


	void BndEvt__Button_Close_K2Node_ComponentBoundEvent_0_OnButtonClickedEvent__DelegateSignature();
	void ExecuteUbergraph_Notices_ImageOrBlueprint_UIBP(int EntryPoint);
};


}

