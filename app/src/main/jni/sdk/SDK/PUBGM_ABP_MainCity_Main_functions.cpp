                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                                                    
     
              
                                                                                              

void UABP_MainCity_Main_C::ExecuteUbergraph_ABP_MainCity_Main(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function ABP_MainCity_Main.ABP_MainCity_Main_C.ExecuteUbergraph_ABP_MainCity_Main");

	UABP_MainCity_Main_C_ExecuteUbergraph_ABP_MainCity_Main_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

