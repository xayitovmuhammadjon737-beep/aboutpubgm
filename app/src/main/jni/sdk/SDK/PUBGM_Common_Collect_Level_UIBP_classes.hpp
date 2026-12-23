#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                      
                           
class UCommon_Collect_Level_UIBP_C : public UUserWidget
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  
	class UWidgetAnimation* Ani_Levelup;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	class UButton* Button_Collect;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UCanvasPanel* CanvasPanel_Glow;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* Image_Level_BG;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class USizeBox* SizeBox_Level;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UTextBlock* TextNum;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	unsigned char UnknownData00[0x3];                                
	float x;                                                                            
	float y;                                                                            

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Common_Collect_Level_UIBP.Common_Collect_Level_UIBP_C");
		return pStaticClass;
	}


	void PreConstruct(bool* IsDesignTime);
	void ExecuteUbergraph_Common_Collect_Level_UIBP(int EntryPoint);
};


}

