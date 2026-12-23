                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

std::string UObject::GetName() const
			{
				std::string name(NamePrivate.GetName());
				if (NamePrivate.Number > 0)
				{
					name += '_' + std::to_string(NamePrivate.Number);
				}
				
				auto pos = name.rfind('/');
				if (pos == std::string::npos)
				{
					return name;
				}
				return name.substr(pos + 1);
			}

std::string UObject::GetFullName() const
			{
				std::string name;
				
				if (ClassPrivate != 0)
				{
					std::string temp;
					for (auto p = OuterPrivate; p; p = p->OuterPrivate)
					{
						temp = p->GetName() + "." + temp;
					}
					name = ClassPrivate->GetName();
					name += " ";
					name += temp;
					name += GetName();
				}
				return name;
			}

bool UObject::IsA(UClass* cmp) const
			{
				for (auto super = ClassPrivate; super; super = (UClass*)super->SuperStruct)
				{
					if (super == cmp)
					{
						return true;
					}
				}
				return false;
			}

                                               
                                  
              
                                                         

void UObject::ExecuteUbergraph(int EntryPoint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function CoreUObject.Object.ExecuteUbergraph");

	UObject_ExecuteUbergraph_Params params;
	params.EntryPoint = EntryPoint;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


}

