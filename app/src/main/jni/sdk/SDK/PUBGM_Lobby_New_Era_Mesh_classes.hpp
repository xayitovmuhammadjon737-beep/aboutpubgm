#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                  
                           
class ALobby_New_Era_Mesh_C : public ALevelScriptActor
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass Lobby_New_Era_Mesh.Lobby_New_Era_Mesh_C");
		return pStaticClass;
	}

};


}

