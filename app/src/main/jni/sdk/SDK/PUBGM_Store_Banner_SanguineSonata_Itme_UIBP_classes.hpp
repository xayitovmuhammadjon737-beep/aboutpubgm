#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                                              
                           
class UStore_Banner_SanguineSonata_Itme_UIBP_C : public UUserWidget
{
public:
	struct FPointerToUberGraphFrame UberGraphFrame;                                                  
	class UWidgetAnimation* Loop;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	class UImage* Image_Border;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* LobbyHide;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* Sign_Lobby;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class UImage* Sign_Side;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
	class USpineWidget* SpineWidget_Role;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("WidgetBlueprintGeneratedClass Store_Banner_SanguineSonata_Itme_UIBP.Store_Banner_SanguineSonata_Itme_UIBP_C");
		return pStaticClass;
	}


	void Construct();
	void Tick(struct FGeometry* MyGeometry, float* InDeltaTime);
	void ExecuteUbergraph_Store_Banner_SanguineSonata_Itme_UIBP(int EntryPoint);
};


}

