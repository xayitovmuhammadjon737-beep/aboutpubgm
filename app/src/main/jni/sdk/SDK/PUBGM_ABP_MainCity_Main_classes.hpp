#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                    
                           
class UABP_MainCity_Main_C : public USTPawnAnimInstanceBase
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  
	struct FAnimNode_Root AnimGraphNode_Root_9AC74B54452301C6E440129AE0C551B5;                  
	struct FAnimNode_SubInstanceContainer AnimGraphNode_SubInstanceContainer_3D027EE64AEF3DFEE1E0FB8D18A5A881;                  

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("AnimBlueprintGeneratedClass ABP_MainCity_Main.ABP_MainCity_Main_C");
		return pStaticClass;
	}


	void ExecuteUbergraph_ABP_MainCity_Main(int EntryPoint);
};


}

