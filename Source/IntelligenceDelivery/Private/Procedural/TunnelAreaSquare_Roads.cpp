// Scientific Ways

#include "Procedural/TunnelAreaSquare.h"

void ATunnelAreaSquare::CreateRoads()
{
	const FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	const float TileSize = SquareSize / TileFraction;

	float StraightRoadCoord = RoadInfo.StraightRoadCoord * TileSize;

	FVector StraightRoadStart = FVector(StraightRoadCoord, 0.0f, 0.0f);

	FVector StraightRoadEnd = FVector(StraightRoadCoord, SquareSize, 0.0f);

	FVector LowerRoadStart = FVector(0.0f, RoadInfo.LowerTangentRoadStartEndCoords.X * TileSize, 0.0f);

	FVector LowerRoadEnd = FVector(StraightRoadCoord, RoadInfo.LowerTangentRoadStartEndCoords.Y * TileSize, 0.0f);

	FVector UpperRoadStart = FVector(StraightRoadCoord, RoadInfo.UpperTangentRoadStartEndCoords.X * TileSize, 0.0f);

	FVector UpperRoadEnd = FVector(SquareSize, RoadInfo.UpperTangentRoadStartEndCoords.Y * TileSize, 0.0f);

	if (RoadInfo.bHorizontalOriented)
	{
		Swap(StraightRoadStart.X, StraightRoadStart.Y);
		Swap(StraightRoadEnd.X, StraightRoadEnd.Y);
		Swap(LowerRoadStart.X, LowerRoadStart.Y);
		Swap(LowerRoadEnd.X, LowerRoadEnd.Y);
		Swap(UpperRoadStart.X, UpperRoadStart.Y);
		Swap(UpperRoadEnd.X, UpperRoadEnd.Y);
	}
	DetailActorArray.Add(CreateRoad(StraightRoadStart, StraightRoadEnd, false, RoadInfo.bHorizontalOriented));

	if (RoadInfo.LowerTangentRoadStartEndCoords != INDEX_NONE)
	{
		DetailActorArray.Add(CreateRoad(LowerRoadStart, LowerRoadEnd, true, !RoadInfo.bHorizontalOriented));
	}
	if (RoadInfo.UpperTangentRoadStartEndCoords != INDEX_NONE)
	{
		DetailActorArray.Add(CreateRoad(UpperRoadStart, UpperRoadEnd, true, RoadInfo.bHorizontalOriented));
	}
}

void ATunnelAreaSquare::CreateRoadBlocks()
{
	const float TileSize = SquareSize / TileFraction;

	const FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	const int32& NextResolveDirection = SquareInfo.NextResolveDirection;

	const int32& PreviousResolveDirection = SquareInfo.PreviousResolveDirection;

	const int32& SafeZonePlacementDirection = SquareInfo.SafeZonePlacementDirection;

	const bool bShouldBlockTop = NextResolveDirection != RESOLVE_TOP && PreviousResolveDirection != RESOLVE_BOTTOM && SafeZonePlacementDirection != RESOLVE_TOP;

	const bool bShouldBlockRight = NextResolveDirection != RESOLVE_RIGHT && PreviousResolveDirection != RESOLVE_LEFT && SafeZonePlacementDirection != RESOLVE_RIGHT;

	const bool bShouldBlockBottom = NextResolveDirection != RESOLVE_BOTTOM && PreviousResolveDirection != RESOLVE_TOP && SafeZonePlacementDirection != RESOLVE_BOTTOM;

	const bool bShouldBlockLeft = NextResolveDirection != RESOLVE_LEFT && PreviousResolveDirection != RESOLVE_RIGHT && SafeZonePlacementDirection != RESOLVE_LEFT;

	if (bShouldBlockTop)
	{
		if (RoadInfo.bHorizontalOriented)
		{
			if (RoadInfo.UpperTangentRoadStartEndCoords != INDEX_NONE)
			{
				FRotator OffsetRotation = {0.0f, 180.0f, 0.0f};

				FVector OffsetLocation = {RoadInfo.UpperTangentRoadStartEndCoords.Y * TileSize, SquareSize, 0.0f};

				DetailActorArray.Add(SpawnActorFromDataTable("RoadBlock_Default", FTransform(OffsetRotation, OffsetLocation)));
			}
		}
		else
		{
			FRotator OffsetRotation = {0.0f, 180.0f, 0.0f};

			FVector OffsetLocation = {RoadInfo.StraightRoadCoord * TileSize, SquareSize, 0.0f};

			DetailActorArray.Add(SpawnActorFromDataTable("RoadBlock_Default", FTransform(OffsetRotation, OffsetLocation)));
		}
	}
	if (bShouldBlockRight)
	{
		if (RoadInfo.bHorizontalOriented)
		{
			//if (SquareInfo.bHasSquareRight)
			{
				FRotator OffsetRotation = {0.0f, 90.0f, 0.0f};

				FVector OffsetLocation = {SquareSize, RoadInfo.StraightRoadCoord * TileSize, 0.0f};

				DetailActorArray.Add(SpawnActorFromDataTable("RoadBlock_Default", FTransform(OffsetRotation, OffsetLocation)));
			}
		}
		else
		{
			if (RoadInfo.UpperTangentRoadStartEndCoords != INDEX_NONE)
			{
				FRotator OffsetRotation = {0.0f, 90.0f, 0.0f};

				FVector OffsetLocation = {SquareSize, RoadInfo.UpperTangentRoadStartEndCoords.Y * TileSize, 0.0f};

				DetailActorArray.Add(SpawnActorFromDataTable("RoadBlock_Default", FTransform(OffsetRotation, OffsetLocation)));
			}
		}
	}
	if (bShouldBlockBottom)
	{
		if (RoadInfo.bHorizontalOriented)
		{
			if (RoadInfo.LowerTangentRoadStartEndCoords != INDEX_NONE)
			{
				FVector OffsetLocation = {RoadInfo.LowerTangentRoadStartEndCoords.X * TileSize, 0.0f, 0.0f};

				FRotator OffsetRotation = {0.0f, 0.0f, 0.0f};

				DetailActorArray.Add(SpawnActorFromDataTable("RoadBlock_Default", FTransform(OffsetRotation, OffsetLocation)));
			}
		}
		else
		{
			//if (SquareInfo.bHasSquareBottom)
			{
				FVector OffsetLocation = {RoadInfo.StraightRoadCoord * TileSize, 0.0f, 0.0f};

				FRotator OffsetRotation = {0.0f, 0.0f, 0.0f};

				DetailActorArray.Add(SpawnActorFromDataTable("RoadBlock_Default", FTransform(OffsetRotation, OffsetLocation)));
			}
		}
	}
	if (bShouldBlockLeft)
	{
		if (RoadInfo.bHorizontalOriented)
		{
			//if (SquareInfo.bHasSquareLeft)
			{
				FRotator OffsetRotation = {0.0f, -90.0f, 0.0f};

				FVector OffsetLocation = {0.0f, RoadInfo.StraightRoadCoord * TileSize, 0.0f};

				DetailActorArray.Add(SpawnActorFromDataTable("RoadBlock_Default", FTransform(OffsetRotation, OffsetLocation)));
			}
		}
		else
		{
			if (RoadInfo.LowerTangentRoadStartEndCoords != INDEX_NONE)
			{
				FRotator OffsetRotation = {0.0f, -90.0f, 0.0f};

				FVector OffsetLocation = {0.0f, RoadInfo.LowerTangentRoadStartEndCoords.X * TileSize, 0.0f};

				DetailActorArray.Add(SpawnActorFromDataTable("RoadBlock_Default", FTransform(OffsetRotation, OffsetLocation)));
			}
		}
	}
}

ASplineMeshActor* ATunnelAreaSquare::CreateRoad(const FVector& InStartRelativeLocation, const FVector& InEndRelativeLocation, const bool bTangent, const bool bTangentTurnFromX)
{
	ASplineMeshActor* OutRoadActor = GetWorld()->SpawnActor<ASplineMeshActor>();

	OutRoadActor->GetRootComponent()->SetMobility(EComponentMobility::Movable);

	OutRoadActor->AttachToActor(this, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true));

	USplineMeshComponent* RoadSpline = OutRoadActor->GetSplineMeshComponent();

	RoadSpline->SetStaticMesh(RoadStaticMesh);

	FVector SplineStartPos = InStartRelativeLocation;

	FVector SplineStartTangent = InEndRelativeLocation - InStartRelativeLocation;

	FVector SplineEndPos = InEndRelativeLocation;

	FVector SplineEndTangent = SplineStartTangent;

	FVector2D SplineScale = {ROAD_SCALE, 1.0f};

	if (bTangent)
	{
		if (bTangentTurnFromX)
		{
			SplineStartPos.Z -= 10.0f;

			SplineStartTangent.Y = 0.0f;

			SplineEndTangent.X = 0.0f;
		}
		else
		{
			SplineEndPos.Z -= 10.0f;

			SplineStartTangent.X = 0.0f;

			SplineEndTangent.Y = 0.0f;
		}
	}
	RoadSpline->SetStartScale(SplineScale, false);

	RoadSpline->SetEndScale(SplineScale, false);

	RoadSpline->SetStartAndEnd(SplineStartPos, SplineStartTangent, SplineEndPos, SplineEndTangent);

	return OutRoadActor;
}

void ATunnelAreaSquare::CreateRoadDetailActors()
{
	const float TileSize = SquareSize / TileFraction;

	const float FourthTileSize = TileSize / 4.0f;

	const FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	for (int32 x = 0; x < TileFraction * 4; ++x)
	{
		for (int32 y = 0; y < TileFraction * 4; ++y)
		{
			int32 FourthTileIndex = x * TileFraction * 4 + y;

			// Debug
			/*if (MASK_HasAny(Floor1FourthTileMaskArray[FourthTileIndex], MASK_RoadDetailArea))
			{
				DrawDebugBox(GetWorld(), GetActorLocation() + FVector(x * FourthTileSize, y * FourthTileSize, 500.0f), FVector(FourthTileSize / 2, FourthTileSize / 2, 500.0f), FColor::Green, true);
			}
			if (MASK_HasAny(Floor1FourthTileMaskArray[FourthTileIndex], MASK_WallDetailArea))
			{
				DrawDebugBox(GetWorld(), GetActorLocation() + FVector(x * FourthTileSize, y * FourthTileSize, 500.0f), FVector(FourthTileSize / 2, FourthTileSize / 2, 500.0f), FColor::Red, true);
			}*/
		}
	}
}
