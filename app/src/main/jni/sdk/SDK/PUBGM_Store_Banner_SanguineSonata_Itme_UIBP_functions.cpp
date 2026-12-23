                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                                                                   
                                                     

void UStore_Banner_SanguineSonata_Itme_UIBP_C::Construct()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Store_Banner_SanguineSonata_Itme_UIBP.Store_Banner_SanguineSonata_Itme_UIBP_C.Construct");

	UStore_Banner_SanguineSonata_Itme_UIBP_C_Construct_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                              
                                                     
              
                                                                                           
                                                                                                  

void UStore_Banner_SanguineSonata_Itme_UIBP_C::Tick(struct FGeometry* MyGeometry, float* InDeltaTime)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Store_Banner_SanguineSonata_Itme_UIBP.Store_Banner_SanguineSonata_Itme_UIBP_C.Tick");

	UStore_Banner_SanguineSonata_Itme_UIBP_C_Tick_Params params;
	params.MyGeometry = MyGeometry;
	params.InDeltaTime = InDeltaTime;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                                                                                
                
              
                                                                                              

void UStore_Banner_SanguineSonata_Itme_UIBP_C::ExecuteUbergraph_Store_Banner_SanguineSonata_Itme_UIBP(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function Store_Banner_SanguineSonata_Itme_UIBP.Store_Banner_SanguineSonata_Itme_UIBP_C.ExecuteUbergraph_Store_Banner_SanguineSonata_Itme_UIBP");

	UStore_Banner_SanguineSonata_Itme_UIBP_C_ExecuteUbergraph_Store_Banner_SanguineSonata_Itme_UIBP_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

