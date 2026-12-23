#pragma once

                                                                                           

namespace SDK
{
                                                           
                
                                                           

                                      
         
struct FXTBetrayInfo
{
	bool IsInBetray;                                                                      
	unsigned char UnknownData00[0x3];                                
	int BetrayTime;                                                                      
};

                                      
         
struct FPreciousItem
{
	int TypeSpecificID;                                                                      
	int Count;                                                                      
	int SellPrice;                                                                      
};

                                                
         
struct FSyncRelevantPlayerTask
{
	int TaskId;                                                                      
	unsigned char UnknownData00[0x4];                                
	TArray<class AActor*> TaskTargets;                                                      
};

}

