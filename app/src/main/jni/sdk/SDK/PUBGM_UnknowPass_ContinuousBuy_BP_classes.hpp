#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                          
                           
class UUnknowPass_ContinuousBuy_BP_C : public ULuaUserWidget
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  
	class UImage* Image_Default;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UCanvasPanel* Root;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass UnknowPass_ContinuousBuy_BP.UnknowPass_ContinuousBuy_BP_C");
		return pStaticClass;
	}


	void GetSeasonId(int InSeasonId);
	void SetTypeData(int SeasonID, int Level, bool isElite, int Online, int Value, int PassType);
	void HideFX();
	void SetEliteImage(int SeasonID, int Level, int Value, bool isElite);
	void SetData(int SeasonID, int Level, bool isElite, int Online, int Value);
	void Construct();
	void ExecuteUbergraph_UnknowPass_ContinuousBuy_BP(int EntryPoint);
};


}

