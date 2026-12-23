#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                                
                           
class ULobby_ProsExplained_Entry_Item_C : public UUserWidget
{
public:
	class UButton* Btn_ProsExplained;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UCanvasPanel* CanvasPanel_2;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UTextBlock* Text_Name;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Lobby_ProsExplained_Entry_Item.Lobby_ProsExplained_Entry_Item_C");
		return pStaticClass;
	}

};


}

