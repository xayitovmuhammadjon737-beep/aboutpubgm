                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                                  
                                              
              
                                                                                                           

void ALobby_Main_int_C::RegistPersistLevelObjs(class UFrontendUtils* Utils)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.RegistPersistLevelObjs");

	ALobby_Main_int_C_RegistPersistLevelObjs_Params params;
	params.Utils = Utils;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                               
                   
              
                                                              

void ALobby_Main_int_C::InpActEvt_N_K2Node_InputKeyEvent_12(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.InpActEvt_N_K2Node_InputKeyEvent_12");

	ALobby_Main_int_C_InpActEvt_N_K2Node_InputKeyEvent_12_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                               
                   
              
                                                              

void ALobby_Main_int_C::InpActEvt_B_K2Node_InputKeyEvent_11(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.InpActEvt_B_K2Node_InputKeyEvent_11");

	ALobby_Main_int_C_InpActEvt_B_K2Node_InputKeyEvent_11_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                          
                   
              
                                                              

void ALobby_Main_int_C::InpActEvt_Android_Back_K2Node_InputKeyEvent_10(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.InpActEvt_Android_Back_K2Node_InputKeyEvent_10");

	ALobby_Main_int_C_InpActEvt_Android_Back_K2Node_InputKeyEvent_10_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                      
                   
              
                                                              

void ALobby_Main_int_C::InpActEvt_BackSpace_K2Node_InputKeyEvent_9(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.InpActEvt_BackSpace_K2Node_InputKeyEvent_9");

	ALobby_Main_int_C_InpActEvt_BackSpace_K2Node_InputKeyEvent_9_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                              
                   
              
                                                              

void ALobby_Main_int_C::InpActEvt_E_K2Node_InputKeyEvent_8(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.InpActEvt_E_K2Node_InputKeyEvent_8");

	ALobby_Main_int_C_InpActEvt_E_K2Node_InputKeyEvent_8_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                              
                   
              
                                                              

void ALobby_Main_int_C::InpActEvt_G_K2Node_InputKeyEvent_7(const struct FKey& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.InpActEvt_G_K2Node_InputKeyEvent_7");

	ALobby_Main_int_C_InpActEvt_G_K2Node_InputKeyEvent_7_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                    
                   
              
                                                                                       

void ALobby_Main_int_C::InpAxisKeyEvt_RotationRate_K2Node_InputVectorAxisEvent_1(const struct FVector& AxisValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.InpAxisKeyEvt_RotationRate_K2Node_InputVectorAxisEvent_1");

	ALobby_Main_int_C_InpAxisKeyEvt_RotationRate_K2Node_InputVectorAxisEvent_1_Params params;
	params.AxisValue = AxisValue;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                       
                                  
              
                                                                                                   

void ALobby_Main_int_C::ReceiveTick(float* DeltaSeconds)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.ReceiveTick");

	ALobby_Main_int_C_ReceiveTick_Params params;
	params.DeltaSeconds = DeltaSeconds;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                            
                                     

void ALobby_Main_int_C::ReceiveBeginPlay()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.ReceiveBeginPlay");

	ALobby_Main_int_C_ReceiveBeginPlay_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                                  
              
                                                                                                                               

void ALobby_Main_int_C::ReceiveEndPlay(TEnumAsByte<enum EEndPlayReason>* EndPlayReason)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.ReceiveEndPlay");

	ALobby_Main_int_C_ReceiveEndPlay_Params params;
	params.EndPlayReason = EndPlayReason;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                             
                                      
              
                                                                                               
                                                                                               

void ALobby_Main_int_C::OnViewportChanged(const struct FVector2D& OldViewportSize, const struct FVector2D& NewViewportSize)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.OnViewportChanged");

	ALobby_Main_int_C_OnViewportChanged_Params params;
	params.OldViewportSize = OldViewportSize;
	params.NewViewportSize = NewViewportSize;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                           
                
              
                                                                                              

void ALobby_Main_int_C::ExecuteUbergraph_Lobby_Main_int(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.ExecuteUbergraph_Lobby_Main_int");

	ALobby_Main_int_C_ExecuteUbergraph_Lobby_Main_int_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                 
                                                        
              
                                                                                                                  

void ALobby_Main_int_C::Dispatcher_OpenBox__DelegateSignature(class ASkeletalMeshActor* NewParam)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Main_int.Lobby_Main_int_C.Dispatcher_OpenBox__DelegateSignature");

	ALobby_Main_int_C_Dispatcher_OpenBox__DelegateSignature_Params params;
	params.NewParam = NewParam;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

