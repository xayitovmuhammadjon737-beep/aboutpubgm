#pragma once

                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
            
                                                           

                                                                                
struct UCameraSettingComponent_C_SaveCurCameraSetting_Params
{
	class USpringArmComponent* SprintArm;                                                                                
};

                                                                              
struct UCameraSettingComponent_C_LerpCameraSettings_Params
{
	float LerpAlpha;                                                                                
	struct FSTR_CameraSetting CameraSettings;                                               
	class USpringArmComponent* SpringArm;                                                                                
};

}

