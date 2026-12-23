                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                                                      
                                                     

void ANewLobbyModelShowActorBP_C::UserConstructionScript()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function NewLobbyModelShowActorBP.NewLobbyModelShowActorBP_C.UserConstructionScript");

	ANewLobbyModelShowActorBP_C_UserConstructionScript_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                           
                                  
              
                                                                                                   

void ANewLobbyModelShowActorBP_C::ReceiveTick(float* DeltaSeconds)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function NewLobbyModelShowActorBP.NewLobbyModelShowActorBP_C.ReceiveTick");

	ANewLobbyModelShowActorBP_C_ReceiveTick_Params params;
	params.DeltaSeconds = DeltaSeconds;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                         
     
              
                                                                                              

void ANewLobbyModelShowActorBP_C::ExecuteUbergraph_NewLobbyModelShowActorBP(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function NewLobbyModelShowActorBP.NewLobbyModelShowActorBP_C.ExecuteUbergraph_NewLobbyModelShowActorBP");

	ANewLobbyModelShowActorBP_C_ExecuteUbergraph_NewLobbyModelShowActorBP_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

