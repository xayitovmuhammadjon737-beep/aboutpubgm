#pragma once

                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
            
                                                           

                                                                                            
struct UBP_VehicleShootDriverComponent_C_ReceiveBeginPlay_Params
{
};

                                                                                          
struct UBP_VehicleShootDriverComponent_C_ReceiveEndPlay_Params
{
	TEnumAsByte<enum EEndPlayReason>* EndPlayReason;                                                                                
};

                                                                                                                           
struct UBP_VehicleShootDriverComponent_C_ExecuteUbergraph_BP_VehicleShootDriverComponent_Params
{
	int EntryPoint;                                                                                
};

}

