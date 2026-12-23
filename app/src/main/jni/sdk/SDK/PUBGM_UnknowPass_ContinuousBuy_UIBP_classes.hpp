#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                              
                           
class UUnknowPass_ContinuousBuy_UIBP_C : public UUAEUserWidget
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  
	class UButton* Button_Item;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UCanvasPanel* Canvas_Root;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* Image_Icon;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	int HighestLevel;                                                                                                   
	int thisSeasonId;                                                                                                   

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass UnknowPass_ContinuousBuy_UIBP.UnknowPass_ContinuousBuy_UIBP_C");
		return pStaticClass;
	}


	void GetSeasonId(int InSeasonId);
	void SetTypeData(int SeasonID, int Level, bool isElite, int Online, int Value, int PassType);
	void HideFX();
	void SetEliteImage(int SeasonID, int Level, int Value, bool isElite);
	void SetData(int SeasonID, int Level, bool isElite, int Online, int Value, bool NewParam);
	void Construct();
	void ExecuteUbergraph_UnknowPass_ContinuousBuy_UIBP(int EntryPoint);
};


}

