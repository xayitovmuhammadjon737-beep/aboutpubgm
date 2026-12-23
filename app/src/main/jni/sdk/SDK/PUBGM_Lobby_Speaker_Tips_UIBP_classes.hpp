#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                  
                           
class ULobby_Speaker_Tips_UIBP_C : public UUserWidget
{
public:
	class UWidgetAnimation* Anim_Enter;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	class UButton* Button_OpenChat;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UUTRichTextBlock* chat_content;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UCommon_Avatar_BP_C* Common_Avatar_BP;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UTextBlock* sender_name;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UUnknowPass_ContinuousBuy_BP_C* UnknowPass_ContinuousBuy_BP_1;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Lobby_Speaker_Tips_UIBP.Lobby_Speaker_Tips_UIBP_C");
		return pStaticClass;
	}

};


}

