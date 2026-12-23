#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                          
                           
class UCharacterAnimList_Base_C : public UUAECharacterAnimListComponent
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass CharacterAnimList_Base.CharacterAnimList_Base_C");
		return pStaticClass;
	}

};


}

