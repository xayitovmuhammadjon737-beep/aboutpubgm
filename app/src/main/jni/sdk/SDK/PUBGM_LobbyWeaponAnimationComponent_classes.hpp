#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                        
                           
class ULobbyWeaponAnimationComponent_C : public UActorComponent
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass LobbyWeaponAnimationComponent.LobbyWeaponAnimationComponent_C");
		return pStaticClass;
	}

};


}

