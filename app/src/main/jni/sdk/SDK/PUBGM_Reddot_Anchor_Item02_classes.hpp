#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                            
                           
class UReddot_Anchor_Item02_C : public ULuaUserWidget
{
public:
	class UWidgetAnimation* Breathing;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	class UTextBlock* TextBlock_Num;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	int PosTemplate;                                                                                               

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Reddot_Anchor_Item02.Reddot_Anchor_Item02_C");
		return pStaticClass;
	}

};


}

