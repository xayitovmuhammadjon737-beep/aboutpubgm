#pragma once

                                                                                           

namespace SDK
{
                                                           
       
                                                           

                                    
enum class EInterpCurveMode : uint8_t
{
	CIM_Linear = 0,
	CIM_CurveAuto = 1,
	CIM_Constant = 2,
	CIM_CurveUser = 3,
	CIM_CurveBreak = 4,
	CIM_CurveAutoClamped = 5,
	CIM_MAX = 6
};


                                    
enum class ERangeBoundTypes : uint8_t
{
	ERangeBoundTypes__Exclusive = 0,
	ERangeBoundTypes__Inclusive = 1,
	ERangeBoundTypes__Open = 2,
	ERangeBoundTypes__ERangeBoundTypes_MAX = 3
};


                                        
enum class EAutomationEventType : uint8_t
{
	EAutomationEventType__Info = 0,
	EAutomationEventType__Warning = 1,
	EAutomationEventType__Error = 2,
	EAutomationEventType__EAutomationEventType_MAX = 3
};


                                
enum class EMouseCursor : uint8_t
{
	EMouseCursor__None = 0,
	EMouseCursor__Default = 1,
	EMouseCursor__TextEditBeam = 2,
	EMouseCursor__ResizeLeftRight = 3,
	EMouseCursor__ResizeUpDown = 4,
	EMouseCursor__ResizeSouthEast = 5,
	EMouseCursor__ResizeSouthWest = 6,
	EMouseCursor__CardinalCross = 7,
	EMouseCursor__Crosshairs = 8,
	EMouseCursor__Hand = 9,
	EMouseCursor__GrabHand = 10,
	EMouseCursor__GrabHandClosed = 11,
	EMouseCursor__SlashedCircle = 12,
	EMouseCursor__EyeDropper = 13,
	EMouseCursor__EMouseCursor_MAX = 14
};


                                      
enum class ELifetimeCondition : uint8_t
{
	COND_None = 0,
	COND_InitialOnly = 1,
	COND_OwnerOnly = 2,
	COND_SkipOwner = 3,
	COND_SimulatedOnly = 4,
	COND_AutonomousOnly = 5,
	COND_SimulatedOrPhysics = 6,
	COND_InitialOrOwner = 7,
	COND_Custom = 8,
	COND_ReplayOrOwner = 9,
	COND_ReplayOnly = 10,
	COND_SimulatedOnlyNoReplay = 11,
	COND_SimulatedOrPhysicsNoReplay = 12,
	COND_SkipReplay = 13,
	COND_Max = 14
};


                         
enum class EUnit : uint8_t
{
	EUnit__Micrometers = 0,
	EUnit__Millimeters = 1,
	EUnit__Centimeters = 2,
	EUnit__Meters = 3,
	EUnit__Kilometers = 4,
	EUnit__Inches = 5,
	EUnit__Feet = 6,
	EUnit__Yards = 7,
	EUnit__Miles = 8,
	EUnit__Lightyears = 9,
	EUnit__Degrees = 10,
	EUnit__Radians = 11,
	EUnit__MetersPerSecond = 12,
	EUnit__KilometersPerHour = 13,
	EUnit__MilesPerHour = 14,
	EUnit__Celsius = 15,
	EUnit__Farenheit = 16,
	EUnit__Kelvin = 17,
	EUnit__Micrograms = 18,
	EUnit__Milligrams = 19,
	EUnit__Grams = 20,
	EUnit__Kilograms = 21,
	EUnit__MetricTons = 22,
	EUnit__Ounces = 23,
	EUnit__Pounds = 24,
	EUnit__Stones = 25,
	EUnit__Newtons = 26,
	EUnit__PoundsForce = 27,
	EUnit__KilogramsForce = 28,
	EUnit__Hertz = 29,
	EUnit__Kilohertz = 30,
	EUnit__Megahertz = 31,
	EUnit__Gigahertz = 32,
	EUnit__RevolutionsPerMinute = 33,
	EUnit__Bytes = 34,
	EUnit__Kilobytes = 35,
	EUnit__Megabytes = 36,
	EUnit__Gigabytes = 37,
	EUnit__Terabytes = 38,
	EUnit__Lumens = 39,
	EUnit__Milliseconds = 40,
	EUnit__Seconds = 41,
	EUnit__Minutes = 42,
	EUnit__Hours = 43,
	EUnit__Days = 44,
	EUnit__Months = 45,
	EUnit__Years = 46,
	EUnit__Multiplier = 47,
	EUnit__Percentage = 48,
	EUnit__Unspecified = 49,
	EUnit__EUnit_MAX = 50
};


                                
enum class EPixelFormat : uint8_t
{
	PF_Unknown = 0,
	PF_A32B32G32R32F = 1,
	PF_B8G8R8A8 = 2,
	PF_G8 = 3,
	PF_G16 = 4,
	PF_DXT1 = 5,
	PF_DXT3 = 6,
	PF_DXT5 = 7,
	PF_UYVY = 8,
	PF_FloatRGB = 9,
	PF_FloatRGBA = 10,
	PF_DepthStencil = 11,
	PF_ShadowDepth = 12,
	PF_R32_FLOAT = 13,
	PF_G16R16 = 14,
	PF_G16R16F = 15,
	PF_G16R16F_FILTER = 16,
	PF_G32R32F = 17,
	PF_A2B10G10R10 = 18,
	PF_A16B16G16R16 = 19,
	PF_D24 = 20,
	PF_R16F = 21,
	PF_R16F_FILTER = 22,
	PF_BC5 = 23,
	PF_V8U8 = 24,
	PF_A1 = 25,
	PF_FloatR11G11B10 = 26,
	PF_A8 = 27,
	PF_R32_UINT = 28,
	PF_R32_SINT = 29,
	PF_PVRTC2 = 30,
	PF_PVRTC4 = 31,
	PF_R16_UINT = 32,
	PF_R16_SINT = 33,
	PF_R16G16B16A16_UINT = 34,
	PF_R16G16B16A16_SINT = 35,
	PF_R5G6B5_UNORM = 36,
	PF_R8G8B8A8 = 37,
	PF_A8R8G8B8 = 38,
	PF_BC4 = 39,
	PF_R8G8 = 40,
	PF_ATC_RGB = 41,
	PF_ATC_RGBA_E = 42,
	PF_ATC_RGBA_I = 43,
	PF_X24_G8 = 44,
	PF_ETC1 = 45,
	PF_ETC2_RGB = 46,
	PF_ETC2_RGBA = 47,
	PF_R32G32B32A32_UINT = 48,
	PF_R16G16_UINT = 49,
	PF_ASTC_4x4 = 50,
	PF_ASTC_6x6 = 51,
	PF_ASTC_8x8 = 52,
	PF_ASTC_10x10 = 53,
	PF_ASTC_12x12 = 54,
	PF_BC6H = 55,
	PF_BC7 = 56,
	PF_R8_UINT = 57,
	PF_L8 = 58,
	PF_XGXR8 = 59,
	PF_R8G8B8A8_UINT = 60,
	PF_R8G8B8A8_SNORM = 61,
	PF_ETC2_R11 = 62,
	PF_ETC2_SIGNED_R11 = 63,
	PF_ETC2_RG11 = 64,
	PF_ETC2_SIGNED_RG11 = 65,
	PF_ETC2_RGB_PUNCHTHROUGH_ALPHA1 = 66,
	PF_R8 = 67,
	PF_MAX_ = 68
};


                         
enum class EAxis : uint8_t
{
	EAxis__None = 0,
	EAxis__X = 1,
	EAxis__Y = 2,
	EAxis__Z = 3,
	EAxis__EAxis_MAX = 4
};


                             
enum class ELogTimes : uint8_t
{
	ELogTimes__None = 0,
	ELogTimes__UTC = 1,
	ELogTimes__SinceGStartTime = 2,
	ELogTimes__Local = 3,
	ELogTimes__ELogTimes_MAX = 4
};


                              
enum class ESearchDir : uint8_t
{
	ESearchDir__FromStart = 0,
	ESearchDir__FromEnd = 1,
	ESearchDir__ESearchDir_MAX = 2
};


                               
enum class ESearchCase : uint8_t
{
	ESearchCase__CaseSensitive = 0,
	ESearchCase__IgnoreCase = 1,
	ESearchCase__ESearchCase_MAX = 2
};



                                                           
                
                                                           

                                               
         
struct FJoinabilitySettings
{
	struct FName SessionName;                                                    
	bool bPublicSearchable;                                                    
	bool bAllowInvites;                                                    
	bool bJoinViaPresence;                                                    
	bool bJoinViaPresenceFriendsOnly;                                                    
	int MaxPlayers;                                                    
	int MaxPartySize;                                                    
	unsigned char UnknownData00[0x4];                                
};

                                              
         
struct FUniqueNetIdWrapper
{
	unsigned char UnknownData00[0x1];                                
};

                                
         
struct FGuid
{
	int A;                                                                    
	int B;                                                                    
	int C;                                                                    
	int D;                                                                    
};

                                  
         
struct FVector
{
	float X;                                                                                      
	float Y;                                                                                      
	float Z;                                                                                      

        inline FVector():X(0), Y(0), Z(0)
        {
        }

        inline FVector(float x, float y, float z):X(x), Y(y), Z(z)
        {
        }

        __forceinline FVector operator-(const FVector & V)
        {
            return FVector(X - V.X, Y - V.Y, Z - V.Z);
        }

        __forceinline FVector operator+(const FVector & V)
        {
            return FVector(X + V.X, Y + V.Y, Z + V.Z);
        }

        __forceinline FVector operator*(float Scale)const
        {
            return FVector(X * Scale, Y * Scale, Z * Scale);
        }

        __forceinline FVector operator/(float Scale)const
        {
            const float RScale = 1.f / Scale;
              return FVector(X * RScale, Y * RScale, Z * RScale);
        }

        __forceinline FVector operator+(float A)const
        {
            return FVector(X + A, Y + A, Z + A);
        }

        __forceinline FVector operator-(float A)const
        {
            return FVector(X - A, Y - A, Z - A);
        }

        __forceinline FVector operator*(const FVector & V)const
        {
            return FVector(X * V.X, Y * V.Y, Z * V.Z);
        }

        __forceinline FVector operator/(const FVector & V)const
        {
            return FVector(X / V.X, Y / V.Y, Z / V.Z);
        }

        __forceinline float operator|(const FVector & V) const
        {
            return X * V.X + Y * V.Y + Z * V.Z;
        }

        __forceinline float operator^(const FVector & V) const
        {
            return X * V.Y - Y * V.X - Z * V.Z;
        }

        __forceinline FVector & operator+=(const FVector & v)
        {
            X += v.X;
            Y += v.Y;
            Z += v.Z;
            return *this;
        }

        __forceinline FVector & operator-=(const FVector & v)
        {
            X -= v.X;
            Y -= v.Y;
            Z -= v.Z;
            return *this;
        }

        __forceinline FVector & operator*=(const FVector & v)
        {
            X *= v.X;
            Y *= v.Y;
            Z *= v.Z;
            return *this;
        }

        __forceinline FVector & operator/=(const FVector & v)
        {
            X /= v.X;
            Y /= v.Y;
            Z /= v.Z;
            return *this;
        }

        __forceinline bool operator==(const FVector & src)const
        {
            return (src.X == X) && (src.Y == Y) && (src.Z == Z);
        }

        __forceinline bool operator!=(const FVector & src)const
        {
            return (src.X != X) || (src.Y != Y) || (src.Z != Z);
        }

        __forceinline float Distance(FVector PE_Result)
        {
            return float (sqrtf(powf(PE_Result.X - X, 2.0) + powf(PE_Result.Y - Y, 2.0) + powf(PE_Result.Z - Z, 2.0)));
        }

        static float Distance(FVector a, FVector PE_Result)
        {
            FVector v = { a.X - PE_Result.X, a.Y - PE_Result.Y, a.Z - PE_Result.Z };
            return sqrt(v.X * v.X + v.Y * v.Y + v.Z * v.Z);
        }

        __forceinline float Size() const
        {
            return sqrt(X * X + Y * Y + Z * Z);
        }

        __forceinline float Size2D() const
        {
            return sqrt(X * X + Y * Y);
        }

        __forceinline float SizeSquared() const
        {
            return X * X + Y * Y + Z * Z;
        }

        __forceinline float SizeSquared2D() const
        {
            return X * X + Y * Y;
        }

        __forceinline float Dot(const FVector & vOther) const
        {
            const FVector & a = *this;
              return (a.X * vOther.X + a.Y * vOther.Y + a.Z * vOther.Z);
        }

        __forceinline FVector Normalize()
        {
            FVector vector;
            float length = this->Size();

            if (length != 0)
            {
                vector.X = X / length;
                vector.Y = Y / length;
                vector.Z = Z / length;
            }
            else
                vector.X = vector.Y = 0.0f;
            vector.Z = 1.0f;

            return vector;
        }

};

                                   
         
struct alignas(16) FVector4
{
	float X;                                                                                      
	float Y;                                                                                      
	float Z;                                                                                      
	float W;                                                                                      
};

                                    
         
struct FVector2D
{
	float X;                                                                                      
	float Y;                                                                                      

	inline FVector2D()
			: X(0), Y(0)
			{ }

	inline FVector2D(float x, float y)
			: X(x),
			Y(y)
			{ }

	static float Distance(const FVector2D& a, const FVector2D& PE_Result)
			{
				return sqrt(pow(PE_Result.X - a.X, 2) + pow(PE_Result.Y - a.Y, 2));
			}

};

                                      
         
struct FTwoVectors
{
	struct FVector v1;                                                                     
	struct FVector v2;                                                                     
};

                                 
                           
struct alignas(16) FPlane : public FVector
{
	float W;                                                                                      
};

                                   
         
struct FRotator
{
	float Pitch;                                                                                      
	float Yaw;                                                                                      
	float Roll;                                                                                      
};

                                
         
struct alignas(16) FQuat
{
	float X;                                                                                      
	float Y;                                                                                      
	float Z;                                                                                      
	float W;                                                                                      
};

                                        
         
struct FPackedNormal
{
	unsigned char X;                                                                    
	unsigned char Y;                                                                    
	unsigned char Z;                                                                    
	unsigned char W;                                                                    
};

                                          
         
struct FPackedRGB10A2N
{
	int Packed;                                                                    
};

                                         
         
struct FPackedRGBA16N
{
	int XY;                                                                    
	int ZW;                                                                    
};

                                    
         
struct FIntPoint
{
	int X;                                                                                      
	int Y;                                                                                      
};

                                     
         
struct FIntVector
{
	int X;                                                                                      
	int Y;                                                                                      
	int Z;                                                                                      
};

                                 
         
struct FColor
{
	unsigned char B;                                                                                      
	unsigned char G;                                                                                      
	unsigned char R;                                                                                      
	unsigned char A;                                                                                      
};

                                       
         
struct FLinearColor
{
	float R;                                                                                      
	float G;                                                                                      
	float B;                                                                                      
	float A;                                                                                      

	inline FLinearColor()
			: R(0), G(0), B(0), A(0)
			{ }

	inline FLinearColor(float r, float g, float b, float a)
			: R(r),
			G(g),
			B(b),
			A(a)
			{ }

};

                               
         
struct FBox
{
	struct FVector Min;                                                                     
	struct FVector Max;                                                                     
	unsigned char IsValid;                                                    
	unsigned char UnknownData00[0x3];                                
};

                                 
         
struct FBox2D
{
	struct FVector2D Min;                                                                     
	struct FVector2D Max;                                                                     
	unsigned char bIsValid;                                                    
	unsigned char UnknownData00[0x3];                                
};

                                           
         
struct FBoxSphereBounds
{
	struct FVector Origin;                                                                     
	struct FVector BoxExtent;                                                                     
	float SphereRadius;                                                                                      
};

                                       
         
struct FOrientedBox
{
	struct FVector Center;                                                   
	struct FVector AxisX;                                                   
	struct FVector AxisY;                                                   
	struct FVector AxisZ;                                                   
	float ExtentX;                                                                    
	float ExtentY;                                                                    
	float ExtentZ;                                                                    
};

                                  
         
struct FMatrix
{
	struct FPlane XPlane;                                                                     
	struct FPlane YPlane;                                                                     
	struct FPlane ZPlane;                                                                     
	struct FPlane WPlane;                                                                     
};

                                                 
         
struct FInterpCurvePointFloat
{
	float InVal;                                                                            
	float OutVal;                                                                            
	float ArriveTangent;                                                                            
	float LeaveTangent;                                                                            
	TEnumAsByte<enum EInterpCurveMode> InterpMode;                                                                            
	unsigned char UnknownData00[0x3];                                
};

                                            
         
struct FInterpCurveFloat
{
	TArray<struct FInterpCurvePointFloat> Points;                                                            
	bool bIsLooped;                                                                            
	unsigned char UnknownData00[0x3];                                
	float LoopKeyOffset;                                                                            
};

                                                    
         
struct FInterpCurvePointVector2D
{
	float InVal;                                                                            
	struct FVector2D OutVal;                                                           
	struct FVector2D ArriveTangent;                                                           
	struct FVector2D LeaveTangent;                                                           
	TEnumAsByte<enum EInterpCurveMode> InterpMode;                                                                            
	unsigned char UnknownData00[0x3];                                
};

                                               
         
struct FInterpCurveVector2D
{
	TArray<struct FInterpCurvePointVector2D> Points;                                                            
	bool bIsLooped;                                                                            
	unsigned char UnknownData00[0x3];                                
	float LoopKeyOffset;                                                                            
};

                                                  
         
struct FInterpCurvePointVector
{
	float InVal;                                                                            
	struct FVector OutVal;                                                           
	struct FVector ArriveTangent;                                                           
	struct FVector LeaveTangent;                                                           
	TEnumAsByte<enum EInterpCurveMode> InterpMode;                                                                            
	unsigned char UnknownData00[0x3];                                
};

                                             
         
struct FInterpCurveVector
{
	TArray<struct FInterpCurvePointVector> Points;                                                            
	bool bIsLooped;                                                                            
	unsigned char UnknownData00[0x3];                                
	float LoopKeyOffset;                                                                            
};

                                                
         
struct FInterpCurvePointQuat
{
	float InVal;                                                                            
	unsigned char UnknownData00[0xC];                                
	struct FQuat OutVal;                                                           
	struct FQuat ArriveTangent;                                                           
	struct FQuat LeaveTangent;                                                           
	TEnumAsByte<enum EInterpCurveMode> InterpMode;                                                                            
	unsigned char UnknownData01[0xF];                                
};

                                           
         
struct FInterpCurveQuat
{
	TArray<struct FInterpCurvePointQuat> Points;                                                            
	bool bIsLooped;                                                                            
	unsigned char UnknownData00[0x3];                                
	float LoopKeyOffset;                                                                            
};

                                                      
         
struct FInterpCurvePointTwoVectors
{
	float InVal;                                                                            
	struct FTwoVectors OutVal;                                                           
	struct FTwoVectors ArriveTangent;                                                           
	struct FTwoVectors LeaveTangent;                                                           
	TEnumAsByte<enum EInterpCurveMode> InterpMode;                                                                            
	unsigned char UnknownData00[0x3];                                
};

                                                 
         
struct FInterpCurveTwoVectors
{
	TArray<struct FInterpCurvePointTwoVectors> Points;                                                            
	bool bIsLooped;                                                                            
	unsigned char UnknownData00[0x3];                                
	float LoopKeyOffset;                                                                            
};

                                                       
         
struct FInterpCurvePointLinearColor
{
	float InVal;                                                                            
	struct FLinearColor OutVal;                                                           
	struct FLinearColor ArriveTangent;                                                           
	struct FLinearColor LeaveTangent;                                                           
	TEnumAsByte<enum EInterpCurveMode> InterpMode;                                                                            
	unsigned char UnknownData00[0x3];                                
};

                                                  
         
struct FInterpCurveLinearColor
{
	TArray<struct FInterpCurvePointLinearColor> Points;                                                            
	bool bIsLooped;                                                                            
	unsigned char UnknownData00[0x3];                                
	float LoopKeyOffset;                                                                            
};

                                     
         
struct alignas(16) FTransform
{
	struct FQuat Rotation;                                                                     
	struct FVector Translation;                                                                     
	unsigned char UnknownData00[0x4];                                
	struct FVector Scale3D;                                                                     
	unsigned char UnknownData01[0x4];                                
};

                                        
         
struct FRandomStream
{
	int InitialSeed;                                                                                      
	int Seed;                                                    
};

                                    
         
struct FDateTime
{
	unsigned char UnknownData00[0x8];                                
};

                                    
         
struct FTimespan
{
	unsigned char UnknownData00[0x8];                                
};

                                          
         
struct FSoftObjectPath
{
	struct FName AssetPathName;                                                    
	struct FString SubPathString;                                    
};

                                         
                           
struct FSoftClassPath : public FSoftObjectPath
{

};

                                            
         
struct FPrimaryAssetType
{
	struct FName Name;                                                                            
};

                                          
         
struct FPrimaryAssetId
{
	struct FPrimaryAssetType PrimaryAssetType;                                           
	struct FName PrimaryAssetName;                                                                            
};

                                          
         
struct FFallbackStruct
{
	unsigned char UnknownData00[0x1];                                
};

                                           
         
struct FFloatRangeBound
{
	TEnumAsByte<enum ERangeBoundTypes> Type;                                                                            
	unsigned char UnknownData00[0x3];                                
	float Value;                                                                            
};

                                      
         
struct FFloatRange
{
	struct FFloatRangeBound LowerBound;                                           
	struct FFloatRangeBound UpperBound;                                           
};

                                           
         
struct FInt32RangeBound
{
	TEnumAsByte<enum ERangeBoundTypes> Type;                                                                            
	unsigned char UnknownData00[0x3];                                
	int Value;                                                                            
};

                                      
         
struct FInt32Range
{
	struct FInt32RangeBound LowerBound;                                           
	struct FInt32RangeBound UpperBound;                                           
};

                                         
         
struct FFloatInterval
{
	float Min;                                                          
	float Max;                                                          
};

                                         
         
struct FInt32Interval
{
	int Min;                                                          
	int Max;                                                          
};

                                           
         
struct FAutomationEvent
{
	EAutomationEventType Type;                                                    
	unsigned char UnknownData00[0x7];                                
	struct FString Message;                                    
	struct FString Context;                                    
	struct FString Filename;                                    
	int LineNumber;                                                    
	unsigned char UnknownData01[0x4];                                
	struct FDateTime TimeStamp;                  
};

}

