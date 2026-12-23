#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                
                           
class UPlayerEventForPet_C : public UInterface
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass PlayerEventForPet.PlayerEventForPet_C");
		return pStaticClass;
	}


	void PlayerStateChange(EPawnState State, TEnumAsByte<enum EPawnStateChangeType> ChangeType);
};


}

