#pragma once

                                                                                           

namespace SDK
{
                                                           
         
                                                           

                                              
                           
class UHandlerComponentFactory : public UObject
{
public:

	static UClass* StaticClass() {
        static UClass *pStaticClass = nullptr;
        if (!pStaticClass)
            pStaticClass = UObject::FindClass("Class PacketHandler.HandlerComponentFactory");
		return pStaticClass;
	}

};


}

