                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                                
                                     
              
                                                                                                                     
                                                                                                            

void UPetSpecifiedAnim_C::ReceiveExecuteAI(class AAIController** OwnerController, class APawn** ControlledPawn)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetSpecifiedAnim.PetSpecifiedAnim_C.ReceiveExecuteAI");

	UPetSpecifiedAnim_C_ReceiveExecuteAI_Params params;
	params.OwnerController = OwnerController;
	params.ControlledPawn = ControlledPawn;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                 
                
              
                                                                                              

void UPetSpecifiedAnim_C::ExecuteUbergraph_PetSpecifiedAnim(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function PetSpecifiedAnim.PetSpecifiedAnim_C.ExecuteUbergraph_PetSpecifiedAnim");

	UPetSpecifiedAnim_C_ExecuteUbergraph_PetSpecifiedAnim_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

