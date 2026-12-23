#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                         
                           
class UClothingAssetBase : public UObject
{
public:
	struct FString ImportedFilePath;                                                     
	struct FGuid AssetGuid;                                   

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("Class ClothingSystemRuntimeInterface.ClothingAssetBase");
		return pStaticClass;
	}

};


                                                                 
                           
class UClothingSimulationFactory : public UObject
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("Class ClothingSystemRuntimeInterface.ClothingSimulationFactory");
		return pStaticClass;
	}

};


}

