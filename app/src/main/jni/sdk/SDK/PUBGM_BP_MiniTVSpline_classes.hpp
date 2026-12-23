#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                            
                           
class ABP_MiniTVSpline_C : public AActor
{
public:
	class USplineComponent* Spline;                                                                      
	bool MoveActor;                                                                                                   

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass BP_MiniTVSpline.BP_MiniTVSpline_C");
		return pStaticClass;
	}


	void UserConstructionScript();
};


}

