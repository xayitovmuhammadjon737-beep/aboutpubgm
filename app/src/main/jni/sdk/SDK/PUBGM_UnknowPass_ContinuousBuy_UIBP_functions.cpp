                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                                                     
                                              
              
                                                                                              

void UUnknowPass_ContinuousBuy_UIBP_C::GetSeasonId(int InSeasonId)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_UIBP.UnknowPass_ContinuousBuy_UIBP_C.GetSeasonId");

	UUnknowPass_ContinuousBuy_UIBP_C_GetSeasonId_Params params;
	params.InSeasonId = InSeasonId;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                     
                                              
              
                                                                                            
                                                                                         
                                                                                            
                                                                                          
                                                                                         
                                                                                            

void UUnknowPass_ContinuousBuy_UIBP_C::SetTypeData(int SeasonID, int Level, bool isElite, int Online, int Value, int PassType)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_UIBP.UnknowPass_ContinuousBuy_UIBP_C.SetTypeData");

	UUnknowPass_ContinuousBuy_UIBP_C_SetTypeData_Params params;
	params.SeasonID = SeasonID;
	params.Level = Level;
	params.isElite = isElite;
	params.Online = Online;
	params.Value = Value;
	params.PassType = PassType;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                
                                              

void UUnknowPass_ContinuousBuy_UIBP_C::HideFX()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_UIBP.UnknowPass_ContinuousBuy_UIBP_C.HideFX");

	UUnknowPass_ContinuousBuy_UIBP_C_HideFX_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                       
                                              
              
                                                                                            
                                                                                         
                                                                                         
                                                                                            

void UUnknowPass_ContinuousBuy_UIBP_C::SetEliteImage(int SeasonID, int Level, int Value, bool isElite)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_UIBP.UnknowPass_ContinuousBuy_UIBP_C.SetEliteImage");

	UUnknowPass_ContinuousBuy_UIBP_C_SetEliteImage_Params params;
	params.SeasonID = SeasonID;
	params.Level = Level;
	params.Value = Value;
	params.isElite = isElite;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                 
                                              
              
                                                                                            
                                                                                         
                                                                                            
                                                                                          
                                                                                         
                                                                                             

void UUnknowPass_ContinuousBuy_UIBP_C::SetData(int SeasonID, int Level, bool isElite, int Online, int Value, bool NewParam)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_UIBP.UnknowPass_ContinuousBuy_UIBP_C.SetData");

	UUnknowPass_ContinuousBuy_UIBP_C_SetData_Params params;
	params.SeasonID = SeasonID;
	params.Level = Level;
	params.isElite = isElite;
	params.Online = Online;
	params.Value = Value;
	params.NewParam = NewParam;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                   
                                                     

void UUnknowPass_ContinuousBuy_UIBP_C::Construct()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_UIBP.UnknowPass_ContinuousBuy_UIBP_C.Construct");

	UUnknowPass_ContinuousBuy_UIBP_C_Construct_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                        
     
              
                                                                                              

void UUnknowPass_ContinuousBuy_UIBP_C::ExecuteUbergraph_UnknowPass_ContinuousBuy_UIBP(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_UIBP.UnknowPass_ContinuousBuy_UIBP_C.ExecuteUbergraph_UnknowPass_ContinuousBuy_UIBP");

	UUnknowPass_ContinuousBuy_UIBP_C_ExecuteUbergraph_UnknowPass_ContinuousBuy_UIBP_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

