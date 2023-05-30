// Scientific Ways

#include "Procedural/CityAreaSquare.h"

void ACityAreaSquare::CreateSurface()
{
	const float TileSize = SquareSize / TileFraction;

	const FCityRoadInfo& RoadInfo = SquareInfoCity.RoadInfo;

	FVector LocationStart = FVector::ZeroVector;

	FVector LocationEnd = {SquareSize, SquareSize, 0.0f};

	FVector ActorScale = {(LocationEnd.X - LocationStart.X) / SEGMENT_BASE_SIZE, (LocationEnd.Y - LocationStart.Y) / SEGMENT_BASE_SIZE, 1.0f};

	DetailActorArray.Add(SpawnActorFromDataTable(TEXT("FloorStretchable_Default"), FTransform(FRotator::ZeroRotator, LocationStart, ActorScale)));
}

void ACityAreaSquare::MarkRoads()
{
	const float TileSize = SquareSize / TileFraction;

	const FCityRoadInfo& RoadInfo = SquareInfoCity.RoadInfo;

	check(RoadInfo.TopSideCoord != INDEX_NONE);
	check(RoadInfo.RightSideCoord != INDEX_NONE);
	check(RoadInfo.BottomSideCoord != INDEX_NONE);
	check(RoadInfo.LeftSideCoord != INDEX_NONE);

	TileMaskArray.Init(MASK_None, TileFraction * TileFraction);

	MarkArea({RoadInfo.TopSideCoord, TileFraction - RoadInfo.TopSideLength}, {RoadInfo.TopSideCoord, TileFraction - 1}, MASK_Road);

	MarkArea({TileFraction - RoadInfo.RightSideLength, RoadInfo.RightSideCoord}, {TileFraction - 1, RoadInfo.RightSideCoord}, MASK_Road);

	MarkArea({RoadInfo.BottomSideCoord, 0}, {RoadInfo.BottomSideCoord, RoadInfo.BottomSideLength}, MASK_Road);

	MarkArea({0, RoadInfo.LeftSideCoord}, {RoadInfo.LeftSideLength, RoadInfo.LeftSideCoord}, MASK_Road);
}

void ACityAreaSquare::CreateRoadActors()
{
	const float TileSize = SquareSize / TileFraction;

	const FCityRoadInfo& RoadInfo = SquareInfoCity.RoadInfo;

	const int32& TopSideRoadCoord = RoadInfo.TopSideCoord;

	const int32& RightSideRoadCoord = RoadInfo.RightSideCoord;

	const int32& BottomSideRoadCoord = RoadInfo.BottomSideCoord;

	const int32& LeftSideRoadCoord = RoadInfo.LeftSideCoord;

	for (int32 x = 0; x < TileFraction; ++x)
	{
		for (int32 y = 0; y < TileFraction; ++y)
		{
			int32 TileIndex = x * TileFraction + y;

			if (MASK_HasAny(TileMaskArray[TileIndex], MASK_Road))
			{
				uint8 ConnectionBitmask = 0u;

				// Top
				if (y == TileFraction - 1 ? x == TopSideRoadCoord
					: TileMaskArray.IsValidIndex(TileIndex + 1) && MASK_HasAny(TileMaskArray[TileIndex + 1], MASK_Road))
				{
					MASK_Add(ConnectionBitmask, TILE_Top);
				}
				// Bottom
				if (y == 0 ? x == BottomSideRoadCoord
					: TileMaskArray.IsValidIndex(TileIndex - 1) && MASK_HasAny(TileMaskArray[TileIndex - 1], MASK_Road))
				{
					MASK_Add(ConnectionBitmask, TILE_Bottom);
				}
				// Right
				if (x == TileFraction - 1 ? y == RightSideRoadCoord
					: TileMaskArray.IsValidIndex(TileIndex + TileFraction) && MASK_HasAny(TileMaskArray[TileIndex + TileFraction], MASK_Road))
				{
					MASK_Add(ConnectionBitmask, TILE_Right);
				}
				// Left
				if (x == 0 ? y == LeftSideRoadCoord
					: TileMaskArray.IsValidIndex(TileIndex - TileFraction) && MASK_HasAny(TileMaskArray[TileIndex - TileFraction], MASK_Road))
				{
					MASK_Add(ConnectionBitmask, TILE_Left);
				}
				for (const FConnectionData* ConnectionData : ConnectionDataArray)
				{
					if (MASK_HasAll(ConnectionBitmask, ConnectionData->ConnectionRequiredBitmask) && MASK_HasAll(~ConnectionBitmask, ConnectionData->EmptyRequiredBitmask))
					{
						FTransform SegmentTransform = ConnectionData->ActorExtraTransform;

						SegmentTransform.AddToTranslation({x * TileSize + TileSize / 2, y * TileSize + TileSize / 2, 0.0f});

						DetailActorArray.Add(SpawnActorFromDataTable(FName("Road" + ConnectionData->BaseType + "_Default"), SegmentTransform));

						break;
					}
				}
			}
		}
	}
}

void ACityAreaSquare::CreateSideWalls()
{
	const float TileSize = SquareSize / TileFraction;

	const FCityRoadInfo& RoadInfo = SquareInfoCity.RoadInfo;

	const int32& NextResolveDirection = SquareInfo.NextResolveDirection;

	const int32& PreviousResolveDirection = SquareInfo.PreviousResolveDirection;

	const bool bShouldBlockTop = NextResolveDirection != RESOLVE_TOP && PreviousResolveDirection != RESOLVE_BOTTOM;

	const bool bShouldBlockRight = NextResolveDirection != RESOLVE_RIGHT && PreviousResolveDirection != RESOLVE_LEFT;

	const bool bShouldBlockBottom = NextResolveDirection != RESOLVE_BOTTOM && PreviousResolveDirection != RESOLVE_TOP;

	const bool bShouldBlockLeft = NextResolveDirection != RESOLVE_LEFT && PreviousResolveDirection != RESOLVE_RIGHT;

	TArray<int32> PossibleEntranceCoords;

	SafeZoneEntranceCoord = INDEX_NONE;

	if (bShouldBlockTop)
	{
		if (SquareInfo.SafeZonePlacementDirection == RESOLVE_TOP)
		{
			if (SquareInfo.SafeZoneActorData.bOnRoad)
			{
				SafeZoneEntranceCoord = RoadInfo.TopSideCoord;
			}
			else
			{
				PossibleEntranceCoords.Empty(TileFraction);

				for (int32 i = 0; i < TileFraction; ++i)
				{
					PossibleEntranceCoords.Add(i);
				}
				PossibleEntranceCoords.Remove(RoadInfo.TopSideCoord);

				SafeZoneEntranceCoord = PossibleEntranceCoords[GenerationStream.RandRange(0, PossibleEntranceCoords.Num() - 1)];
			}
		}
		for (int32 i = 0; i < TileFraction; ++i)
		{
			const FName WallType = (!SquareInfo.SafeZoneActorData.bBlockSide && SquareInfo.SafeZonePlacementDirection == RESOLVE_TOP && i == SafeZoneEntranceCoord)
				? TEXT("WallStraight_Entrance") : TEXT("WallStraight_Default");

			FVector WallOffset = {i * TileSize, SquareSize, 0.0f};

			DetailActorArray.Add(SpawnActorFromDataTable(WallType, FTransform(FRotator(0.0f, 0.0f, 0.0f), WallOffset, {1.0f, -1.0f, 1.0f})));
		}
	}
	if (bShouldBlockRight)
	{
		if (SquareInfo.SafeZonePlacementDirection == RESOLVE_RIGHT)
		{
			if (SquareInfo.SafeZoneActorData.bOnRoad)
			{
				SafeZoneEntranceCoord = RoadInfo.RightSideCoord;
			}
			else
			{
				PossibleEntranceCoords.Empty(TileFraction);

				for (int32 i = 0; i < TileFraction; ++i)
				{
					PossibleEntranceCoords.Add(i);
				}
				PossibleEntranceCoords.Remove(RoadInfo.RightSideCoord);

				SafeZoneEntranceCoord = PossibleEntranceCoords[GenerationStream.RandRange(0, PossibleEntranceCoords.Num() - 1)];
			}
		}
		for (int32 i = 0; i < TileFraction; ++i)
		{
			const FName WallType = (!SquareInfo.SafeZoneActorData.bBlockSide && SquareInfo.SafeZonePlacementDirection == RESOLVE_RIGHT && i == SafeZoneEntranceCoord)
				? TEXT("WallStraight_Entrance") : TEXT("WallStraight_Default");

			FVector WallOffset = {SquareSize, i * TileSize, 0.0f};

			DetailActorArray.Add(SpawnActorFromDataTable(WallType, FTransform(FRotator(0.0f, 90.0f, 0.0f), WallOffset, {1.0f, 1.0f, 1.0f})));
		}
	}
	if (bShouldBlockBottom)
	{
		if (SquareInfo.SafeZonePlacementDirection == RESOLVE_BOTTOM)
		{
			if (SquareInfo.SafeZoneActorData.bOnRoad)
			{
				SafeZoneEntranceCoord = RoadInfo.BottomSideCoord;
			}
			else
			{
				PossibleEntranceCoords.Empty(TileFraction);

				for (int32 i = 0; i < TileFraction; ++i)
				{
					PossibleEntranceCoords.Add(i);
				}
				PossibleEntranceCoords.Remove(RoadInfo.BottomSideCoord);

				SafeZoneEntranceCoord = PossibleEntranceCoords[GenerationStream.RandRange(0, PossibleEntranceCoords.Num() - 1)];
			}
		}
		for (int32 i = 0; i < TileFraction; ++i)
		{
			const FName WallType = (!SquareInfo.SafeZoneActorData.bBlockSide && SquareInfo.SafeZonePlacementDirection == RESOLVE_BOTTOM && i == SafeZoneEntranceCoord)
				? TEXT("WallStraight_Entrance") : TEXT("WallStraight_Default");

			FVector WallOffset = {i * TileSize, 0.0f, 0.0f};

			DetailActorArray.Add(SpawnActorFromDataTable(WallType, FTransform(FRotator(0.0f, 0.0f, 0.0f), WallOffset, {1.0f, 1.0f, 1.0f})));
		}
	}
	if (bShouldBlockLeft)
	{
		if (SquareInfo.SafeZonePlacementDirection == RESOLVE_LEFT)
		{
			if (SquareInfo.SafeZoneActorData.bOnRoad)
			{
				SafeZoneEntranceCoord = RoadInfo.LeftSideCoord;
			}
			else
			{
				PossibleEntranceCoords.Empty(TileFraction);

				for (int32 i = 0; i < TileFraction; ++i)
				{
					PossibleEntranceCoords.Add(i);
				}
				PossibleEntranceCoords.Remove(RoadInfo.LeftSideCoord);

				SafeZoneEntranceCoord = PossibleEntranceCoords[GenerationStream.RandRange(0, PossibleEntranceCoords.Num() - 1)];
			}
		}
		for (int32 i = 0; i < TileFraction; ++i)
		{
			const FName WallType = (!SquareInfo.SafeZoneActorData.bBlockSide && SquareInfo.SafeZonePlacementDirection == RESOLVE_LEFT && i == SafeZoneEntranceCoord)
				? TEXT("WallStraight_Entrance") : TEXT("WallStraight_Default");

			FVector WallOffset = {0.0f, i * TileSize, 0.0f};

			DetailActorArray.Add(SpawnActorFromDataTable(WallType, FTransform(FRotator(0.0f, 90.0f, 0.0f), WallOffset, {1.0f, -1.0f, 1.0f})));
		}
	}
}
