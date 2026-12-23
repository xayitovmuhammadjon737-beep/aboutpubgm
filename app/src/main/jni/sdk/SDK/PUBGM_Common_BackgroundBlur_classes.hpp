#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                              
                           
class UCommon_BackgroundBlur_C : public UUAEUserWidget
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  
	class UBackgroundBlur* BlurComponent;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	float Component;                                                                            

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Common_BackgroundBlur.Common_BackgroundBlur_C");
		return pStaticClass;
	}


	void PreConstruct(bool* IsDesignTime);
	void Construct();
	void ExecuteUbergraph_Common_BackgroundBlur(int EntryPoint);
};


}

