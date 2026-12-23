#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                        
                           
class UBP_LevelSequenceCameraMask_C : public UUserWidget
{
public:
	class UWidgetAnimation* FadeOut;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	class UCanvasPanel* CanvasPanel_1;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* Image_1;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass BP_LevelSequenceCameraMask.BP_LevelSequenceCameraMask_C");
		return pStaticClass;
	}

};


}

