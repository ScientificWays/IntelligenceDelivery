// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Procedural/AreaSquareBase.h"

#include "TunnelAreaSquare.generated.h"

#define DISABLE_CEILING					1

#define WALL_WIDTH						SEGMENT_BASE_SIZE
#define WALL_HEIGHT						1000.0f
#define WALL_SCALE						10.0f
#define WALL_SCALED_WIDTH				(WALL_WIDTH * WALL_SCALE)
#define WALL_ENTRANCE_DEPTH				1
#define WALL_ENTRANCE_BIAS				1
#define WALL_ENTRANCE_BIAS_BRIDGE		2

#define CORRIDOR_HEIGHT					600.0f

#define MASK_Corridor					(1u << 0)
#define MASK_Entrance					(1u << 1)
#define MASK_Room						(1u << 2)
#define MASK_RoomEntrance				(1u << 4)	// Tile in the corridor
#define MASK_Staircase					(1u << 5)
#define MASK_StaircaseEntrance			(1u << 6)	// Tile in the corridor
#define MASK_WallDetailArea				(1u << 7)
#define MASK_FloorDetailArea			(1u << 8)
#define MASK_RoadDetailArea				(1u << 9)

struct FWallRoomData
{
	int32 StraightRoadCoord = INDEX_NONE;

	AGeneratedDetailActor* WallActor = nullptr;

	AGeneratedDetailActor* ForceFieldActor = nullptr;
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ATunnelAreaSquare : public AAreaSquareBase
{
	GENERATED_BODY()

protected:

	static FWallRoomData PlaceholderWallRoomData;

public:

	ATunnelAreaSquare();

	//~ Begin AActor Interface
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//~ End AActor Interface

	FBox GetSquareBounds() const override;

	FTransform GetBestSafeZoneTransform() const override;

	FVector GetNavigableCenter() const override;

	void Initialize(const FSquareInfo& InSquareInfo) override;

protected:

	void ServerGenerateSquareInfoSpecial() override;

	void SetSafeZonePlacementDirection() override;

	UPROPERTY(EditDefaultsOnly)
	UStaticMesh* RoadStaticMesh;

	UPROPERTY(EditDefaultsOnly)
	UStaticMesh* WallStaticMesh;

	// Roads
	virtual void CreateRoads();

	virtual void CreateRoadBlocks();

	ASplineMeshActor* CreateRoad(const FVector& InStartRelativeLocation, const FVector& InEndRelativeLocation, const bool bTangent, const bool bTangentTurnFromX);

	virtual void CreateRoadDetailActors();

	// Corridors
	virtual void UpdateSecondFloorBoolDataFromPreviousSquare();

	virtual void MarkCorridorsAndRooms();

	virtual void MarkCorridorLine(FIntPoint InStartFourthCoords, FIntPoint InEndFourthCoords, const bool bStartEntrance, const bool bEndEntrance, const bool bFirstFloor);

	virtual void MarkRoomArea(FIntPoint InMinRoomAreaCoords, FIntPoint InMaxRoomAreaCoords, const int32 InEntranceDirection, const bool bFirstFloor);

	virtual bool MarkStaircaseTileInArea(FIntPoint InMinRoomAreaCoords, FIntPoint InMaxRoomAreaCoords, FIntPoint& OutStaircaseCoords);

	virtual void HandleBridgeBlockedCorridors();

	virtual void CreateCorridorAndRoomActors(const bool bFirstFloor);

	// Walls floor and ceiling
	virtual void CreateWallsFloorCeiling();

	virtual void CreateStraightWall(const int32 InStraightCoords, const FIntPoint& InStartEndCoords, const bool bHorizontal, const bool bUpperSide, const bool bFirstCorner, const bool bLastCorner, const bool bCreateEntrance, FIntPoint& OutCorridorEntranceCoords = PlaceholderCoords, int32 InActivityBridgeCoords = INDEX_NONE, FIntPoint& OutBridgeEntranceCoords = PlaceholderCoords, FWallRoomData& InOutWallRoomData = PlaceholderWallRoomData);

	virtual void CreateTangentWall(UStaticMesh* InStaticMesh, const FIntPoint& InStartCoords, const FIntPoint& InEndCoords, const bool bUpperSide, const bool bRightSide, const bool bHorizontalOriented);

	virtual void CreateStraightCeiling(const int32 InStraightCoords, const FIntPoint& InStartEndCoords, const bool bHorizontal, FIntPoint InMinMaxOpen);

	virtual void CreateStretchableFloorAndCeiling(const bool bUpperSide);

	// Activities
	virtual void CreateBridgeActivities();

	virtual void CreateRoomActivities();
	
	// Detailing
	virtual void MarkWallDetailing(const FIntPoint& InWallCoords, const bool bHorizontal, const bool bUpperSide, const uint16 InFrontTileMask, const FIntPoint& InFourthLocalRange);

	// Start coords are near straight road, end near tangent road
	FIntPoint BottomLeftCorridorStartCoords;
	FIntPoint BottomLeftCorridorEndCoords;
	bool bBottomLeftCorridorSecondFloor;
	FIntPoint BottomLeftBridgeEntranceCoords;

	FIntPoint BottomRightCorridorStartCoords;
	FIntPoint BottomRightCorridorEndCoords;
	bool bBottomRightCorridorSecondFloor;
	FIntPoint BottomRightBridgeEntranceCoords;

	FIntPoint TopLeftCorridorStartCoords;
	FIntPoint TopLeftCorridorEndCoords;
	bool bTopLeftCorridorSecondFloor;
	FIntPoint TopLeftBridgeEntranceCoords;

	FIntPoint TopRightCorridorStartCoords;
	FIntPoint TopRightCorridorEndCoords;
	bool bTopRightCorridorSecondFloor;
	FIntPoint TopRightBridgeEntranceCoords;

	FWallRoomData LeftWallRoomData;
	FWallRoomData RightWallRoomData;

	TArray<uint16> Floor1FourthTileMaskArray;

	TArray<uint16> Floor2FourthTileMaskArray;

	UPROPERTY(ReplicatedUsing = OnRep_SquareInfoSpecial, BlueprintReadOnly)
	FSquareInfoTunnel SquareInfoTunnel;

	friend class ATunnelAreaSquareFinale;
};
