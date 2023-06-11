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
	int32 Length = 0;

	UPROPERTY(EditDefaultsOnly)
	TArray<FString> TypeVariantArray = TArray<FString>();
};

USTRUCT(BlueprintType)
struct FConnectionData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	FString BaseType = FString();

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	FTransform ActorExtraTransform = FTransform();

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, meta = (Bitmask, BitmaskEnum = "/Script/IntelligenceDelivery.ECorridorConnectionBitmask"))
	uint8 EmptyRequiredBitmask = 0u;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, meta = (Bitmask, BitmaskEnum = "/Script/IntelligenceDelivery.ECorridorConnectionBitmask"))
	uint8 ConnectionRequiredBitmask = 0u;
};

USTRUCT(BlueprintType)
struct FCityRoadInfo
{
	GENERATED_BODY()

	int32 TopSideCoord = 0;
	int32 TopSideLength = 0;
	int32 RightSideCoord = 0;
	int32 RightSideLength = 0;
	int32 BottomSideCoord = 0;
	int32 BottomSideLength = 0;
	int32 LeftSideCoord = 0;
	int32 LeftSideLength = 0;
};

USTRUCT(BlueprintType)
struct FSquareInfoCity
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FCityRoadInfo RoadInfo = FCityRoadInfo();
};

USTRUCT(BlueprintType)
struct FTunnelRoadInfo
{
	GENERATED_BODY()

	bool bHorizontalOriented = false;
	int32 StraightRoadCoord = 0;
	FIntPoint UpperTangentRoadStartEndCoords = FIntPoint();
	FIntPoint LowerTangentRoadStartEndCoords = FIntPoint();
};

USTRUCT(BlueprintType)
struct FCorridorInfo
{
	GENERATED_BODY()

	int32 TopSideFourthCoord = 0;
	bool bTopSideAboveRoad = false;
	int32 RightSideFourthCoord = 0;
	bool bRightSideAboveRoad = false;
	int32 BottomSideFourthCoord = 0;
	bool bBottomSideAboveRoad = false;
	int32 LeftSideFourthCoord = 0;
	bool bLeftSideAboveRoad = false;
};

USTRUCT(BlueprintType)
struct FSquareInfoTunnel
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FTunnelRoadInfo RoadInfo = FTunnelRoadInfo();

	UPROPERTY(BlueprintReadOnly)
	FCorridorInfo CorridorInfo = FCorridorInfo();
};

USTRUCT(BlueprintType)
struct FAreaTypeData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class AAreaSquareBase> AreaSquareClass = nullptr;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class AAreaSquareBase> AreaSquareFinaleClass = nullptr;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	FIntPoint AreaMinMaxSizeX = FIntPoint();

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	FIntPoint AreaMinMaxSizeY = FIntPoint();
};

USTRUCT(BlueprintType)
struct FProceduralActorTypeData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TArray<TSubclassOf<class AGeneratedDetailActor>> ActorVariantArray = TArray<TSubclassOf<class AGeneratedDetailActor>>();
};

USTRUCT(BlueprintType)
struct FSafeZoneActorData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class ASafeZoneActor> SafeZoneClass = nullptr;

	UPROPERTY(EditDefaultsOnly)
	bool bBlockSide = false;

	UPROPERTY(EditDefaultsOnly)
	bool bOnRoad = false;
};

USTRUCT(BlueprintType)
struct FSafeZoneTypeData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TArray<FSafeZoneActorData> SafeZoneActorDataArray = TArray<FSafeZoneActorData>();
};

USTRUCT(BlueprintType)
struct FSquareMapInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FIntPoint Size = FIntPoint();

	UPROPERTY(BlueprintReadOnly)
	FIntPoint CurrentSafezoneCoords = FIntPoint();

	UPROPERTY(BlueprintReadOnly)
	FIntPoint NextSafezoneCoords = FIntPoint();
};

USTRUCT(BlueprintType)
struct FSquareInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	bool bFinale = false;

	UPROPERTY(BlueprintReadOnly)
	FIntPoint Coords = FIntPoint();

	UPROPERTY(BlueprintReadOnly)
	int32 Seed = 0;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<class AAreaSquareBase> AreaSquareActor = nullptr;

	UPROPERTY(BlueprintReadOnly)
	FSafeZoneActorData SafeZoneActorData = FSafeZoneActorData();

	UPROPERTY(BlueprintReadOnly)
	int32 SafeZonePlacementDirection = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 NextResolveDirection = 0;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<class AAreaSquareBase> NextAreaSquare = nullptr;

	UPROPERTY(BlueprintReadOnly)
	int32 PreviousResolveDirection = 0;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<class AAreaSquareBase> PreviousAreaSquare = nullptr;
};
