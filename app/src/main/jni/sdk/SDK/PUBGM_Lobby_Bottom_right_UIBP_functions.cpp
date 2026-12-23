                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                                           
                                                           
              
                                                               
                                                               
                                                                

void ULobby_Bottom_Right_UIBP_C::CheckAdaption(bool* bAdapt, float* Width, float* Height)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Bottom_right_UIBP.Lobby_Bottom_Right_UIBP_C.CheckAdaption");

	ULobby_Bottom_Right_UIBP_C_CheckAdaption_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (bAdapt != nullptr)
		*bAdapt = params.bAdapt;
	if (Width != nullptr)
		*Width = params.Width;
	if (Height != nullptr)
		*Height = params.Height;
}


                                                                                 
                                                                        
              
                                                                                           
                                                                                            
                                                                    
                                                                     

void ULobby_Bottom_Right_UIBP_C::GetAdaptWidthHeight(float Width, float Height, float* adaptWidth, float* adaptHeight)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Bottom_right_UIBP.Lobby_Bottom_Right_UIBP_C.GetAdaptWidthHeight");

	ULobby_Bottom_Right_UIBP_C_GetAdaptWidthHeight_Params params;
	params.Width = Width;
	params.Height = Height;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (adaptWidth != nullptr)
		*adaptWidth = params.adaptWidth;
	if (adaptHeight != nullptr)
		*adaptHeight = params.adaptHeight;
}


                                                                  
                                                     
              
                                                                                           
                                                                                                  

void ULobby_Bottom_Right_UIBP_C::Tick(struct FGeometry* MyGeometry, float* InDeltaTime)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Bottom_right_UIBP.Lobby_Bottom_Right_UIBP_C.Tick");

	ULobby_Bottom_Right_UIBP_C_Tick_Params params;
	params.MyGeometry = MyGeometry;
	params.InDeltaTime = InDeltaTime;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                       
                                                     

void ULobby_Bottom_Right_UIBP_C::Construct()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Bottom_right_UIBP.Lobby_Bottom_Right_UIBP_C.Construct");

	ULobby_Bottom_Right_UIBP_C_Construct_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                      
                
              
                                                                                              

void ULobby_Bottom_Right_UIBP_C::ExecuteUbergraph_Lobby_Bottom_Right_UIBP(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Lobby_Bottom_right_UIBP.Lobby_Bottom_Right_UIBP_C.ExecuteUbergraph_Lobby_Bottom_Right_UIBP");

	ULobby_Bottom_Right_UIBP_C_ExecuteUbergraph_Lobby_Bottom_Right_UIBP_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

