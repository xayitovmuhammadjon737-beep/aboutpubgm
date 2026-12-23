                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                           
                                 
              
                                                                                    

uint32_t UMMKVObject::TotalSize()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.TotalSize");

	UMMKVObject_TotalSize_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                           
                          
              
                                             
                                               
                                                                                

bool UMMKVObject::SetString(const struct FString& Key, const struct FString& Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.SetString");

	UMMKVObject_SetString_Params params;
	params.Key = Key;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                          
                          
              
                                             
                                                    
                                                                                

bool UMMKVObject::SetInt32(const struct FString& Key, int Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.SetInt32");

	UMMKVObject_SetInt32_Params params;
	params.Key = Key;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                     
                                  
              
                                                         

void UMMKVObject::SetErrorLogDelegate(const struct FScriptDelegate& Handler)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.SetErrorLogDelegate");

	UMMKVObject_SetErrorLogDelegate_Params params;
	params.Handler = Handler;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	static auto defaultObj = StaticClass()->GetDefaultObject();
	defaultObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                           
                          
              
                                             
                                                       
                                                                                

bool UMMKVObject::SetDouble(const struct FString& Key, double Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.SetDouble");

	UMMKVObject_SetDouble_Params params;
	params.Key = Key;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                           
                                       
              
                                             
                                                                                          
                                                                                

bool UMMKVObject::SetBuffer(const struct FString& Key, TArray<unsigned char> Buffer)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.SetBuffer");

	UMMKVObject_SetBuffer_Params params;
	params.Key = Key;
	params.Buffer = Buffer;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                         
                          
              
                                             
                                                     
                                                                                

bool UMMKVObject::SetBool(const struct FString& Key, bool Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.SetBool");

	UMMKVObject_SetBool_Params params;
	params.Key = Key;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                        
                          
              
                                             

void UMMKVObject::Remove(const struct FString& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.Remove");

	UMMKVObject_Remove_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                         
                     
              
                                               
                                                        

void UMMKVObject::MMKVLogError__DelegateSignature(const struct FString& MapID, int ErrorType)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("DelegateFunction MMKVUnreal.MMKVObject.MMKVLogError__DelegateSignature");

	UMMKVObject_MMKVLogError__DelegateSignature_Params params;
	params.MapID = MapID;
	params.ErrorType = ErrorType;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                      
                          
              
                                                
                                                  

void UMMKVObject::Init(const struct FString& MMapID, const struct FString& RootPath)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.Init");

	UMMKVObject_Init_Params params;
	params.MMapID = MMapID;
	params.RootPath = RootPath;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                              
                          
              
                                             
                                                                                    

uint32_t UMMKVObject::GetValueSize(const struct FString& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.GetValueSize");

	UMMKVObject_GetValueSize_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                           
                                 
              
                                             
                                                                          

struct FString UMMKVObject::GetString(const struct FString& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.GetString");

	UMMKVObject_GetString_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                          
                                 
              
                                             
                                                                               

int UMMKVObject::GetInt32(const struct FString& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.GetInt32");

	UMMKVObject_GetInt32_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                           
                                 
              
                                             
                                                                                  

double UMMKVObject::GetDouble(const struct FString& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.GetDouble");

	UMMKVObject_GetDouble_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                           
                                 
              
                                             
                                                                                 

TArray<unsigned char> UMMKVObject::GetBuffer(const struct FString& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.GetBuffer");

	UMMKVObject_GetBuffer_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                         
                                 
              
                                             
                                                                                

bool UMMKVObject::GetBool(const struct FString& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.GetBool");

	UMMKVObject_GetBool_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                            
                                 
              
                                                                                      

TMap<struct FString, bool> UMMKVObject::GetAllKeys()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.GetAllKeys");

	UMMKVObject_GetAllKeys_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                             
                                 
              
                                             
                                                                                

bool UMMKVObject::ContainsKey(const struct FString& Key)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function MMKVUnreal.MMKVObject.ContainsKey");

	UMMKVObject_ContainsKey_Params params;
	params.Key = Key;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


}

