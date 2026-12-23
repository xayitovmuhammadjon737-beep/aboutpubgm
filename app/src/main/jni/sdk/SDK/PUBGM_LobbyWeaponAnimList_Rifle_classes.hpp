#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                
                           
class ULobbyWeaponAnimList_Rifle_C : public UAELobbyCharAnimListComp
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass LobbyWeaponAnimList_Rifle.LobbyWeaponAnimList_Rifle_C");
		return pStaticClass;
	}

};


}

