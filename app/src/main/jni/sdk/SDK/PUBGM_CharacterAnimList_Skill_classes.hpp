#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                            
                           
class UCharacterAnimList_Skill_C : public UUAECharacterAnimListComponent
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass CharacterAnimList_Skill.CharacterAnimList_Skill_C");
		return pStaticClass;
	}

};


}

