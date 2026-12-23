#pragma once

                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
            
                                                           

                                                                                     
struct UUnknowPass_ContinuousBuy_UIBP_C_GetSeasonId_Params
{
	int InSeasonId;                                                                                
};

                                                                                     
struct UUnknowPass_ContinuousBuy_UIBP_C_SetTypeData_Params
{
	int SeasonID;                                                                                
	int Level;                                                                                
	bool isElite;                                                                                
	int Online;                                                                                
	int Value;                                                                                
	int PassType;                                                                                
};

                                                                                
struct UUnknowPass_ContinuousBuy_UIBP_C_HideFX_Params
{
};

                                                                                       
struct UUnknowPass_ContinuousBuy_UIBP_C_SetEliteImage_Params
{
	int SeasonID;                                                                                
	int Level;                                                                                
	int Value;                                                                                
	bool isElite;                                                                                
};

                                                                                 
struct UUnknowPass_ContinuousBuy_UIBP_C_SetData_Params
{
	int SeasonID;                                                                                
	int Level;                                                                                
	bool isElite;                                                                                
	int Online;                                                                                
	int Value;                                                                                
	bool NewParam;                                                                                
};

                                                                                   
struct UUnknowPass_ContinuousBuy_UIBP_C_Construct_Params
{
};

                                                                                                                        
struct UUnknowPass_ContinuousBuy_UIBP_C_ExecuteUbergraph_UnknowPass_ContinuousBuy_UIBP_Params
{
	int EntryPoint;                                                                                
};

}

