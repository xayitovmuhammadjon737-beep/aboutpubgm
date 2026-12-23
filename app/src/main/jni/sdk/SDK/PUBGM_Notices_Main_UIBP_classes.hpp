#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                      
                           
class UNotices_Main_UIBP_C : public UUserWidget
{
public:
	class UCanvasPanel* CanvasPanel_Content;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Notices_Main_UIBP.Notices_Main_UIBP_C");
		return pStaticClass;
	}

};


}

