#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                            
                           
class ULobby_Home_Item_UIBP_C : public UUserWidget
{
public:
	class UWidgetAnimation* FadeIn;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	class UButton* Button_Entry;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UCanvasPanel* CanvasPanel_Reddot;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UCanvasPanel* CanvasPanel_Reddot_Parent;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* Image_Character;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* Image_red_dot_bg;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* Image_Reddot;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UTextBlock* TextBlock_Title;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Lobby_Home_Item_UIBP.Lobby_Home_Item_UIBP_C");
		return pStaticClass;
	}

};


}

