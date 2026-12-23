                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                             
                                                           

void UPetComponent_BP_C::SetSpawnPetPosZ()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.SetSpawnPetPosZ");

	UPetComponent_BP_C_SetSpawnPetPosZ_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                       
                                                                          
              
                                                            

void UPetComponent_BP_C::IsFPPMode(bool* Out)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.IsFPPMode");

	UPetComponent_BP_C_IsFPPMode_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (Out != nullptr)
		*Out = params.Out;
}


                                                                   
                                                                          
              
                                                                               

void UPetComponent_BP_C::GetPetOwnerPlayerPawn(class ABP_PlayerPawn_C** Out)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.GetPetOwnerPlayerPawn");

	UPetComponent_BP_C_GetPetOwnerPlayerPawn_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (Out != nullptr)
		*Out = params.Out;
}


                                                        
                                                                          
              
                                                                                     

void UPetComponent_BP_C::GetPetPawn(class ABasePetCharacter_BP_C** Out)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.GetPetPawn");

	UPetComponent_BP_C_GetPetPawn_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (Out != nullptr)
		*Out = params.Out;
}


                                                        
                                                           
              
                                                                                                                     
                                                                                   

void UPetComponent_BP_C::SetPetPawn(class ASTExtraPetCharacter* InPetPawn, class ASTExtraPetCharacter** Out)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.SetPetPawn");

	UPetComponent_BP_C_SetPetPawn_Params params;
	params.InPetPawn = InPetPawn;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (Out != nullptr)
		*Out = params.Out;
}


                                                                   
                                                           
              
                                                                                                                         
                                                                                    

void UPetComponent_BP_C::SetPetOwnerPlayerPawn(class ASTExtraBaseCharacter* InPlayerPawn, class ASTExtraBaseCharacter** Out)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.SetPetOwnerPlayerPawn");

	UPetComponent_BP_C_SetPetOwnerPlayerPawn_Params params;
	params.InPlayerPawn = InPlayerPawn;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (Out != nullptr)
		*Out = params.Out;
}


                                                              
                                                           

void UPetComponent_BP_C::ResetAttachTrans()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.ResetAttachTrans");

	UPetComponent_BP_C_ResetAttachTrans_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                              
                                                           
              
                                                                                 

void UPetComponent_BP_C::SpawnPetWithInfo(const struct FGameModePlayerPetInfo& Info)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.SpawnPetWithInfo");

	UPetComponent_BP_C_SpawnPetWithInfo_Params params;
	params.Info = Info;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                      
                                      
              
                                                                                                      

void UPetComponent_BP_C::SpawnPet(class UClass* PetClass)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.SpawnPet");

	UPetComponent_BP_C_SpawnPet_Params params;
	params.PetClass = PetClass;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                       
                                      

void UPetComponent_BP_C::RemovePet()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.RemovePet");

	UPetComponent_BP_C_RemovePet_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                               
                                              
              
                                                                                                
                                                                                                                                 

void UPetComponent_BP_C::PlayerStateChange(EPawnState State, TEnumAsByte<enum EPawnStateChangeType> ChangeType)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.PlayerStateChange");

	UPetComponent_BP_C_PlayerStateChange_Params params;
	params.State = State;
	params.ChangeType = ChangeType;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                    
                                      
              
                                                                                    

void UPetComponent_BP_C::OnOwnerPlayerPossessed(const struct FGameModePlayerPetInfo& PetInfo)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.OnOwnerPlayerPossessed");

	UPetComponent_BP_C_OnOwnerPlayerPossessed_Params params;
	params.PetInfo = PetInfo;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                    
                                      

void UPetComponent_BP_C::OnOwnerDetachedVehicle()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.OnOwnerDetachedVehicle");

	UPetComponent_BP_C_OnOwnerDetachedVehicle_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                           
                                                     

void UPetComponent_BP_C::OnRep_PetPawn()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.OnRep_PetPawn");

	UPetComponent_BP_C_OnRep_PetPawn_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                      
                                                     

void UPetComponent_BP_C::OnRep_PetOwnerPlayerPawn()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.OnRep_PetOwnerPlayerPawn");

	UPetComponent_BP_C_OnRep_PetOwnerPlayerPawn_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                           
                                                     

void UPetComponent_BP_C::OnRep_PetInfo()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.OnRep_PetInfo");

	UPetComponent_BP_C_OnRep_PetInfo_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                 
                                               
              
                                                                                                                          

void UPetComponent_BP_C::DoChangePetWithInfo(struct FGameModePlayerPetInfo* InPetInfo)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.DoChangePetWithInfo");

	UPetComponent_BP_C_DoChangePetWithInfo_Params params;
	params.InPetInfo = InPetInfo;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                     
                                      
              
                                                                                                

void UPetComponent_BP_C::OnPlayerStateEnterEvent(EPawnState State)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.OnPlayerStateEnterEvent");

	UPetComponent_BP_C_OnPlayerStateEnterEvent_Params params;
	params.State = State;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                     
                                      
              
                                                                                                

void UPetComponent_BP_C::OnPlayerStateLeaveEvent(EPawnState State)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.OnPlayerStateLeaveEvent");

	UPetComponent_BP_C_OnPlayerStateLeaveEvent_Params params;
	params.State = State;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                              
                
              
                                                                                              

void UPetComponent_BP_C::ExecuteUbergraph_PetComponent_BP(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.ExecuteUbergraph_PetComponent_BP");

	UPetComponent_BP_C_ExecuteUbergraph_PetComponent_BP_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                             
                                                        

void UPetComponent_BP_C::OnRepPetInfo__DelegateSignature()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.OnRepPetInfo__DelegateSignature");

	UPetComponent_BP_C_OnRepPetInfo__DelegateSignature_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                   
                                                        

void UPetComponent_BP_C::OnRepPetPawnCalled__DelegateSignature()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetComponent_BP.PetComponent_BP_C.OnRepPetPawnCalled__DelegateSignature");

	UPetComponent_BP_C_OnRepPetPawnCalled__DelegateSignature_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

