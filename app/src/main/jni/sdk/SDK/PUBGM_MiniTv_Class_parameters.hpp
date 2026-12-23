#pragma once

                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
            
                                                           

                                                        
struct AMiniTv_Class_C_DestoryPhoneMesh_Params
{
};

                                                     
struct AMiniTv_Class_C_PlayPhoneAnim_Params
{
};

                                                
struct AMiniTv_Class_C_TouchEnd_Params
{
	TEnumAsByte<enum ETouchIndex> Finger;                                                                                
};

                                                  
struct AMiniTv_Class_C_TouchStart_Params
{
	TEnumAsByte<enum ETouchIndex> Finger;                                                                                
};

                                                              
struct AMiniTv_Class_C_UserConstructionScript_Params
{
};

                                                                                                                                                
struct AMiniTv_Class_C_BndEvt__SkeletalMesh_K2Node_ComponentBoundEvent_0_ComponentOnInputTouchBeginSignature__DelegateSignature_Params
{
	TEnumAsByte<enum ETouchIndex> FingerIndex;                                                                                
	class UPrimitiveComponent* TouchedComponent;                                                                                
};

                                                                                                                                              
struct AMiniTv_Class_C_BndEvt__SkeletalMesh_K2Node_ComponentBoundEvent_1_ComponentOnInputTouchEndSignature__DelegateSignature_Params
{
	TEnumAsByte<enum ETouchIndex> FingerIndex;                                                                                
	class UPrimitiveComponent* TouchedComponent;                                                                                
};

                                                   
struct AMiniTv_Class_C_ReceiveTick_Params
{
	float* DeltaSeconds;                                                                                
};

                                                                     
struct AMiniTv_Class_C_ExecuteUbergraph_MiniTv_Class_Params
{
	int EntryPoint;                                                                                
};

}

