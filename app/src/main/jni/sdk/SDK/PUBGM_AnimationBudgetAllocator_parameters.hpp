#pragma once

                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
            
                                                           

                                                                                                     
struct USkeletalMeshComponentBudgeted_SetAutoRegisterWithBudgetAllocator_Params
{
	bool bInAutoRegisterWithBudgetAllocator;                                           
};

                                                                                                 
struct UAnimationBudgetBlueprintLibrary_SetAnimationBudgetParameters_Params
{
	class UObject* WorldContextObject;                                           
	struct FAnimationBudgetAllocatorParameters InParameters;                                             
};

                                                                                          
struct UAnimationBudgetBlueprintLibrary_EnableAnimationBudget_Params
{
	class UObject* WorldContextObject;                                           
	bool bEnabled;                                           
};

}

