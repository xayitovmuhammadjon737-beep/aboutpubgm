#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                              
                           
class UCharacterFollowComponent_C : public USTCharacterFollowComponent
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass CharacterFollowComponent.CharacterFollowComponent_C");
		return pStaticClass;
	}

};


}

