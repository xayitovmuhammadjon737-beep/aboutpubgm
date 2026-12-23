                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                                                 
                                              
              
                                                                                              

void UUnknowPass_ContinuousBuy_BP_C::GetSeasonId(int InSeasonId)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_BP.UnknowPass_ContinuousBuy_BP_C.GetSeasonId");

	UUnknowPass_ContinuousBuy_BP_C_GetSeasonId_Params params;
	params.InSeasonId = InSeasonId;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                 
                                              
              
                                                                                            
                                                                                         
                                                                                            
                                                                                          
                                                                                         
                                                                                            

void UUnknowPass_ContinuousBuy_BP_C::SetTypeData(int SeasonID, int Level, bool isElite, int Online, int Value, int PassType)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_BP.UnknowPass_ContinuousBuy_BP_C.SetTypeData");

	UUnknowPass_ContinuousBuy_BP_C_SetTypeData_Params params;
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


                                                                            
                                              

void UUnknowPass_ContinuousBuy_BP_C::HideFX()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_BP.UnknowPass_ContinuousBuy_BP_C.HideFX");

	UUnknowPass_ContinuousBuy_BP_C_HideFX_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                   
                                              
              
                                                                                            
                                                                                         
                                                                                         
                                                                                            

void UUnknowPass_ContinuousBuy_BP_C::SetEliteImage(int SeasonID, int Level, int Value, bool isElite)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_BP.UnknowPass_ContinuousBuy_BP_C.SetEliteImage");

	UUnknowPass_ContinuousBuy_BP_C_SetEliteImage_Params params;
	params.SeasonID = SeasonID;
	params.Level = Level;
	params.Value = Value;
	params.isElite = isElite;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                             
                                              
              
                                                                                            
                                                                                         
                                                                                            
                                                                                          
                                                                                         

void UUnknowPass_ContinuousBuy_BP_C::SetData(int SeasonID, int Level, bool isElite, int Online, int Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_BP.UnknowPass_ContinuousBuy_BP_C.SetData");

	UUnknowPass_ContinuousBuy_BP_C_SetData_Params params;
	params.SeasonID = SeasonID;
	params.Level = Level;
	params.isElite = isElite;
	params.Online = Online;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                               
                                                     

void UUnknowPass_ContinuousBuy_BP_C::Construct()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_BP.UnknowPass_ContinuousBuy_BP_C.Construct");

	UUnknowPass_ContinuousBuy_BP_C_Construct_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                  
     
              
                                                                                              

void UUnknowPass_ContinuousBuy_BP_C::ExecuteUbergraph_UnknowPass_ContinuousBuy_BP(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function UnknowPass_ContinuousBuy_BP.UnknowPass_ContinuousBuy_BP_C.ExecuteUbergraph_UnknowPass_ContinuousBuy_BP");

	UUnknowPass_ContinuousBuy_BP_C_ExecuteUbergraph_UnknowPass_ContinuousBuy_BP_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

