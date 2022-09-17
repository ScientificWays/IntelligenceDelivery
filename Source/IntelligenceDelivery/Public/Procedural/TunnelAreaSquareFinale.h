// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Procedural/TunnelAreaSquare.h"

#include "TunnelAreaSquareFinale.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ATunnelAreaSquareFinale : public ATunnelAreaSquare
{
	GENERATED_BODY()

public:

	ATunnelAreaSquareFinale();

	void Initialize(const FSquareInfo& InSquareInfo) override;

protected:

	void ServerGenerateSquareInfoSpecial() override;

	// Override ATunnelAreaSquare function
	void SetSafeZonePlacementDirection() override { SquareInfo.SafeZonePlacementDirection = INDEX_NONE; };

	// Walls floor and ceiling
	void CreateWallsFloorCeiling() override;

	// Trainstation
	void MarkCorridorsAndRooms() override;

	virtual void CreateTrainstation();

	virtual void CreateTrainstationDetailActors();

	int32 StraightRailwayCoord;

	// Two squares used for trainstation, one with Lower and one with Upper coords
	FIntPoint RailwayCorridorLowerCoords;
	FIntPoint RailwayCorridorUpperCoords;
};
