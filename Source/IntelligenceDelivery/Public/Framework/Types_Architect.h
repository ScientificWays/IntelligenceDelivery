// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Architect.generated.h"

DECLARE_MULTICAST_DELEGATE(FProceduralEventSignature);

#define TILE_TopLeft					(1u << 0)
#define TILE_Top						(1u << 1)
#define TILE_TopRight					(1u << 2)
#define TILE_Right						(1u << 3)
#define TILE_BotRight					(1u << 4)
#define TILE_Bottom						(1u << 5)
#define TILE_BottomLeft					(1u << 6)
#define TILE_Left						(1u << 7)

#define SEGMENT_BASE_SIZE				100.0f

#define ROAD_WIDTH						200.0f
#define ROAD_SCALE						10.0f
#define ROAD_SCALED_WIDTH				(ROAD_WIDTH * ROAD_SCALE)

#define FAST_RESOLVE_CHANCE				0.0f

UENUM(BlueprintType, meta = (Bitflags))
enum class ECorridorConnectionBitmask : uint8
{
	TopLeft			UMETA(DisplayName = "TopLeft"),
	Top				UMETA(DisplayName = "Top"),
	TopRight		UMETA(DisplayName = "TopRight"),
	Right			UMETA(DisplayName = "Right"),
	BotRight		UMETA(DisplayName = "BotRight"),
	Bot				UMETA(DisplayName = "Bot"),
	BotLeft			UMETA(DisplayName = "BotLeft"),
	Left			UMETA(DisplayName = "Left")
};
ENUM_CLASS_FLAGS(ECorridorConnectionBitmask);

enum
{
	RESOLVE_TOP = 0,
	RESOLVE_RIGHT = 1,
	RESOLVE_BOTTOM = 2,
	RESOLVE_LEFT = 3
};

USTRUCT(BlueprintType)
struct FCityBuildingPlan : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	int32 Length;

	UPROPERTY(EditDefaultsOnly)
	TArray<FString> TypeVariantArray;
};

USTRUCT(BlueprintType)
struct FConnectionData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FString BaseType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FTransform ActorExtraTransform;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Bitmask, BitmaskEnum = "ECorridorConnectionBitmask"))
	uint8 EmptyRequiredBitmask;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Bitmask, BitmaskEnum = "ECorridorConnectionBitmask"))
	uint8 ConnectionRequiredBitmask;
};

USTRUCT(BlueprintType)
struct FCityRoadInfo
{
	GENERATED_BODY()

	UPROPERTY()
	int32 TopSideCoord;

	UPROPERTY()
	int32 TopSideLength;

	UPROPERTY()
	int32 RightSideCoord;

	UPROPERTY()
	int32 RightSideLength;

	UPROPERTY()
	int32 BottomSideCoord;

	UPROPERTY()
	int32 BottomSideLength;

	UPROPERTY()
	int32 LeftSideCoord;

	UPROPERTY()
	int32 LeftSideLength;
};

USTRUCT(BlueprintType)
struct FSquareInfoCity
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FCityRoadInfo RoadInfo;
};

USTRUCT(BlueprintType)
struct FTunnelRoadInfo
{
	GENERATED_BODY()

	UPROPERTY()
	bool bHorizontalOriented;

	UPROPERTY()
	int32 StraightRoadCoord;

	UPROPERTY()
	FIntPoint UpperTangentRoadStartEndCoords;

	UPROPERTY()
	FIntPoint LowerTangentRoadStartEndCoords;
};

USTRUCT(BlueprintType)
struct FCorridorInfo
{
	GENERATED_BODY()

	UPROPERTY()
	int32 TopSideFourthCoord;

	UPROPERTY()
	bool bTopSideAboveRoad;

	UPROPERTY()
	int32 RightSideFourthCoord;

	UPROPERTY()
	bool bRightSideAboveRoad;

	UPROPERTY()
	int32 BottomSideFourthCoord;

	UPROPERTY()
	bool bBottomSideAboveRoad;

	UPROPERTY()
	int32 LeftSideFourthCoord;

	UPROPERTY()
	bool bLeftSideAboveRoad;
};

USTRUCT(BlueprintType)
struct FSquareInfoTunnel
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FTunnelRoadInfo RoadInfo;

	UPROPERTY(BlueprintReadOnly)
	FCorridorInfo CorridorInfo;
};

USTRUCT(BlueprintType)
struct FAreaTypeData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class AAreaSquareBase> AreaSquareClass;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class AAreaSquareBase> AreaSquareFinaleClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FIntPoint AreaMinMaxSizeX;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FIntPoint AreaMinMaxSizeY;
};

USTRUCT(BlueprintType)
struct FProceduralActorTypeData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TArray<TSubclassOf<class AGeneratedDetailActor>> ActorVariantArray;
};

USTRUCT(BlueprintType)
struct FSafeZoneActorData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class ASafeZoneActor> SafeZoneClass;

	UPROPERTY(EditDefaultsOnly)
	bool bBlockSide;

	UPROPERTY(EditDefaultsOnly)
	bool bOnRoad;
};

USTRUCT(BlueprintType)
struct FSafeZoneTypeData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TArray<FSafeZoneActorData> SafeZoneActorDataArray;
};

USTRUCT(BlueprintType)
struct FSquareMapInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FIntPoint Size;

	UPROPERTY(BlueprintReadOnly)
	FIntPoint CurrentSafezoneCoords;

	UPROPERTY(BlueprintReadOnly)
	FIntPoint NextSafezoneCoords;
};

USTRUCT(BlueprintType)
struct FSquareInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	bool bFinale;

	UPROPERTY(BlueprintReadOnly)
	FIntPoint Coords;

	UPROPERTY(BlueprintReadOnly)
	int32 Seed;

	UPROPERTY(BlueprintReadOnly)
	class AAreaSquareBase* AreaSquareActor;

	UPROPERTY(BlueprintReadOnly)
	FSafeZoneActorData SafeZoneActorData;

	UPROPERTY(BlueprintReadOnly)
	int32 SafeZonePlacementDirection;

	UPROPERTY(BlueprintReadOnly)
	int32 NextResolveDirection;

	UPROPERTY(BlueprintReadOnly)
	class AAreaSquareBase* NextAreaSquare;

	UPROPERTY(BlueprintReadOnly)
	int32 PreviousResolveDirection;

	UPROPERTY(BlueprintReadOnly)
	class AAreaSquareBase* PreviousAreaSquare;
};
