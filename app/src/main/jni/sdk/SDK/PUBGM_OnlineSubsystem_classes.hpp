#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                        
                           
class UNamedInterfaces : public UObject
{
public:
	TArray<struct FNamedInterface> NamedInterfaces;                                    
	TArray<struct FNamedInterfaceDef> NamedInterfaceDefs;                                            
	unsigned char UnknownData00[0x18];                                

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("Class OnlineSubsystem.NamedInterfaces");
		return pStaticClass;
	}

};


                                                
                           
class UTurnBasedMatchInterface : public UInterface
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("Class OnlineSubsystem.TurnBasedMatchInterface");
		return pStaticClass;
	}


	void OnMatchReceivedTurn(const struct FString& Match, bool bDidBecomeActive);
	void OnMatchEnded(const struct FString& Match);
};


}

