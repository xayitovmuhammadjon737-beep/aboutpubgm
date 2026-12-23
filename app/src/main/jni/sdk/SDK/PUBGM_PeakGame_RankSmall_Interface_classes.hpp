#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                                                                      
                           
class UPeakGame_RankSmall_Interface_C : public UInterface
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("BlueprintGeneratedClass PeakGame_RankSmall_Interface.PeakGame_RankSmall_Interface_C");
		return pStaticClass;
	}


	void SetRankText(const struct FSlateColor& Color, const struct FSlateColor& ShadowColor, const struct FSlateFontInfo& FontInfo);
};


}

