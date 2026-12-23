#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                    
                           
class ABP_Rifle_SCAR_10000_C : public ABP_LobbyWeapon_C
{
public:
	class ULobbyWeaponAnimList_Rifle_C* LobbyWeaponAnimList_Rifle;                                                                      

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BP_Rifle_SCAR_10001.BP_Rifle_SCAR_10000_C");
		return pStaticClass;
	}


	void UserConstructionScript();
};


}

