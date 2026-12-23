#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                              
                           
class UMotionItem_BP_C : public UUserWidget
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  
	class UImage* Image_BlackBg;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* Image_Icon;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass MotionItem_BP.MotionItem_BP_C");
		return pStaticClass;
	}


	void Construct();
	void ExecuteUbergraph_MotionItem_BP(int EntryPoint);
};


}

