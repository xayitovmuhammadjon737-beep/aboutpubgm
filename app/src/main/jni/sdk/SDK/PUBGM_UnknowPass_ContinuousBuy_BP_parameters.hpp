#pragma once

                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
            
                                                           

                                                                                 
struct UUnknowPass_ContinuousBuy_BP_C_GetSeasonId_Params
{
	int InSeasonId;                                                                                
};

                                                                                 
struct UUnknowPass_ContinuousBuy_BP_C_SetTypeData_Params
{
	int SeasonID;                                                                                
	int Level;                                                                                
	bool isElite;                                                                                
	int Online;                                                                                
	int Value;                                                                                
	int PassType;                                                                                
};

                                                                            
struct UUnknowPass_ContinuousBuy_BP_C_HideFX_Params
{
};

                                                                                   
struct UUnknowPass_ContinuousBuy_BP_C_SetEliteImage_Params
{
	int SeasonID;                                                                                
	int Level;                                                                                
	int Value;                                                                                
	bool isElite;                                                                                
};

                                                                             
struct UUnknowPass_ContinuousBuy_BP_C_SetData_Params
{
	int SeasonID;                                                                                
	int Level;                                                                                
	bool isElite;                                                                                
	int Online;                                                                                
	int Value;                                                                                
};

                                                                               
struct UUnknowPass_ContinuousBuy_BP_C_Construct_Params
{
};

                                                                                                                  
struct UUnknowPass_ContinuousBuy_BP_C_ExecuteUbergraph_UnknowPass_ContinuousBuy_BP_Params
{
	int EntryPoint;                                                                                
};

}

