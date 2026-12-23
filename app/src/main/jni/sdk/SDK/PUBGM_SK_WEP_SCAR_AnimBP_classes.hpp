#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                      
                           
class USK_WEP_SCAR_AnimBP_C : public UWeaponAnimInstanceBase
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  
	struct FAnimNode_Root AnimGraphNode_Root_E0B90AD14ED6B7EC52E645A370C3E9D6;                  
	struct FAnimNode_BlendListByBool AnimGraphNode_BlendListByBool_C89DFC5847056D779E16F58B2B65C861;                  
	struct FAnimNode_SequencePlayer AnimGraphNode_SequencePlayer_0FC4C7994FF75BBBC7DA1E8F8A28D1D1;                  
	struct FAnimNode_SequencePlayer AnimGraphNode_SequencePlayer_42DBF73F4D1B13CD4B302EB7F90A76E9;                  
	struct FAnimNode_Slot AnimGraphNode_Slot_D116339E424B254CA282DE8A8C5CBE65;                  
	struct FAnimNode_LayeredBoneBlend AnimGraphNode_LayeredBoneBlend_BA19168644BB52369E637290CC89E913;                  
	struct FAnimNode_SequencePlayer AnimGraphNode_SequencePlayer_E00B452142980F5B03492B99D420779E;                  
	struct FAnimNode_Slot AnimGraphNode_Slot_32229A4941F9DAB5B43A7A9A52AF4050;                  
	bool EquipScope;                                                                                                   
	unsigned char UnknownData00[0x7];                                
	class UWeaponAvatarComponent* WeaponAvatarComp;                                                                                                   

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("AnimBlueprintGeneratedClass SK_WEP_SCAR_AnimBP.SK_WEP_SCAR_AnimBP_C");
		return pStaticClass;
	}


	void HandleWeaponStateChanged(TEnumAsByte<enum EFreshWeaponStateType> Selection);
	void EvaluateGraphExposedInputs_ExecuteUbergraph_SK_WEP_SCAR_AnimBP_AnimGraphNode_BlendListByBool_C89DFC5847056D779E16F58B2B65C861();
	void OnWeaponChangeState(TEnumAsByte<enum EFreshWeaponStateType> CurState);
	void OnScopeEquip(EWeaponAttachmentSocketType AttachmentSocketTypeD);
	void OnScopeUnequip(EWeaponAttachmentSocketType AttachmentSocketType);
	void BlueprintInitializeAnimation();
	void ExecuteUbergraph_SK_WEP_SCAR_AnimBP(int EntryPoint);
};


}

