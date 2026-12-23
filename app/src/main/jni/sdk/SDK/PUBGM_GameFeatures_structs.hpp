#pragma once

                                                                                           

namespace SDK
{
                                                           
                
                                                           

                                                                    
         
struct FGameFeaturePluginStateMachineProperties
{
	unsigned char UnknownData00[0x68];                                
	class UGameFeatureData* GameFeatureData;                                                               
};

                                                      
         
struct FGameFeatureComponentEntry
{
	unsigned char UnknownData00[0x28];                                                                                                        
	unsigned char UnknownData01[0x28];                                                                                                            
	unsigned char bClientComponent : 1;                         
	unsigned char bServerComponent : 1;                         
	unsigned char UnknownData02[0x7];                                
};

}

