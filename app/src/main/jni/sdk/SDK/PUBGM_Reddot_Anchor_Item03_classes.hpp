#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                            
                           
class UReddot_Anchor_Item03_C : public ULuaUserWidget
{
public:
	class UWidgetAnimation* Breathing;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	int PosTemplate;                                                                                               

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Reddot_Anchor_Item03.Reddot_Anchor_Item03_C");
		return pStaticClass;
	}

};


}

