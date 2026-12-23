#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                        
                           
class UModelDownload_UIBP_C : public UUserWidget
{
public:
	class UCanvasPanel* Panel_Download;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass ModelDownload_UIBP.ModelDownload_UIBP_C");
		return pStaticClass;
	}

};


}

