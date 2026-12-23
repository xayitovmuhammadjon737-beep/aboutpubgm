#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                          
                           
class UBP_VehicleShootDriverComponent_C : public UVehicleShootDriverComponent
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BP_VehicleShootDriverComponent.BP_VehicleShootDriverComponent_C");
		return pStaticClass;
	}


	void ReceiveBeginPlay();
	void ReceiveEndPlay(TEnumAsByte<enum EEndPlayReason>* EndPlayReason);
	void ExecuteUbergraph_BP_VehicleShootDriverComponent(int EntryPoint);
};


}

