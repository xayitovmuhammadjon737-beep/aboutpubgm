#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                             
                           
class UAIGCAnimData : public UObject
{
public:
	TArray<struct FAIBonesTransfroms> BonesTransfroms;                                                                         
	int FrameRate;                                                                                         
	bool bUseCustomSpace;                                                    
	struct FSkeletonModifyRule CustomRule;                  
	unsigned char UnknownData00[0x5];                                

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("Class AIGCKit.AIGCAnimData");
		return pStaticClass;
	}

};


                                 
                           
class UAIGCAnimInstance : public UAnimInstance
{
public:
	unsigned char UnknownData00[0x8];                                
	bool bUseAIGCAnimation;                                                                      
	unsigned char UnknownData01[0x3];                                
	float CurrentAIGCAnimFrameIndex;                                                                      
	TEnumAsByte<enum EBoneModificationMode> TranslationMode;                                                                      
	TEnumAsByte<enum EBoneModificationMode> RotationMode;                                                                      
	TEnumAsByte<enum EBoneModificationMode> ScaleMode;                                                                      
	TEnumAsByte<enum EBoneControlSpace> TranslationSpace;                                                                      
	TEnumAsByte<enum EBoneControlSpace> RotationSpace;                                                                      
	TEnumAsByte<enum EBoneControlSpace> ScaleSpace;                                                                      
	unsigned char UnknownData02[0x2];                                
	float AIGCAnimFrameRate;                                                                                         
	struct FSkeletonModifyRule DefaultSkeletonModifyRule;                  
	unsigned char UnknownData03[0xE];                                

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("Class AIGCKit.AIGCAnimInstance");
		return pStaticClass;
	}


	int GetCurrentFrameIndex();
};


                                       
                           
class UAIGCKitFunctionLibrary : public UBlueprintFunctionLibrary
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("Class AIGCKit.AIGCKitFunctionLibrary");
		return pStaticClass;
	}


	static class UAIGCAnimData* GetAnimData(int FrameRate, int FrameNum, const struct FSkeletonNodeInfo& SkeletonNodeInfo, TArray<unsigned char>* CompressData);
	static bool DecompressBone(int TrackIndex, float Time, float RelativePos, struct FTransform* OutAtom, TArray<unsigned char>* RawAnimData);
	static bool DecompressAnimData(class UAIGCAnimData* OutAnimData, int FrameNum, float TargetFramerate, const struct FSkeletonNodeInfo& SkeletonNodeInfo, TArray<unsigned char>* RawAnimData);
};


                                
                           
class UAIGCKitSettings : public UObject
{
public:
	TMap<struct FString, struct FSkeletonNodeInfo> FaceSkeletons;                                                  
	TMap<struct FString, struct FSkeletonNodeInfo> BodySkeletons;                                                  
	struct FSkeletonModifyRule DefaultFaceRule;                                 
	struct FSkeletonModifyRule DefaultBodyRule;                                 
	unsigned char UnknownData00[0x4];                                

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("Class AIGCKit.AIGCKitSettings");
		return pStaticClass;
	}

};


}

