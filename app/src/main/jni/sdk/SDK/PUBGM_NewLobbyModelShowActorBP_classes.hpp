#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                              
                           
class ANewLobbyModelShowActorBP_C : public ALuaActor
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  
	class UStaticMeshComponent* Sphere;                                                                      
	class UCapsuleComponent* Capsule;                                                                      
	class USceneComponent* Scene;                                                                      
	class USceneComponent* DefaultSceneRoot;                                                                      

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass NewLobbyModelShowActorBP.NewLobbyModelShowActorBP_C");
		return pStaticClass;
	}


	void UserConstructionScript();
	void ReceiveTick(float* DeltaSeconds);
	void ExecuteUbergraph_NewLobbyModelShowActorBP(int EntryPoint);
};


}

