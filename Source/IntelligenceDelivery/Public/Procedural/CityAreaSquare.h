// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Procedural/AreaSquareBase.h"

#include "CityAreaSquare.generated.h"

#define CITY_BUILDING_FLOOR_MIN			2
#define CITY_BUILDING_FLOOR_MAX			5
#define CITY_BUILDING_BASE_HEIGHT		200.0f
#define CITY_BUILDING_FLOOR_HEIGHT		300.0f

#define SAFEZONE_EXIT_WIDTH				600.0f

#define MASK_Road						(1u << 0)
#define MASK_Building					(1u << 1)

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ACityAreaSquare : public AAreaSquareBase
{
	GENERATED_BODY()

public:

	ACityAreaSquare();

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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UDataTable* BuildingPlanTable;

	TArray<FCityBuildingPlan*> BuildingPlanArray;

	void MarkArea(FIntPoint InStartCoords, FIntPoint InEndCoords, uint8 InAddMask);

	// Surface, roads and walls
	void CreateSurface();

	void MarkRoads();

	void CreateRoadActors();

	void CreateSideWalls();

	// Buildings
	void CreateBuildings();

	void CreateBuilding(const FString& InSampleType, FRotator InRotation, FVector InOffset, FVector InScale);

	int32 SafeZoneEntranceCoord;

	TArray<uint8> TileMaskArray;

	UPROPERTY(ReplicatedUsing = OnRep_SquareInfoSpecial, BlueprintReadOnly)
	FSquareInfoCity SquareInfoCity;
};
