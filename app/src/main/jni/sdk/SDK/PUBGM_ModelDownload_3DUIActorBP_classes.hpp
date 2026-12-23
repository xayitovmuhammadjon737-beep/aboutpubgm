#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                
                           
class AModelDownload_3DUIActorBP_C : public AActor
{
public:
	class UWidgetComponent* Widget;                                                                      
	class USceneComponent* DefaultSceneRoot;                                                                      

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass ModelDownload_3DUIActorBP.ModelDownload_3DUIActorBP_C");
		return pStaticClass;
	}


	void UserConstructionScript();
};


}

