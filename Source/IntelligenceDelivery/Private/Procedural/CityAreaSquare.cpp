// Scientific Ways

#include "Procedural/CityAreaSquare.h"

#include "Framework/Architect.h"
#include "Framework/IDGameMode.h"

#include "Gameplay/AI/IDNavigationSystem.h"

ACityAreaSquare::ACityAreaSquare()
{
	
}

void ACityAreaSquare::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ACityAreaSquare, SquareInfoCity);
}

FBox ACityAreaSquare::GetSquareBounds() const
{
	const int32& SafeZonePlacementDirection = SquareInfo.SafeZonePlacementDirection;

	FBox OutBounds = Super::GetSquareBounds();

	if (SafeZonePlacementDirection != INDEX_NONE)
	{
		switch (SafeZonePlacementDirection)
		{
			case RESOLVE_TOP:
			{
				OutBounds.Max.Y += 2000.0f;

				break;
			}
			case RESOLVE_RIGHT:
			{
				OutBounds.Max.X += 2000.0f;

				break;
			}
			case RESOLVE_BOTTOM:
			{
				OutBounds.Min.Y -= 2000.0f;

				break;
			}
			case RESOLVE_LEFT:
			{
				OutBounds.Min.X -= 2000.0f;

				break;
			}
		}
	}
	return OutBounds;
}

FTransform ACityAreaSquare::GetBestSafeZoneTransform() const
{
	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	AArchitect* Architect = IDGameMode->GetArchitect();

	const FSquareMapInfo& SquareMapInfo = Architect->GetSquareMapInfo();

	const FCityRoadInfo& RoadInfo = SquareInfoCity.RoadInfo;

	const float TileSize = SquareSize / TileFraction;

	const int32& SafeZonePlacementDirection = SquareInfo.SafeZonePlacementDirection;

	check(SafeZonePlacementDirection != INDEX_NONE);

	FVector SafeZoneOffsetLocation = FVector::ZeroVector;

	FRotator SafeZoneRotation = FRotator::ZeroRotator;

	const bool bHorizontal = SafeZonePlacementDirection == RESOLVE_LEFT || SafeZonePlacementDirection == RESOLVE_RIGHT;

	check(SafeZoneEntranceCoord != INDEX_NONE);

	// Current safe zone rotations
	if (SafeZonePlacementDirection == RESOLVE_TOP)
	{
		SafeZoneOffsetLocation = {SafeZoneEntranceCoord * TileSize, SquareSize, 0.0f};

		SafeZoneRotation = {0.0f, -90.0f, 0.0f};

		if (SquareMapInfo.NextSafezoneCoords == SquareInfo.Coords)
		{
			SafeZoneOffsetLocation.X += TileSize;
		}
	}
	if (SafeZonePlacementDirection == RESOLVE_RIGHT)
	{
		SafeZoneOffsetLocation = {SquareSize, SafeZoneEntranceCoord * TileSize, 0.0f};
	}
	if (SafeZonePlacementDirection == RESOLVE_BOTTOM)
	{
		SafeZoneOffsetLocation = {SafeZoneEntranceCoord * TileSize + SAFEZONE_EXIT_WIDTH, 0.0f, 0.0f};

		SafeZoneRotation = {0.0f, 90.0f, 0.0f};
	}
	if (SafeZonePlacementDirection == RESOLVE_LEFT)
	{
		SafeZoneOffsetLocation = {0.0f, SafeZoneEntranceCoord * TileSize, 0.0f};
	}
	if (SquareMapInfo.NextSafezoneCoords == SquareInfo.Coords)
	{
		if (!bHorizontal)
		{
			SafeZoneRotation.Yaw += 180.0f;
		}
	}
	return FTransform(SafeZoneRotation, SafeZoneOffsetLocation);
}

FVector ACityAreaSquare::GetNavigableCenter() const
{
	FVector OutLocation = GetActorLocation() + FVector(SquareSize / 2, SquareSize / 2, 100.0f);

	UIDNavigationSystem* NavigationSystem = Cast<UIDNavigationSystem>(GetWorld()->GetNavigationSystem());

	check(NavigationSystem);

	FNavLocation NavLocation;

	NavigationSystem->ProjectPointToNavigation(OutLocation, NavLocation);

	return NavLocation.Location;
}

void ACityAreaSquare::Initialize(const FSquareInfo& InSquareInfo)
{
	Super::Initialize(InSquareInfo);

	if (BuildingPlanTable)
	{
		BuildingPlanTable->GetAllRows<FCityBuildingPlan>(FString(), BuildingPlanArray);
	}
	CreateSurface();

	MarkRoads();

	CreateRoadActors();

	CreateBuildings();

	CreateSideWalls();
}

void ACityAreaSquare::ServerGenerateSquareInfoSpecial()
{
	Super::ServerGenerateSquareInfoSpecial();

	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	AArchitect* Architect = IDGameMode->GetArchitect();

	const FSquareMapInfo& SquareMapInfo = Architect->GetSquareMapInfo();

	const TArray<FSquareInfo>& SquareInfoArray = Architect->GetSquareInfoArray();

	const int32 SquareIndex = SquareInfo.Coords.X * SquareMapInfo.Size.Y + SquareInfo.Coords.Y;

	const bool bHasSquareTop = SquareInfo.Coords.Y + 1 < SquareMapInfo.Size.Y;

	ACityAreaSquare* TopAreaSquare = bHasSquareTop ? Cast<ACityAreaSquare>(SquareInfoArray[SquareIndex + 1].AreaSquareActor) : nullptr;

	const bool bHasSquareRight = SquareInfo.Coords.X + 1 < SquareMapInfo.Size.X;

	ACityAreaSquare* RightAreaSquare = bHasSquareRight ? Cast<ACityAreaSquare>(SquareInfoArray[SquareIndex + SquareMapInfo.Size.Y].AreaSquareActor) : nullptr;

	const bool bHasSquareBottom = SquareInfo.Coords.Y > 0;

	ACityAreaSquare* BottomAreaSquare = bHasSquareBottom ? Cast<ACityAreaSquare>(SquareInfoArray[SquareIndex - 1].AreaSquareActor) : nullptr;

	const bool bHasSquareLeft = SquareInfo.Coords.X > 0;

	ACityAreaSquare* LeftAreaSquare = bHasSquareLeft ? Cast<ACityAreaSquare>(SquareInfoArray[SquareIndex - SquareMapInfo.Size.Y].AreaSquareActor) : nullptr;

	FCityRoadInfo& RoadInfo = SquareInfoCity.RoadInfo;

	RoadInfo.TopSideCoord = INDEX_NONE;
	RoadInfo.RightSideCoord = INDEX_NONE;
	RoadInfo.BottomSideCoord = INDEX_NONE;
	RoadInfo.LeftSideCoord = INDEX_NONE;

	FIntPoint CenterCoord = {TileFraction_Rand, TileFraction_Rand};

	TArray<int32*> UnresolvedSideCoords = {&RoadInfo.TopSideCoord, &RoadInfo.RightSideCoord, &RoadInfo.BottomSideCoord, &RoadInfo.LeftSideCoord};

	if (TopAreaSquare)
	{
		UnresolvedSideCoords.Remove(&RoadInfo.TopSideCoord);

		RoadInfo.TopSideCoord = TopAreaSquare->SquareInfoCity.RoadInfo.BottomSideCoord;

		CenterCoord.X = RoadInfo.TopSideCoord;
	}
	if (RightAreaSquare)
	{
		UnresolvedSideCoords.Remove(&RoadInfo.RightSideCoord);

		RoadInfo.RightSideCoord = RightAreaSquare->SquareInfoCity.RoadInfo.LeftSideCoord;

		CenterCoord.Y = RoadInfo.RightSideCoord;
	}
	if (BottomAreaSquare)
	{
		UnresolvedSideCoords.Remove(&RoadInfo.BottomSideCoord);

		RoadInfo.BottomSideCoord = BottomAreaSquare->SquareInfoCity.RoadInfo.TopSideCoord;

		CenterCoord.X = RoadInfo.BottomSideCoord;
	}
	if (LeftAreaSquare)
	{
		UnresolvedSideCoords.Remove(&RoadInfo.LeftSideCoord);

		RoadInfo.LeftSideCoord = LeftAreaSquare->SquareInfoCity.RoadInfo.RightSideCoord;

		CenterCoord.Y = RoadInfo.LeftSideCoord;
	}
	while (UnresolvedSideCoords.Num() > 0)
	{
		int32* SampleCoordPtr = UnresolvedSideCoords[GenerationStream.RandRange(0, UnresolvedSideCoords.Num() - 1)];

		int32 TopBound = CenterCoord.Y;

		int32 RightBound = CenterCoord.X;

		int32 BottomBound = CenterCoord.Y;

		int32 LeftBound = CenterCoord.X;

		if (RoadInfo.TopSideCoord != INDEX_NONE)
		{
			TopBound = TileFraction - 1;
		}
		if (RoadInfo.RightSideCoord != INDEX_NONE)
		{
			RightBound = TileFraction - 1;
		}
		if (RoadInfo.BottomSideCoord != INDEX_NONE)
		{
			BottomBound = 0;
		}
		if (RoadInfo.LeftSideCoord != INDEX_NONE)
		{
			LeftBound = 0;
		}
		TArray<int32> PossibleCoordsHorizontal;

		for (int32 i = LeftBound; i <= RightBound; ++i)
		{
			PossibleCoordsHorizontal.Add(i);
		}
		TArray<int32> PossibleCoordsVertical;

		for (int32 i = BottomBound; i <= TopBound; ++i)
		{
			PossibleCoordsVertical.Add(i);
		}
		if (SampleCoordPtr == &RoadInfo.TopSideCoord)
		{
			if (RoadInfo.LeftSideCoord != INDEX_NONE && RoadInfo.LeftSideCoord < CenterCoord.Y)
			{
				PossibleCoordsHorizontal.Remove(CenterCoord.X - 1);
			}
			if (RoadInfo.RightSideCoord != INDEX_NONE && RoadInfo.RightSideCoord < CenterCoord.Y)
			{
				PossibleCoordsHorizontal.Remove(CenterCoord.X + 1);
			}
			RoadInfo.TopSideCoord = PossibleCoordsHorizontal[GenerationStream.RandRange(0, PossibleCoordsHorizontal.Num() - 1)];
		}
		else if (SampleCoordPtr == &RoadInfo.RightSideCoord)
		{
			if (RoadInfo.BottomSideCoord != INDEX_NONE && RoadInfo.BottomSideCoord < CenterCoord.X)
			{
				PossibleCoordsVertical.Remove(CenterCoord.Y - 1);
			}
			if (RoadInfo.TopSideCoord != INDEX_NONE && RoadInfo.TopSideCoord < CenterCoord.X)
			{
				PossibleCoordsVertical.Remove(CenterCoord.Y + 1);
			}
			RoadInfo.RightSideCoord = PossibleCoordsVertical[GenerationStream.RandRange(0, PossibleCoordsVertical.Num() - 1)];
		}
		else if (SampleCoordPtr == &RoadInfo.BottomSideCoord)
		{
			if (RoadInfo.LeftSideCoord > CenterCoord.Y)
			{
				PossibleCoordsHorizontal.Remove(CenterCoord.X - 1);
			}
			if (RoadInfo.RightSideCoord > CenterCoord.Y)
			{
				PossibleCoordsHorizontal.Remove(CenterCoord.X + 1);
			}
			RoadInfo.BottomSideCoord = PossibleCoordsHorizontal[GenerationStream.RandRange(0, PossibleCoordsHorizontal.Num() - 1)];
		}
		else
		{
			check(SampleCoordPtr == &RoadInfo.LeftSideCoord);

			if (RoadInfo.BottomSideCoord > CenterCoord.X)
			{
				PossibleCoordsVertical.Remove(CenterCoord.Y - 1);
			}
			if (RoadInfo.TopSideCoord > CenterCoord.X)
			{
				PossibleCoordsVertical.Remove(CenterCoord.Y + 1);
			}
			RoadInfo.LeftSideCoord = PossibleCoordsVertical[GenerationStream.RandRange(0, PossibleCoordsVertical.Num() - 1)];
		}
		UnresolvedSideCoords.Remove(SampleCoordPtr);
	}
	{
		if (RoadInfo.TopSideCoord < CenterCoord.X)
		{
			RoadInfo.TopSideLength = TileFraction - RoadInfo.LeftSideCoord;
		}
		else if (RoadInfo.TopSideCoord > CenterCoord.X)
		{
			RoadInfo.TopSideLength = TileFraction - RoadInfo.RightSideCoord;
		}
		else
		{
			RoadInfo.TopSideLength = TileFraction - CenterCoord.Y;
		}
	}
	{
		if (RoadInfo.RightSideCoord < CenterCoord.Y)
		{
			RoadInfo.RightSideLength = TileFraction - RoadInfo.BottomSideCoord;
		}
		else if (RoadInfo.RightSideCoord > CenterCoord.Y)
		{
			RoadInfo.RightSideLength = TileFraction - RoadInfo.TopSideCoord;
		}
		else
		{
			RoadInfo.RightSideLength = TileFraction - CenterCoord.X;
		}
	}
	{
		if (RoadInfo.BottomSideCoord < CenterCoord.X)
		{
			RoadInfo.BottomSideLength = RoadInfo.LeftSideCoord;
		}
		else if (RoadInfo.BottomSideCoord > CenterCoord.X)
		{
			RoadInfo.BottomSideLength = RoadInfo.RightSideCoord;
		}
		else
		{
			RoadInfo.BottomSideLength = CenterCoord.Y;
		}
	}
	{
		if (RoadInfo.LeftSideCoord < CenterCoord.Y)
		{
			RoadInfo.LeftSideLength = RoadInfo.BottomSideCoord;
		}
		else if (RoadInfo.LeftSideCoord > CenterCoord.Y)
		{
			RoadInfo.LeftSideLength = RoadInfo.TopSideCoord;
		}
		else
		{
			RoadInfo.LeftSideLength = CenterCoord.X;
		}
	}
}

void ACityAreaSquare::SetSafeZonePlacementDirection()
{
	Super::SetSafeZonePlacementDirection();

	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	AArchitect* Architect = IDGameMode->GetArchitect();

	const FSquareMapInfo& SquareMapInfo = Architect->GetSquareMapInfo();

	int32& SafeZonePlacementDirection = SquareInfo.SafeZonePlacementDirection;

	if (SquareMapInfo.CurrentSafezoneCoords == SquareInfo.Coords)
	{
		check(SquareInfo.PreviousResolveDirection == INDEX_NONE);

		TArray<int32> PossibleDirections = {RESOLVE_TOP, RESOLVE_LEFT, RESOLVE_BOTTOM};

		PossibleDirections.Remove(SquareInfo.NextResolveDirection);

		check(PossibleDirections.Num());

		SafeZonePlacementDirection = PossibleDirections[GenerationStream.RandRange(0, PossibleDirections.Num() - 1)];
	}
	else if (SquareMapInfo.NextSafezoneCoords == SquareInfo.Coords)
	{
		check(SquareInfo.PreviousResolveDirection != INDEX_NONE);

		// We went bottom and resolved into this square
		if (SquareInfo.PreviousResolveDirection == RESOLVE_BOTTOM)
		{
			SafeZonePlacementDirection = RESOLVE_BOTTOM;
		}
		else if (SquareInfo.PreviousResolveDirection == RESOLVE_TOP)
		{
			SafeZonePlacementDirection = RESOLVE_TOP;
		}
		else
		{
			SafeZonePlacementDirection = RESOLVE_RIGHT;
		}
	}
}

void ACityAreaSquare::MarkArea(FIntPoint InStartCoords, FIntPoint InEndCoords, uint8 InAddMask)
{
	const FIntPoint AreaMin = InStartCoords.ComponentMin(InEndCoords);

	const FIntPoint AreaMax = InStartCoords.ComponentMax(InEndCoords);

	for (int32 x = AreaMin.X; x <= AreaMax.X; ++x)
	{
		for (int32 y = AreaMin.Y; y <= AreaMax.Y; ++y)
		{
			int32 TileIndex = x * TileFraction + y;

			MASK_Add(TileMaskArray[TileIndex], InAddMask);

			if (MASK_HasAny(TileMaskArray[TileIndex], MASK_Road))
			{
				check(!MASK_HasAny(TileMaskArray[TileIndex], MASK_Building));
			}
			if (MASK_HasAny(TileMaskArray[TileIndex], MASK_Building))
			{
				check(!MASK_HasAny(TileMaskArray[TileIndex], MASK_Road));
			}
		}
	}
}
