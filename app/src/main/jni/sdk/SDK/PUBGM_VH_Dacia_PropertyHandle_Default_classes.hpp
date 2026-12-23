#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                            
                           
class UVH_Dacia_PropertyHandle_Default_C : public UVehicleAvatarPropretyHandle
{
public:
	class UAkAudioEvent* Sfx_MoveMud;                                                                                                   
	class UAkAudioEvent* Sfx_MoveWater;                                                                                                   
	class UAkAudioEvent* Sfx_Slip;                                                                                                   
	class UAkAudioEvent* Sfx_TireExplosion;                                                                                                   
	class UAkAudioEvent* Sfx_GearUp;                                                                                                   
	class UAkAudioEvent* Sfx_GearDown;                                                                                                   
	class UAkAudioEvent* Sfx_EngineLoop;                                                                                                   
	class UAkAudioEvent* Sfx_EngineLoop_Team;                                                                                                   
	class UAkAudioEvent* Sfx_Boost;                                                                                                   
	class UAkAudioEvent* Sfx_FireLoop;                                                                                                   
	class UAkAudioEvent* Sfx_Landing;                                                                                                   
	class UAkAudioEvent* Sfx_Explosion;                                                                                                   
	class UAkAudioEvent* Sfx_HitBody;                                                                                                   
	class UAkAudioEvent* Sfx_HitMetal;                                                                                                   
	class UAkAudioEvent* Sfx_Horn;                                                                                                   
	class UAkAudioEvent* Sfx_Throttle;                                                                                                   
	class UAkAudioEvent* Sfx_EngineStart;                                                                                                   
	class UAkAudioEvent* Sfx_EngineStop;                                                                                                   
	class UAkAudioEvent* Sfx_BackFire;                                                                                                   

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass VH_Dacia_PropertyHandle_Default.VH_Dacia_PropertyHandle_Default_C");
		return pStaticClass;
	}

};


}

