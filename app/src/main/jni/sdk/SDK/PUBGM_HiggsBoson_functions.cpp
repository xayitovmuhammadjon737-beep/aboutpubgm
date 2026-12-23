                                                                                           

#include "PUBGM_BangJO.hpp"

namespace SDK
{
                                                           
           
                                                           

                                                        
                           

void UBaziState::OnControllerReconnected()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.BaziState.OnControllerReconnected");

	UBaziState_OnControllerReconnected_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                         
                                       
              
                                                                  

void UBaziState::AddChori(const struct FChori& Element)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.BaziState.AddChori");

	UBaziState_AddChori_Params params;
	params.Element = Element;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                        
                                       
              
                                                                 

void UBaziState::AddBazi(const struct FBazi& Element)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.BaziState.AddBazi");

	UBaziState_AddBazi_Params params;
	params.Element = Element;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                
                                 
              
                                                                                 

float UClientGlueHiaSystem::Vulou()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Vulou");

	UClientGlueHiaSystem_Vulou_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                   
                                          
              
                                                                

void UClientGlueHiaSystem::LuaFunc9(int Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.LuaFunc9");

	UClientGlueHiaSystem_LuaFunc9_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                   
                                          
              
                                                                
                                                                                

bool UClientGlueHiaSystem::LuaFunc8(int Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.LuaFunc8");

	UClientGlueHiaSystem_LuaFunc8_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                   
                                          
              
                                                                
                                                                                

bool UClientGlueHiaSystem::LuaFunc7(int Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.LuaFunc7");

	UClientGlueHiaSystem_LuaFunc7_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                   
                                          
              
                                                                
                                                                                

bool UClientGlueHiaSystem::LuaFunc6(int Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.LuaFunc6");

	UClientGlueHiaSystem_LuaFunc6_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                   
                                          
              
                                                                
                                                                                

bool UClientGlueHiaSystem::LuaFunc5(int Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.LuaFunc5");

	UClientGlueHiaSystem_LuaFunc5_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                   
                                          
              
                                                                
                                                                                

bool UClientGlueHiaSystem::LuaFunc4(int Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.LuaFunc4");

	UClientGlueHiaSystem_LuaFunc4_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                   
                                          
              
                                                                

void UClientGlueHiaSystem::LuaFunc3(int Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.LuaFunc3");

	UClientGlueHiaSystem_LuaFunc3_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                   
                                          

void UClientGlueHiaSystem::LuaFunc2()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.LuaFunc2");

	UClientGlueHiaSystem_LuaFunc2_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                   
                                          
              
                                                                            
                                                                                

bool UClientGlueHiaSystem::LuaFunc1(class AActor* PtrActor)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.LuaFunc1");

	UClientGlueHiaSystem_LuaFunc1_Params params;
	params.PtrActor = PtrActor;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                
                           
              
                                                                             

void UClientGlueHiaSystem::Func9(class AActor* PtrWeapon)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func9");

	UClientGlueHiaSystem_Func9_Params params;
	params.PtrWeapon = PtrWeapon;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                
                                        
              
                                                                  
                                                                                       
                                                                                   
                                                                               

int UClientGlueHiaSystem::Func8(class AActor* PtrWeapon, const struct FBulletHitInfoUploadData& UploadData, const struct FLocalShootHitData& LocalHitData)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func8");

	UClientGlueHiaSystem_Func8_Params params;
	params.PtrWeapon = PtrWeapon;
	params.UploadData = UploadData;
	params.LocalHitData = LocalHitData;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                
                           
              
                                                                                

bool UClientGlueHiaSystem::Func7()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func7");

	UClientGlueHiaSystem_Func7_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                
                           
              
                                                               
                                                                                 

float UClientGlueHiaSystem::Func6(class AActor* Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func6");

	UClientGlueHiaSystem_Func6_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                
                           
              
                                                                                 

float UClientGlueHiaSystem::Func3()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func3");

	UClientGlueHiaSystem_Func3_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                 
                                        
              
                                                              
                                                                                            
                                                           
                                                            
                                                                

void UClientGlueHiaSystem::Func29(class UWorld* World, const struct FBulletHitInfoUploadDataInReplay& HitData, float DrawRadius, float DisplayTime, bool bDrawVictimBound)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func29");

	UClientGlueHiaSystem_Func29_Params params;
	params.World = World;
	params.HitData = HitData;
	params.DrawRadius = DrawRadius;
	params.DisplayTime = DisplayTime;
	params.bDrawVictimBound = bDrawVictimBound;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                                        
              
                                                               
                                                                                                    
                                                                                        

void UClientGlueHiaSystem::Func28(class AActor* Weapon, const struct FBulletHitInfoUploadData& BulletHitInfoUploadData, const struct FLocalShootHitData& LocalShootHitData)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func28");

	UClientGlueHiaSystem_Func28_Params params;
	params.Weapon = Weapon;
	params.BulletHitInfoUploadData = BulletHitInfoUploadData;
	params.LocalShootHitData = LocalShootHitData;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                           
              
                                                                      

void UClientGlueHiaSystem::Func27(uint32_t ShootID)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func27");

	UClientGlueHiaSystem_Func27_Params params;
	params.ShootID = ShootID;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                           
              
                                                                          
                                                                          

void UClientGlueHiaSystem::Func26(class AActor* Param4, class AActor* Param5)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func26");

	UClientGlueHiaSystem_Func26_Params params;
	params.Param4 = Param4;
	params.Param5 = Param5;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                           
              
                                                                
                                                                  
                                                                  
                                                                          
                                                                          

void UClientGlueHiaSystem::Func25(int Param1, float Param2, float param3, class AActor* Param4, class AActor* Param5)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func25");

	UClientGlueHiaSystem_Func25_Params params;
	params.Param1 = Param1;
	params.Param2 = Param2;
	params.param3 = param3;
	params.Param4 = Param4;
	params.Param5 = Param5;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                           
              
                                                                
                                                                  
                                                                  
                                                                  
                                                                          
                                                                          

void UClientGlueHiaSystem::Func24(int Param1, float Param2, float param3, float Param4, class AActor* Param5, class AActor* Param6)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func24");

	UClientGlueHiaSystem_Func24_Params params;
	params.Param1 = Param1;
	params.Param2 = Param2;
	params.param3 = param3;
	params.Param4 = Param4;
	params.Param5 = Param5;
	params.Param6 = Param6;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                                                     
              
                                                                     
                                                                                  
                                                                                     

void UClientGlueHiaSystem::Func23(uint32_t Param1, const struct FVector& Param2, const struct FHitResult& param3)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func23");

	UClientGlueHiaSystem_Func23_Params params;
	params.Param1 = Param1;
	params.Param2 = Param2;
	params.param3 = param3;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                                                     
              
                                                                     
                                                                                  
                                                                                  

void UClientGlueHiaSystem::Func22(uint32_t Param1, const struct FVector& Param2, const struct FVector& param3)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func22");

	UClientGlueHiaSystem_Func22_Params params;
	params.Param1 = Param1;
	params.Param2 = Param2;
	params.param3 = param3;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                           
              
                                                               

void UClientGlueHiaSystem::Func21(class AActor* Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func21");

	UClientGlueHiaSystem_Func21_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                                                     
              
                                                               
                                                        

void UClientGlueHiaSystem::Func20(class AActor* Param1, struct FVector* Param2)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func20");

	UClientGlueHiaSystem_Func20_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (Param2 != nullptr)
		*Param2 = params.Param2;
}


                                                
                           
              
                                                                                
                                                                  
                                                                                

bool UClientGlueHiaSystem::Func2(class AActor* CharacterPtr, bool bParam1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func2");

	UClientGlueHiaSystem_Func2_Params params;
	params.CharacterPtr = CharacterPtr;
	params.bParam1 = bParam1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                 
                           
              
                                                                     
                                                                  
                                                                  

void UClientGlueHiaSystem::Func19(uint32_t Param1, float Param2, float param3)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func19");

	UClientGlueHiaSystem_Func19_Params params;
	params.Param1 = Param1;
	params.Param2 = Param2;
	params.param3 = param3;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                                        
              
                                                                                       
                                                                                         

void UClientGlueHiaSystem::Func18(TArray<struct FBazi> Bazi, TArray<struct FChori> Chori)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func18");

	UClientGlueHiaSystem_Func18_Params params;
	params.Bazi = Bazi;
	params.Chori = Chori;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                                        
              
                                                                                

void UClientGlueHiaSystem::Func17(const struct FFatalDamageParameter& Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func17");

	UClientGlueHiaSystem_Func17_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                           

void UClientGlueHiaSystem::Func16()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func16");

	UClientGlueHiaSystem_Func16_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                           
              
                                                               

void UClientGlueHiaSystem::Func15(class AActor* Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func15");

	UClientGlueHiaSystem_Func15_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                                        
              
                                                                         
                                                                  

void UClientGlueHiaSystem::Func14(const struct FShootTimeData& InData, class AActor* PtrWeapon)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func14");

	UClientGlueHiaSystem_Func14_Params params;
	params.InData = InData;
	params.PtrWeapon = PtrWeapon;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                           
              
                                                               
                                                                                 

float UClientGlueHiaSystem::Func11(class AActor* Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func11");

	UClientGlueHiaSystem_Func11_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                 
                           
              
                                                               

void UClientGlueHiaSystem::Func10(class AActor* Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func10");

	UClientGlueHiaSystem_Func10_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                
                                  
              
                                                                                
                                                                         
                                                                           
                                                                                

bool UClientGlueHiaSystem::Func1(class AActor* CharacterPtr, float TimeInSeconds, float MarginInSeconds)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientGlueHiaSystem.Func1");

	UClientGlueHiaSystem_Func1_Params params;
	params.CharacterPtr = CharacterPtr;
	params.TimeInSeconds = TimeInSeconds;
	params.MarginInSeconds = MarginInSeconds;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                      
                          
              
                                                              
                                                                         
                                                                                

bool UFuzzyObject::SetUInt8ValueByName(int Name, unsigned char Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.SetUInt8ValueByName");

	UFuzzyObject_SetUInt8ValueByName_Params params;
	params.Name = Name;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                       
                          
              
                                                              
                                                                    
                                                                                

bool UFuzzyObject::SetUInt64ValueByName(int Name, uint64_t Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.SetUInt64ValueByName");

	UFuzzyObject_SetUInt64ValueByName_Params params;
	params.Name = Name;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                       
                          
              
                                                              
                                                                    
                                                                                

bool UFuzzyObject::SetUInt32ValueByName(int Name, uint32_t Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.SetUInt32ValueByName");

	UFuzzyObject_SetUInt32ValueByName_Params params;
	params.Name = Name;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                       
                          
              
                                                              
                                                                    
                                                                                

bool UFuzzyObject::SetUInt16ValueByName(int Name, uint16_t Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.SetUInt16ValueByName");

	UFuzzyObject_SetUInt16ValueByName_Params params;
	params.Name = Name;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                     
                          
              
                                                              
                                                                  
                                                                                

bool UFuzzyObject::SetInt8ValueByName(int Name, int8_t Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.SetInt8ValueByName");

	UFuzzyObject_SetInt8ValueByName_Params params;
	params.Name = Name;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                      
                          
              
                                                              
                                                                   
                                                                                

bool UFuzzyObject::SetInt64ValueByName(int Name, int64_t Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.SetInt64ValueByName");

	UFuzzyObject_SetInt64ValueByName_Params params;
	params.Name = Name;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                      
                          
              
                                                              
                                                               
                                                                                

bool UFuzzyObject::SetInt32ValueByName(int Name, int Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.SetInt32ValueByName");

	UFuzzyObject_SetInt32ValueByName_Params params;
	params.Name = Name;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                      
                          
              
                                                              
                                                                   
                                                                                

bool UFuzzyObject::SetInt16ValueByName(int Name, int16_t Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.SetInt16ValueByName");

	UFuzzyObject_SetInt16ValueByName_Params params;
	params.Name = Name;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                      
                          
              
                                                              
                                                                 
                                                                                

bool UFuzzyObject::SetFloatValueByName(int Name, float Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.SetFloatValueByName");

	UFuzzyObject_SetFloatValueByName_Params params;
	params.Name = Name;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                     
                          
              
                                                              
                                                                
                                                                                

bool UFuzzyObject::SetBoolValueByName(int Name, bool Value)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.SetBoolValueByName");

	UFuzzyObject_SetBoolValueByName_Params params;
	params.Name = Name;
	params.Value = Value;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                      
                                              
              
                                                              
                                                                          
                                                                                

bool UFuzzyObject::GetUInt8ValueByName(int Name, unsigned char* OutValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.GetUInt8ValueByName");

	UFuzzyObject_GetUInt8ValueByName_Params params;
	params.Name = Name;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (OutValue != nullptr)
		*OutValue = params.OutValue;

	return params.ReturnValue;
}


                                                       
                                              
              
                                                              
                                                                     
                                                                                

bool UFuzzyObject::GetUInt64ValueByName(int Name, uint64_t* OutValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.GetUInt64ValueByName");

	UFuzzyObject_GetUInt64ValueByName_Params params;
	params.Name = Name;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (OutValue != nullptr)
		*OutValue = params.OutValue;

	return params.ReturnValue;
}


                                                       
                                              
              
                                                              
                                                                     
                                                                                

bool UFuzzyObject::GetUInt32ValueByName(int Name, uint32_t* OutValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.GetUInt32ValueByName");

	UFuzzyObject_GetUInt32ValueByName_Params params;
	params.Name = Name;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (OutValue != nullptr)
		*OutValue = params.OutValue;

	return params.ReturnValue;
}


                                                       
                                              
              
                                                              
                                                                     
                                                                                

bool UFuzzyObject::GetUInt16ValueByName(int Name, uint16_t* OutValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.GetUInt16ValueByName");

	UFuzzyObject_GetUInt16ValueByName_Params params;
	params.Name = Name;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (OutValue != nullptr)
		*OutValue = params.OutValue;

	return params.ReturnValue;
}


                                                     
                                              
              
                                                              
                                                                   
                                                                                

bool UFuzzyObject::GetInt8ValueByName(int Name, int8_t* OutValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.GetInt8ValueByName");

	UFuzzyObject_GetInt8ValueByName_Params params;
	params.Name = Name;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (OutValue != nullptr)
		*OutValue = params.OutValue;

	return params.ReturnValue;
}


                                                      
                                              
              
                                                              
                                                                    
                                                                                

bool UFuzzyObject::GetInt64ValueByName(int Name, int64_t* OutValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.GetInt64ValueByName");

	UFuzzyObject_GetInt64ValueByName_Params params;
	params.Name = Name;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (OutValue != nullptr)
		*OutValue = params.OutValue;

	return params.ReturnValue;
}


                                                      
                                              
              
                                                              
                                                                
                                                                                

bool UFuzzyObject::GetInt32ValueByName(int Name, int* OutValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.GetInt32ValueByName");

	UFuzzyObject_GetInt32ValueByName_Params params;
	params.Name = Name;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (OutValue != nullptr)
		*OutValue = params.OutValue;

	return params.ReturnValue;
}


                                                      
                                              
              
                                                              
                                                                    
                                                                                

bool UFuzzyObject::GetInt16ValueByName(int Name, int16_t* OutValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.GetInt16ValueByName");

	UFuzzyObject_GetInt16ValueByName_Params params;
	params.Name = Name;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (OutValue != nullptr)
		*OutValue = params.OutValue;

	return params.ReturnValue;
}


                                                      
                                              
              
                                                              
                                                                  
                                                                                

bool UFuzzyObject::GetFloatValueByName(int Name, float* OutValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.GetFloatValueByName");

	UFuzzyObject_GetFloatValueByName_Params params;
	params.Name = Name;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (OutValue != nullptr)
		*OutValue = params.OutValue;

	return params.ReturnValue;
}


                                                     
                                              
              
                                                              
                                                                 
                                                                                

bool UFuzzyObject::GetBoolValueByName(int Name, bool* OutValue)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.FuzzyObject.GetBoolValueByName");

	UFuzzyObject_GetBoolValueByName_Params params;
	params.Name = Name;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (OutValue != nullptr)
		*OutValue = params.OutValue;

	return params.ReturnValue;
}


                                                  
                           
              
                                                                 
                                                            
                                                                       
                                                                                

void UClientAmaUbaSubsystem::Func1(int IntType, float InTimestamp, int IncreaseCount, bool bAlertUploadFrequency)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.ClientAmaUbaSubsystem.Func1");

	UClientAmaUbaSubsystem_Func1_Params params;
	params.IntType = IntType;
	params.InTimestamp = InTimestamp;
	params.IncreaseCount = IncreaseCount;
	params.bAlertUploadFrequency = bAlertUploadFrequency;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                              
                                                     
              
                                                                   
                                                  
                                                      
                                                       

void UCamoyoHelper::MakeRectTu(const struct FScriptDelegate& CamoyoRetDelegate, const struct FString& Filename, int Quality, bool bShowUI)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.CamoyoHelper.MakeRectTu");

	UCamoyoHelper_MakeRectTu_Params params;
	params.CamoyoRetDelegate = CamoyoRetDelegate;
	params.Filename = Filename;
	params.Quality = Quality;
	params.bShowUI = bShowUI;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	static auto defaultObj = StaticClass()->GetDefaultObject();
	defaultObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                  
                                                     
              
                                                      

void UCamoyoHelper::MakeMemPerform(int InbOpen)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.CamoyoHelper.MakeMemPerform");

	UCamoyoHelper_MakeMemPerform_Params params;
	params.InbOpen = InbOpen;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	static auto defaultObj = StaticClass()->GetDefaultObject();
	defaultObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                 
                                                                  
              
                                                                   
                                                    
                                                       
                                                        

void UCamoyoHelper::MakeFitRectTu(const struct FScriptDelegate& CamoyoRetDelegate, const struct FVector4& InCutParam, int InTuType, bool isShowUI)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.CamoyoHelper.MakeFitRectTu");

	UCamoyoHelper_MakeFitRectTu_Params params;
	params.CamoyoRetDelegate = CamoyoRetDelegate;
	params.InCutParam = InCutParam;
	params.InTuType = InTuType;
	params.isShowUI = isShowUI;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	static auto defaultObj = StaticClass()->GetDefaultObject();
	defaultObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                             
                                        
              
                                                       

void UHiggsBosonComponent::RPC_Client_ShowSecurityAlertWindow(const struct FString& StrProperty_2)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.RPC_Client_ShowSecurityAlertWindow");

	UHiggsBosonComponent_RPC_Client_ShowSecurityAlertWindow_Params params;
	params.StrProperty_2 = StrProperty_2;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                   
                           

void UHiggsBosonComponent::RPC_Client_ServerNameAck()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.RPC_Client_ServerNameAck");

	UHiggsBosonComponent_RPC_Client_ServerNameAck_Params params;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                    
                           
              
                                                       

void UHiggsBosonComponent::RPC_Server_TellServerName(const struct FString& StrProperty_1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.RPC_Server_TellServerName");

	UHiggsBosonComponent_RPC_Server_TellServerName_Params params;
	params.StrProperty_1 = StrProperty_1;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                
                                                                    
              
                                                

void UHiggsBosonComponent::Zanwu(const struct FString& Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.Zanwu");

	UHiggsBosonComponent_Zanwu_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                          
              
                                                      

void UHiggsBosonComponent::SyncServerParam(bool Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.SyncServerParam");

	UHiggsBosonComponent_SyncServerParam_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                    
                                                                    
              
                                                                                
                                                         

void UHiggsBosonComponent::SwiftHawk(TArray<unsigned char> Hawks, uint32_t Magic)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.SwiftHawk");

	UHiggsBosonComponent_SwiftHawk_Params params;
	params.Hawks = Hawks;
	params.Magic = Magic;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                   
                                  
              
                                                 
                                                                   

void UHiggsBosonComponent::ShowABCD(const struct FString& Message, bool bIsClientShowWindow)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ShowABCD");

	UHiggsBosonComponent_ShowABCD_Params params;
	params.Message = Message;
	params.bIsClientShowWindow = bIsClientShowWindow;

	auto flags = pFunc->FunctionFlags;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                 
                          
              
                                                    
                                                             
                                                                
                                                                     

void UHiggsBosonComponent::SetSchemeForInitialize(int Index, uint32_t VerifyLen, TArray<unsigned char> VerifyHashArray, TArray<struct FPatchPoint> PatchPointArray)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.SetSchemeForInitialize");

	UHiggsBosonComponent_SetSchemeForInitialize_Params params;
	params.Index = Index;
	params.VerifyLen = VerifyLen;
	params.VerifyHashArray = VerifyHashArray;
	params.PatchPointArray = PatchPointArray;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                          
              
                                                    
                                                             
                                                                
                                                                     

void UHiggsBosonComponent::SetSchemeForGet(int Index, uint32_t VerifyLen, TArray<unsigned char> VerifyHashArray, TArray<struct FPatchPoint> PatchPointArray)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.SetSchemeForGet");

	UHiggsBosonComponent_SetSchemeForGet_Params params;
	params.Index = Index;
	params.VerifyLen = VerifyLen;
	params.VerifyHashArray = VerifyHashArray;
	params.PatchPointArray = PatchPointArray;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                     
                                        
              
                                                               

void UHiggsBosonComponent::ServerPoPo(TArray<unsigned char>* Array)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ServerPoPo");

	UHiggsBosonComponent_ServerPoPo_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (Array != nullptr)
		*Array = params.Array;
}


                                                                 
                                                                    
              
                                                                      

void UHiggsBosonComponent::SendMoveStatusToServer(EPawnState State)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.SendMoveStatusToServer");

	UHiggsBosonComponent_SendMoveStatusToServer_Params params;
	params.State = State;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                   
                                                                    
              
                                                     

void UHiggsBosonComponent::S2CNuoro(int Lotion)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.S2CNuoro");

	UHiggsBosonComponent_S2CNuoro_Params params;
	params.Lotion = Lotion;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                
                                                                    
              
                                                         
                                                                                         
                                                             
                                                                                  
                                                                                          
                                                                         

void UHiggsBosonComponent::RPC_ServerGlueHiaPark(int8_t HiaType, TArray<unsigned char> GlueHiaParkArr, uint32_t HiaStatus, TArray<unsigned char> GlueArg, TArray<unsigned char> GlueHiaParkArr2, uint32_t HiaStatus2)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.RPC_ServerGlueHiaPark");

	UHiggsBosonComponent_RPC_ServerGlueHiaPark_Params params;
	params.HiaType = HiaType;
	params.GlueHiaParkArr = GlueHiaParkArr;
	params.HiaStatus = HiaStatus;
	params.GlueArg = GlueArg;
	params.GlueHiaParkArr2 = GlueHiaParkArr2;
	params.HiaStatus2 = HiaStatus2;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                                                                    
              
                                                        
                                                          
                                                                                    

void UHiggsBosonComponent::RPC_ServerCapbo(int8_t BoCapC, int8_t InBoType, TArray<unsigned char> BoDataArr)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.RPC_ServerCapbo");

	UHiggsBosonComponent_RPC_ServerCapbo_Params params;
	params.BoCapC = BoCapC;
	params.InBoType = InBoType;
	params.BoDataArr = BoDataArr;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                             
                                                                    
              
                                                                                 

void UHiggsBosonComponent::RPC_ServerAddInvalidFilesInPakLite(TArray<int> InvalidIndexList)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.RPC_ServerAddInvalidFilesInPakLite");

	UHiggsBosonComponent_RPC_ServerAddInvalidFilesInPakLite_Params params;
	params.InvalidIndexList = InvalidIndexList;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                              
                                                                    
              
                                                                   
                                                                                    
                                                               

void UHiggsBosonComponent::RPC_ClientCoronaLab(unsigned char bAllSwitch, TArray<unsigned char> CoronaLab, uint32_t CoronaState)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.RPC_ClientCoronaLab");

	UHiggsBosonComponent_RPC_ClientCoronaLab_Params params;
	params.bAllSwitch = bAllSwitch;
	params.CoronaLab = CoronaLab;
	params.CoronaState = CoronaState;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                           
                          
              
                                                              
                                                      
                                                        
                                                       

void UHiggsBosonComponent::OnWeaponAimInput(float InDistToEnemy, float InYaw, float InPitch, float InRoll)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnWeaponAimInput");

	UHiggsBosonComponent_OnWeaponAimInput_Params params;
	params.InDistToEnemy = InDistToEnemy;
	params.InYaw = InYaw;
	params.InPitch = InPitch;
	params.InRoll = InRoll;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                       
                          
              
                                                      
                                                        
                                                       

void UHiggsBosonComponent::OnTouchInput(float InYaw, float InPitch, float InRoll)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnTouchInput");

	UHiggsBosonComponent_OnTouchInput_Params params;
	params.InYaw = InYaw;
	params.InPitch = InPitch;
	params.InRoll = InRoll;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                          

void UHiggsBosonComponent::OnStopFireEvent()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnStopFireEvent");

	UHiggsBosonComponent_OnStopFireEvent_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                           
                          

void UHiggsBosonComponent::OnStartFireEvent()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnStartFireEvent");

	UHiggsBosonComponent_OnStartFireEvent_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                
                          
              
                                                                            
                                                                            

void UHiggsBosonComponent::OnSkillInteruptVisual(class AActor* InTarget, class AActor* InCauser)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnSkillInteruptVisual");

	UHiggsBosonComponent_OnSkillInteruptVisual_Params params;
	params.InTarget = InTarget;
	params.InCauser = InCauser;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                           
                          
              
                                                                            
                                                                            

void UHiggsBosonComponent::OnSkillEndVisual(class AActor* InTarget, class AActor* InCauser)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnSkillEndVisual");

	UHiggsBosonComponent_OnSkillEndVisual_Params params;
	params.InTarget = InTarget;
	params.InCauser = InCauser;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                          
              
                                                                            
                                                                            

void UHiggsBosonComponent::OnSkillEndTrans(class AActor* InTarget, class AActor* InCauser)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnSkillEndTrans");

	UHiggsBosonComponent_OnSkillEndTrans_Params params;
	params.InTarget = InTarget;
	params.InCauser = InCauser;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                             
                          
              
                                                                            
                                                                            

void UHiggsBosonComponent::OnSkillBeginVisual(class AActor* InTarget, class AActor* InCauser)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnSkillBeginVisual");

	UHiggsBosonComponent_OnSkillBeginVisual_Params params;
	params.InTarget = InTarget;
	params.InCauser = InCauser;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                            
                          
              
                                                                            
                                                                            

void UHiggsBosonComponent::OnSkillBeginTrans(class AActor* InTarget, class AActor* InCauser)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnSkillBeginTrans");

	UHiggsBosonComponent_OnSkillBeginTrans_Params params;
	params.InTarget = InTarget;
	params.InCauser = InCauser;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                   
                          
              
                                                               

void UHiggsBosonComponent::OnRecoilCurveCheckFailed(class AActor* Weapon)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnRecoilCurveCheckFailed");

	UHiggsBosonComponent_OnRecoilCurveCheckFailed_Params params;
	params.Weapon = Weapon;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                           
                          
              
                                                      

void UHiggsBosonComponent::OnPlayerScopeOut(bool bBegan)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnPlayerScopeOut");

	UHiggsBosonComponent_OnPlayerScopeOut_Params params;
	params.bBegan = bBegan;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                          
              
                                                      

void UHiggsBosonComponent::OnPlayerScopeIn(bool bBegan)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnPlayerScopeIn");

	UHiggsBosonComponent_OnPlayerScopeIn_Params params;
	params.bBegan = bBegan;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                          
              
                                                                                         

void UHiggsBosonComponent::OnMyPawnRespawn(class AUAEPlayerController* InPlayerController)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnMyPawnRespawn");

	UHiggsBosonComponent_OnMyPawnRespawn_Params params;
	params.InPlayerController = InPlayerController;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                             
                          
              
                                                                             

void UHiggsBosonComponent::OnKillSomeOneEvent(class AActor* InSomeOne)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnKillSomeOneEvent");

	UHiggsBosonComponent_OnKillSomeOneEvent_Params params;
	params.InSomeOne = InSomeOne;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                      
                          
              
                                                      
                                                        
                                                       

void UHiggsBosonComponent::OnGyroInput(float InYaw, float InPitch, float InRoll)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnGyroInput");

	UHiggsBosonComponent_OnGyroInput_Params params;
	params.InYaw = InYaw;
	params.InPitch = InPitch;
	params.InRoll = InRoll;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                 
                                       
              
                                               
                                                                          

void UHiggsBosonComponent::OnClientAdjustPosition(const struct FVector& NewLoc, ECharacterMoveDragReason Reason)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnClientAdjustPosition");

	UHiggsBosonComponent_OnClientAdjustPosition_Params params;
	params.NewLoc = NewLoc;
	params.Reason = Reason;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                        
                                       
              
                                                     
                                                       
                                                                                           

void UHiggsBosonComponent::OnCapboReturn(int BoCapC, int InBoType, TArray<unsigned char> RetData)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnCapboReturn");

	UHiggsBosonComponent_OnCapboReturn_Params params;
	params.BoCapC = BoCapC;
	params.InBoType = InBoType;
	params.RetData = RetData;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                              
                                       
              
                                                                            
                                                                                             

void UHiggsBosonComponent::OnBulletImpactEvent(class AActor* InCauser, const struct FHitResult& InImpactResult)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.OnBulletImpactEvent");

	UHiggsBosonComponent_OnBulletImpactEvent_Params params;
	params.InCauser = InCauser;
	params.InImpactResult = InImpactResult;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                   
                                          
              
                                                                                

bool UHiggsBosonComponent::IsCharacterOwnerWerewolf()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.IsCharacterOwnerWerewolf");

	UHiggsBosonComponent_IsCharacterOwnerWerewolf_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                                  
                                          
              
                                                                                

bool UHiggsBosonComponent::IsCharacterOwnerButcher()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.IsCharacterOwnerButcher");

	UHiggsBosonComponent_IsCharacterOwnerButcher_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                                
                          

void UHiggsBosonComponent::HandleClientReconnect()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.HandleClientReconnect");

	UHiggsBosonComponent_HandleClientReconnect_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                       
                          

void UHiggsBosonComponent::FlushGameEnd()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.FlushGameEnd");

	UHiggsBosonComponent_FlushGameEnd_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                               
                                                                            
              
                                                                
                                                                
                                                                
                                                                

void UHiggsBosonComponent::Ezio(int Param1, int Param2, int param3, int Param4)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.Ezio");

	UHiggsBosonComponent_Ezio_Params params;
	params.Param1 = Param1;
	params.Param2 = Param2;
	params.param3 = param3;
	params.Param4 = Param4;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                            
                          
              
                                                                               

int UHiggsBosonComponent::EnableTickEncrypt()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.EnableTickEncrypt");

	UHiggsBosonComponent_EnableTickEncrypt_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                                
                          
              
                                                                               

int UHiggsBosonComponent::EnablePeekShootVerify()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.EnablePeekShootVerify");

	UHiggsBosonComponent_EnablePeekShootVerify_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                                      
                          
              
                                                    

void UHiggsBosonComponent::EnableEnhancedDynamicActors(int Index)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.EnableEnhancedDynamicActors");

	UHiggsBosonComponent_EnableEnhancedDynamicActors_Params params;
	params.Index = Index;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                    
                          
              
                                                                    
                                                                                 
                                                                               

int UHiggsBosonComponent::EnableCheckFilesInPakLite(TArray<struct FString> InFiles, int InVerifyCountSinglePass)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.EnableCheckFilesInPakLite");

	UHiggsBosonComponent_EnableCheckFilesInPakLite_Params params;
	params.InFiles = InFiles;
	params.InVerifyCountSinglePass = InVerifyCountSinglePass;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                                     
                          
              
                                                          
                                                          
                                                            
                                                         
                                                     
                                                       
                                                        

void UHiggsBosonComponent::DispatchIntegrityCheckItem(uint32_t PlatID, uint32_t AreaID, uint32_t GameBits, uint32_t Index, int Offset, uint32_t Len, uint32_t Type)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.DispatchIntegrityCheckItem");

	UHiggsBosonComponent_DispatchIntegrityCheckItem_Params params;
	params.PlatID = PlatID;
	params.AreaID = AreaID;
	params.GameBits = GameBits;
	params.Index = Index;
	params.Offset = Offset;
	params.Len = Len;
	params.Type = Type;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                       
                                                                                 
              
                                                                                         
                                                                    
                                                                    
                                                                    
                                                                    
                                                             

void UHiggsBosonComponent::DevPVSCheckClientLocationC2S(class ASTExtraBaseCharacter* PtrOtherCharacter, const struct FVector& D, const struct FVector& A, const struct FVector& V, const struct FVector& C, bool b1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.DevPVSCheckClientLocationC2S");

	UHiggsBosonComponent_DevPVSCheckClientLocationC2S_Params params;
	params.PtrOtherCharacter = PtrOtherCharacter;
	params.D = D;
	params.A = A;
	params.V = V;
	params.C = C;
	params.b1 = b1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                    
                                                                                 
              
                                                                          
                                                                    

void UHiggsBosonComponent::DevPVSCheckClientLocation(class AActor* PtrSimulatedProxy, const struct FVector& D)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.DevPVSCheckClientLocation");

	UHiggsBosonComponent_DevPVSCheckClientLocation_Params params;
	params.PtrSimulatedProxy = PtrSimulatedProxy;
	params.D = D;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                        
                                                                    
              
                                                
                                                                  
                                                

void UHiggsBosonComponent::DevPrintMouke(const struct FString& Param0, float Param1, const struct FString& param3)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.DevPrintMouke");

	UHiggsBosonComponent_DevPrintMouke_Params params;
	params.Param0 = Param0;
	params.Param1 = Param1;
	params.param3 = param3;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                           
                          
              
                                                                

void UHiggsBosonComponent::ControlRoofTouch(int Switch)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ControlRoofTouch");

	UHiggsBosonComponent_ControlRoofTouch_Params params;
	params.Switch = Switch;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                          
              
                                                                

void UHiggsBosonComponent::ControlPalmRest(int Switch)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ControlPalmRest");

	UHiggsBosonComponent_ControlPalmRest_Params params;
	params.Switch = Switch;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                 
                          
              
                                                                
                                                                          
                                                                    
                                                                             
                                                                                    
                                                                                     

void UHiggsBosonComponent::ControlMoveInputRecord(int Switch, float RecordCooldown, int BitmapSize, int MinValidSampleCount, uint32_t InAngleSampleMaxCount, uint32_t InAngleDistributionNum)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ControlMoveInputRecord");

	UHiggsBosonComponent_ControlMoveInputRecord_Params params;
	params.Switch = Switch;
	params.RecordCooldown = RecordCooldown;
	params.BitmapSize = BitmapSize;
	params.MinValidSampleCount = MinValidSampleCount;
	params.InAngleSampleMaxCount = InAngleSampleMaxCount;
	params.InAngleDistributionNum = InAngleDistributionNum;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                          
              
                                                                

void UHiggsBosonComponent::ControlMHActive(int Switch)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ControlMHActive");

	UHiggsBosonComponent_ControlMHActive_Params params;
	params.Switch = Switch;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                
                          
              
                                                          

void UHiggsBosonComponent::Cofew(uint32_t InIter)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.Cofew");

	UHiggsBosonComponent_Cofew_Params params;
	params.InIter = InIter;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                    
                                                       
              
                                                                                

void UHiggsBosonComponent::ClientSwiftHawkWithParams(TArray<unsigned char> Hawks)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ClientSwiftHawkWithParams");

	UHiggsBosonComponent_ClientSwiftHawkWithParams_Params params;
	params.Hawks = Hawks;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                                                       
              
                                                             
                                                         

void UHiggsBosonComponent::ClientSwiftHawk(unsigned char Type, int SequenceID)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ClientSwiftHawk");

	UHiggsBosonComponent_ClientSwiftHawk_Params params;
	params.Type = Type;
	params.SequenceID = SequenceID;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                          
                                                               
              
                                                                                        

void UHiggsBosonComponent::ClientReceiveEx(TArray<unsigned char> RPCConstArray)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ClientReceiveEx");

	UHiggsBosonComponent_ClientReceiveEx_Params params;
	params.RPCConstArray = RPCConstArray;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                     
                          
              
                                                               

void UHiggsBosonComponent::ClientDoJT(bool bDelayUntilShot)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ClientDoJT");

	UHiggsBosonComponent_ClientDoJT_Params params;
	params.bDelayUntilShot = bDelayUntilShot;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                            
                                                       
              
                                                                              
                                                                                

void UHiggsBosonComponent::ClientCloseBaziUI(TArray<struct FBazi> Bazi, TArray<struct FChori> Chori)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ClientCloseBaziUI");

	UHiggsBosonComponent_ClientCloseBaziUI_Params params;
	params.Bazi = Bazi;
	params.Chori = Chori;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                      
                                                       
              
                                                        

void UHiggsBosonComponent::ClientAccom(uint16_t Owea)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.ClientAccom");

	UHiggsBosonComponent_ClientAccom_Params params;
	params.Owea = Owea;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                       
                                                                            
              
                                                

void UHiggsBosonComponent::C2SSendAlert(const struct FString& Param1)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonComponent.C2SSendAlert");

	UHiggsBosonComponent_C2SSendAlert_Params params;
	params.Param1 = Param1;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                         
                                  
              
                                                    

void UHiggsBosonScriptHelper::FileCRCGuard_UnregisterFile(const struct FString& InFilePath)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonScriptHelper.FileCRCGuard_UnregisterFile");

	UHiggsBosonScriptHelper_FileCRCGuard_UnregisterFile_Params params;
	params.InFilePath = InFilePath;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	static auto defaultObj = StaticClass()->GetDefaultObject();
	defaultObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                       
                                  
              
                                                    
                                               
                                                                                

bool UHiggsBosonScriptHelper::FileCRCGuard_RegisterFile(const struct FString& InFilePath, const struct FString& InTag)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.HiggsBosonScriptHelper.FileCRCGuard_RegisterFile");

	UHiggsBosonScriptHelper_FileCRCGuard_RegisterFile_Params params;
	params.InFilePath = InFilePath;
	params.InTag = InTag;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	static auto defaultObj = StaticClass()->GetDefaultObject();
	defaultObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	return params.ReturnValue;
}


                                                          
                           

void UMarginIntervalCharacterTicker::Reset()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.MarginIntervalCharacterTicker.Reset");

	UMarginIntervalCharacterTicker_Reset_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                     
                          
              
                                                                              
                                                     

void USecurityAvatarSystem::OnAvatarRectifyDataChange(class AUAECharacter* CharacterOwner, int ItemId)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.SecurityAvatarSystem.OnAvatarRectifyDataChange");

	USecurityAvatarSystem_OnAvatarRectifyDataChange_Params params;
	params.CharacterOwner = CharacterOwner;
	params.ItemId = ItemId;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                            
                                       
              
                                                                              
                                                     
                                                                           
                                                                           

void USecurityAvatarSystem::OnAvatarEquipped(class AUAECharacter* CharacterOwner, int SlotID, const struct FItemDefineID& NewItemID, const struct FItemDefineID& OldItemID)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.SecurityAvatarSystem.OnAvatarEquipped");

	USecurityAvatarSystem_OnAvatarEquipped_Params params;
	params.CharacterOwner = CharacterOwner;
	params.SlotID = SlotID;
	params.NewItemID = NewItemID;
	params.OldItemID = OldItemID;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                           
                                                                    
              
                                                                        

void USecurityImprisonComp::ReleaseTeammate(uint64_t PlayerUID)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.SecurityImprisonComp.ReleaseTeammate");

	USecurityImprisonComp_ReleaseTeammate_Params params;
	params.PlayerUID = PlayerUID;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                
                                                                    
              
                                                                        
                                                                      

void USecurityImprisonComp::ImprisonmentUIUpdate(uint64_t PlayerUID, bool bIsImprison)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.SecurityImprisonComp.ImprisonmentUIUpdate");

	USecurityImprisonComp_ImprisonmentUIUpdate_Params params;
	params.PlayerUID = PlayerUID;
	params.bIsImprison = bIsImprison;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                
                                                                    
              
                                                                        
                                                                       

void USecurityImprisonComp::ImprisonmentTeammate(uint64_t PlayerUID, bool bIscomplaint)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.SecurityImprisonComp.ImprisonmentTeammate");

	USecurityImprisonComp_ImprisonmentTeammate_Params params;
	params.PlayerUID = PlayerUID;
	params.bIscomplaint = bIscomplaint;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                              
                          
              
                                                                        

void USecurityImprisonComp::ImprisonmentReport(uint64_t PlayerUID)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.SecurityImprisonComp.ImprisonmentReport");

	USecurityImprisonComp_ImprisonmentReport_Params params;
	params.PlayerUID = PlayerUID;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                      
                           

void UTimeIntervalPawnStateHistorySystem::UpdateParams()
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.TimeIntervalPawnStateHistorySystem.UpdateParams");

	UTimeIntervalPawnStateHistorySystem_UpdateParams_Params params;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;
}


                                                                                 
                                        
              
                                                                  
                                                                      
                                                                      
                                                                         
                                                                          
                                                                                

bool UTimeIntervalPawnStateHistorySystem::QueryHistoryMaxVelocity(uint64_t UID, float CenterTime, float MarginTime, float* OutMaxZVelocity, float* OutMaxXYVelocity)
{
	static UFunction *pFunc = nullptr;
	if (!pFunc)
		pFunc  = UObject::FindObject<UFunction>("Function HiggsBoson.TimeIntervalPawnStateHistorySystem.QueryHistoryMaxVelocity");

	UTimeIntervalPawnStateHistorySystem_QueryHistoryMaxVelocity_Params params;
	params.UID = UID;
	params.CenterTime = CenterTime;
	params.MarginTime = MarginTime;

	auto flags = pFunc->FunctionFlags;
	pFunc->FunctionFlags |= 0x400;

	UObject *currentObj = (UObject *) this;
	currentObj->ProcessEvent(pFunc, &params);

	pFunc->FunctionFlags = flags;

	if (OutMaxZVelocity != nullptr)
		*OutMaxZVelocity = params.OutMaxZVelocity;
	if (OutMaxXYVelocity != nullptr)
		*OutMaxXYVelocity = params.OutMaxXYVelocity;

	return params.ReturnValue;
}


}

