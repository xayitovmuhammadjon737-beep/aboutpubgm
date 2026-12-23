#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                           
                           
class AFpsReportActor : public AActor
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("Class GEM.FpsReportActor");
		return pStaticClass;
	}

};


}

