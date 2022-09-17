// Scientific Ways

#include "Procedural/TunnelAreaSquare.h"

#include "Framework/Architect.h"
#include "Framework/IDGameMode.h"

#include "Gameplay/AI/IDNavigationSystem.h"

FWallRoomData ATunnelAreaSquare::PlaceholderWallRoomData = FWallRoomData();

ATunnelAreaSquare::ATunnelAreaSquare()
{
	
}

void ATunnelAreaSquare::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ATunnelAreaSquare, SquareInfoTunnel);
}

FBox ATunnelAreaSquare::GetSquareBounds() const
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

FTransform ATunnelAreaSquare::GetBestSafeZoneTransform() const
{
	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	AArchitect* Architect = IDGameMode->GetArchitect();

	const FSquareMapInfo& SquareMapInfo = Architect->GetSquareMapInfo();

	const FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	const int32& SafeZonePlacementDirection = SquareInfo.SafeZonePlacementDirection;

	check(SafeZonePlacementDirection != INDEX_NONE);

	const float TileSize = SquareSize / TileFraction;

	FVector SafeZoneOffsetLocation = FVector::ZeroVector;

	FRotator SafeZoneRotation = FRotator::ZeroRotator;

	float SafeZoneRoadCoord = RoadInfo.StraightRoadCoord * TileSize;

	if (SquareMapInfo.CurrentSafezoneCoords == SquareInfo.Coords)
	{
		if (RoadInfo.bHorizontalOriented)
		{
			SafeZoneOffsetLocation = {0.0f, SafeZoneRoadCoord, 0.0f};
		}
		else
		{
			if (SafeZonePlacementDirection == RESOLVE_BOTTOM)
			{
				SafeZoneOffsetLocation = {SafeZoneRoadCoord, 0.0f, 0.0f};

				SafeZoneRotation.Yaw = 90.0f;
			}
			else
			{
				check(SafeZonePlacementDirection == RESOLVE_TOP);

				SafeZoneOffsetLocation = {SafeZoneRoadCoord, SquareSize, 0.0f};

				SafeZoneRotation.Yaw = -90.0f;
			}
		}
	}
	else
	{
		check(SquareMapInfo.NextSafezoneCoords == SquareInfo.Coords);

		if (RoadInfo.bHorizontalOriented)
		{
			SafeZoneOffsetLocation = {SquareSize, SafeZoneRoadCoord, 0.0f};
		}
		else
		{
			if (SafeZonePlacementDirection == RESOLVE_BOTTOM)
			{
				SafeZoneOffsetLocation = {SafeZoneRoadCoord, 0.0f, 0.0f};

				SafeZoneRotation.Yaw = -90.0f;
			}
			else
			{
				check(SafeZonePlacementDirection == RESOLVE_TOP);

				SafeZoneOffsetLocation = {SafeZoneRoadCoord, SquareSize, 0.0f};

				SafeZoneRotation.Yaw = 90.0f;
			}
		}
	}
	return FTransform(SafeZoneRotation, SafeZoneOffsetLocation);
}

FVector ATunnelAreaSquare::GetNavigableCenter() const
{
	const float TileSize = SquareSize / TileFraction;

	const FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	FVector Location = {SquareSize / 2, RoadInfo.StraightRoadCoord * TileSize, 100.0f};

	if (!RoadInfo.bHorizontalOriented)
	{
		Swap(Location.X, Location.Y);
	}
	Location += GetActorLocation();

	UIDNavigationSystem* NavigationSystem = Cast<UIDNavigationSystem>(GetWorld()->GetNavigationSystem());

	FNavLocation NavLocation;

	NavigationSystem->ProjectPointToNavigation(Location, NavLocation);

	return NavLocation.Location;
}

void ATunnelAreaSquare::Initialize(const FSquareInfo& InSquareInfo)
{
	BottomLeftCorridorStartCoords = INDEX_NONE;

	BottomLeftCorridorEndCoords = INDEX_NONE;

	BottomLeftBridgeEntranceCoords = INDEX_NONE;

	BottomRightCorridorStartCoords = INDEX_NONE;

	BottomRightCorridorEndCoords = INDEX_NONE;

	BottomRightBridgeEntranceCoords = INDEX_NONE;

	TopLeftCorridorStartCoords = INDEX_NONE;

	TopLeftCorridorEndCoords = INDEX_NONE;

	TopLeftBridgeEntranceCoords = INDEX_NONE;

	TopRightCorridorStartCoords = INDEX_NONE;

	TopRightCorridorEndCoords = INDEX_NONE;

	TopRightBridgeEntranceCoords = INDEX_NONE;

	Floor1FourthTileMaskArray.Init(MASK_None, (TileFraction * 4) * (TileFraction * 4));

	Floor2FourthTileMaskArray.Init(MASK_None, (TileFraction * 4) * (TileFraction * 4));

	Super::Initialize(InSquareInfo);

	CreateWallsFloorCeiling();

	CreateRoads();

	UpdateSecondFloorBoolDataFromPreviousSquare();

	MarkCorridorsAndRooms();

	HandleBridgeBlockedCorridors();

	CreateCorridorAndRoomActors(true);

	CreateCorridorAndRoomActors(false);

	CreateRoadBlocks();

	CreateBridgeActivities();

	CreateRoomActivities();

	CreateRoadDetailActors();
}

void ATunnelAreaSquare::ServerGenerateSquareInfoSpecial()
{
	Super::ServerGenerateSquareInfoSpecial();

	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	AArchitect* Architect = IDGameMode->GetArchitect();

	const FSquareMapInfo& SquareMapInfo = Architect->GetSquareMapInfo();

	const TArray<FSquareInfo>& SquareInfoArray = Architect->GetSquareInfoArray();

	const int32 SquareIndex = SquareInfo.Coords.X * SquareMapInfo.Size.Y + SquareInfo.Coords.Y;

	const bool bHasSquareTop = SquareInfo.Coords.Y + 1 < SquareMapInfo.Size.Y;

	ATunnelAreaSquare* TopAreaSquare = bHasSquareTop ? Cast<ATunnelAreaSquare>(SquareInfoArray[SquareIndex + 1].AreaSquareActor) : nullptr;

	const bool bHasSquareRight = SquareInfo.Coords.X + 1 < SquareMapInfo.Size.X;

	ATunnelAreaSquare* RightAreaSquare = bHasSquareRight ? Cast<ATunnelAreaSquare>(SquareInfoArray[SquareIndex + SquareMapInfo.Size.Y].AreaSquareActor) : nullptr;

	const bool bHasSquareBottom = SquareInfo.Coords.Y > 0;

	ATunnelAreaSquare* BottomAreaSquare = bHasSquareBottom ? Cast<ATunnelAreaSquare>(SquareInfoArray[SquareIndex - 1].AreaSquareActor) : nullptr;

	const bool bHasSquareLeft = SquareInfo.Coords.X > 0;

	ATunnelAreaSquare* LeftAreaSquare = bHasSquareLeft ? Cast<ATunnelAreaSquare>(SquareInfoArray[SquareIndex - SquareMapInfo.Size.Y].AreaSquareActor) : nullptr;

	FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	FCorridorInfo& CorridorInfo = SquareInfoTunnel.CorridorInfo;

	CorridorInfo.TopSideFourthCoord = INDEX_NONE;

	CorridorInfo.RightSideFourthCoord = INDEX_NONE;

	CorridorInfo.BottomSideFourthCoord = INDEX_NONE;

	CorridorInfo.LeftSideFourthCoord = INDEX_NONE;

	RoadInfo.bHorizontalOriented = SquareInfo.Coords.Y % 2 == 0;

	if (SquareInfo.Coords.X % 2 != 0)
	{
		RoadInfo.bHorizontalOriented = !RoadInfo.bHorizontalOriented;
	}
	if (RoadInfo.bHorizontalOriented)
	{
		if (LeftAreaSquare)
		{
			RoadInfo.StraightRoadCoord = LeftAreaSquare->SquareInfoTunnel.RoadInfo.UpperTangentRoadStartEndCoords.Y;

			CorridorInfo.LeftSideFourthCoord = LeftAreaSquare->SquareInfoTunnel.CorridorInfo.RightSideFourthCoord;

			CorridorInfo.bLeftSideAboveRoad = LeftAreaSquare->SquareInfoTunnel.CorridorInfo.bRightSideAboveRoad;
		}
		else
		{
			RoadInfo.StraightRoadCoord = TileFraction_Rand;
		}
		if (bHasSquareTop)
		{
			if (TopAreaSquare)
			{
				RoadInfo.UpperTangentRoadStartEndCoords.Y = TopAreaSquare->SquareInfoTunnel.RoadInfo.StraightRoadCoord;

				CorridorInfo.TopSideFourthCoord = TopAreaSquare->SquareInfoTunnel.CorridorInfo.BottomSideFourthCoord;

				CorridorInfo.bTopSideAboveRoad = TopAreaSquare->SquareInfoTunnel.CorridorInfo.bBottomSideAboveRoad;
			}
			else
			{
				RoadInfo.UpperTangentRoadStartEndCoords.Y = TileFraction_Rand;

				if (Bool_RandomStream)
				{
					CorridorInfo.TopSideFourthCoord = GenerationStream.RandRange(0, RoadInfo.UpperTangentRoadStartEndCoords.Y * 4 - 3);

					CorridorInfo.bTopSideAboveRoad = false;
				}
				else
				{
					CorridorInfo.TopSideFourthCoord = GenerationStream.RandRange(RoadInfo.UpperTangentRoadStartEndCoords.Y * 4 + 3, TileFraction * 4 - 2);

					CorridorInfo.bTopSideAboveRoad = true;
				}
			}
			RoadInfo.UpperTangentRoadStartEndCoords.X = TileFraction_Rand;
		}
		else
		{
			RoadInfo.UpperTangentRoadStartEndCoords = {INDEX_NONE, INDEX_NONE};
		}
		if (bHasSquareBottom)
		{
			if (BottomAreaSquare)
			{
				RoadInfo.LowerTangentRoadStartEndCoords.X = BottomAreaSquare->SquareInfoTunnel.RoadInfo.StraightRoadCoord;

				CorridorInfo.BottomSideFourthCoord = BottomAreaSquare->SquareInfoTunnel.CorridorInfo.TopSideFourthCoord;

				CorridorInfo.bBottomSideAboveRoad = BottomAreaSquare->SquareInfoTunnel.CorridorInfo.bTopSideAboveRoad;
			}
			else
			{
				RoadInfo.LowerTangentRoadStartEndCoords.X = TileFraction_Rand;

				if (Bool_RandomStream)
				{
					CorridorInfo.BottomSideFourthCoord = GenerationStream.RandRange(0, RoadInfo.LowerTangentRoadStartEndCoords.X * 4 - 3);

					CorridorInfo.bBottomSideAboveRoad = false;
				}
				else
				{
					CorridorInfo.BottomSideFourthCoord = GenerationStream.RandRange(RoadInfo.LowerTangentRoadStartEndCoords.X * 4 + 3, TileFraction * 4 - 2);

					CorridorInfo.bBottomSideAboveRoad = true;
				}
			}
			RoadInfo.LowerTangentRoadStartEndCoords.Y = TileFraction_Rand;
		}
		else
		{
			RoadInfo.LowerTangentRoadStartEndCoords = {INDEX_NONE, INDEX_NONE};
		}
	}
	else
	{
		if (TopAreaSquare)
		{
			RoadInfo.StraightRoadCoord = TopAreaSquare->SquareInfoTunnel.RoadInfo.LowerTangentRoadStartEndCoords.X;

			CorridorInfo.TopSideFourthCoord = TopAreaSquare->SquareInfoTunnel.CorridorInfo.BottomSideFourthCoord;

			CorridorInfo.bTopSideAboveRoad = TopAreaSquare->SquareInfoTunnel.CorridorInfo.bBottomSideAboveRoad;
		}
		else if (BottomAreaSquare)
		{
			RoadInfo.StraightRoadCoord = BottomAreaSquare->SquareInfoTunnel.RoadInfo.UpperTangentRoadStartEndCoords.Y;

			CorridorInfo.BottomSideFourthCoord = BottomAreaSquare->SquareInfoTunnel.CorridorInfo.TopSideFourthCoord;

			CorridorInfo.bBottomSideAboveRoad = BottomAreaSquare->SquareInfoTunnel.CorridorInfo.bTopSideAboveRoad;
		}
		else
		{
			RoadInfo.StraightRoadCoord = TileFraction_Rand;
		}
		if (bHasSquareLeft)
		{
			if (LeftAreaSquare)
			{
				RoadInfo.LowerTangentRoadStartEndCoords.X = LeftAreaSquare->SquareInfoTunnel.RoadInfo.StraightRoadCoord;

				CorridorInfo.LeftSideFourthCoord = LeftAreaSquare->SquareInfoTunnel.CorridorInfo.RightSideFourthCoord;

				CorridorInfo.bLeftSideAboveRoad = LeftAreaSquare->SquareInfoTunnel.CorridorInfo.bRightSideAboveRoad;
			}
			else
			{
				RoadInfo.LowerTangentRoadStartEndCoords.X = TileFraction_Rand;

				if (Bool_RandomStream)
				{
					CorridorInfo.LeftSideFourthCoord = GenerationStream.RandRange(0, RoadInfo.LowerTangentRoadStartEndCoords.X * 4 - 3);

					CorridorInfo.bLeftSideAboveRoad = false;
				}
				else
				{
					CorridorInfo.LeftSideFourthCoord = GenerationStream.RandRange(RoadInfo.LowerTangentRoadStartEndCoords.X * 4 + 3, TileFraction * 4 - 2);

					CorridorInfo.bLeftSideAboveRoad = true;
				}
			}
			RoadInfo.LowerTangentRoadStartEndCoords.Y = TileFraction_Rand;
		}
		else
		{
			RoadInfo.LowerTangentRoadStartEndCoords = {INDEX_NONE, INDEX_NONE};
		}
		if (bHasSquareRight)
		{
			RoadInfo.UpperTangentRoadStartEndCoords.X = TileFraction_Rand;

			RoadInfo.UpperTangentRoadStartEndCoords.Y = TileFraction_Rand;

			if (Bool_RandomStream)
			{
				CorridorInfo.RightSideFourthCoord = GenerationStream.RandRange(0, RoadInfo.UpperTangentRoadStartEndCoords.Y * 4 - 3);

				CorridorInfo.bRightSideAboveRoad = false;
			}
			else
			{
				CorridorInfo.RightSideFourthCoord = GenerationStream.RandRange(RoadInfo.UpperTangentRoadStartEndCoords.Y * 4 + 3, TileFraction * 4 - 2);

				CorridorInfo.bRightSideAboveRoad = true;
			}
		}
		else
		{
			RoadInfo.UpperTangentRoadStartEndCoords = {INDEX_NONE, INDEX_NONE};
		}
	}
}

void ATunnelAreaSquare::SetSafeZonePlacementDirection()
{
	Super::SetSafeZonePlacementDirection();

	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	AArchitect* Architect = IDGameMode->GetArchitect();

	const FSquareMapInfo& SquareMapInfo = Architect->GetSquareMapInfo();

	const FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	int32& SafeZonePlacementDirection = SquareInfo.SafeZonePlacementDirection;

	if (SquareInfo.PreviousResolveDirection == INDEX_NONE)
	{
		if (RoadInfo.bHorizontalOriented)
		{
			SquareInfo.PreviousResolveDirection = RESOLVE_RIGHT;
		}
		else
		{
			SquareInfo.PreviousResolveDirection = Bool_RandomStream ? RESOLVE_TOP : RESOLVE_BOTTOM;
		}
	}
	if (SquareMapInfo.CurrentSafezoneCoords == SquareInfo.Coords)
	{
		if (RoadInfo.bHorizontalOriented)
		{
			SafeZonePlacementDirection = RESOLVE_LEFT;
		}
		else
		{
			if (SquareInfo.PreviousResolveDirection == RESOLVE_TOP)
			{
				SafeZonePlacementDirection = RESOLVE_BOTTOM;
			}
			else
			{
				check(SquareInfo.PreviousResolveDirection == RESOLVE_BOTTOM);

				SafeZonePlacementDirection = RESOLVE_TOP;
			}
		}
	}
	else if (SquareMapInfo.NextSafezoneCoords == SquareInfo.Coords)
	{
		if (SquareInfo.bFinale)
		{
			SafeZonePlacementDirection = RESOLVE_RIGHT;
		}
		else
		{
			if (RoadInfo.bHorizontalOriented)
			{
				SafeZonePlacementDirection = RESOLVE_RIGHT;
			}
			else
			{
				// We went bottom and resolved into this square
				if (SquareInfo.PreviousResolveDirection == RESOLVE_BOTTOM)
				{
					SafeZonePlacementDirection = RESOLVE_BOTTOM;
				}
				else
				{
					SafeZonePlacementDirection = RESOLVE_TOP;
				}
			}
		}
	}
}

void ATunnelAreaSquare::MarkWallDetailing(const FIntPoint& InWallCoords, const bool bHorizontal, const bool bUpperSide, const uint16 InFrontTileMask, const FIntPoint& InFourthLocalRange)
{
	for (int32 i = InFourthLocalRange.X; i <= InFourthLocalRange.Y; ++i)
	{
		FIntPoint FourthCoords = InWallCoords * 4;

		if (bHorizontal)
		{
			FourthCoords.X += i;
		}
		else
		{
			FourthCoords.Y += i;
		}
		int32 FourthTileIndex = FourthCoords.X * TileFraction * 4 + FourthCoords.Y;

		// Detailing in front of the wall
		MASK_Add(Floor1FourthTileMaskArray[FourthTileIndex], InFrontTileMask);

		check(!MASK_HasAny(Floor1FourthTileMaskArray[FourthTileIndex], MASK_WallDetailArea));

		// Wall tile itself
		if (bHorizontal)
		{
			if (bUpperSide)
			{
				MASK_Add(Floor1FourthTileMaskArray[FourthTileIndex + 1], MASK_WallDetailArea);

				check(!MASK_HasAny(Floor1FourthTileMaskArray[FourthTileIndex + 1], InFrontTileMask));
			}
			else
			{
				MASK_Add(Floor1FourthTileMaskArray[FourthTileIndex - 1], MASK_WallDetailArea);

				check(!MASK_HasAny(Floor1FourthTileMaskArray[FourthTileIndex - 1], InFrontTileMask));
			}
		}
		else
		{
			if (bUpperSide)
			{
				MASK_Add(Floor1FourthTileMaskArray[FourthTileIndex + TileFraction * 4], MASK_WallDetailArea);

				check(!MASK_HasAny(Floor1FourthTileMaskArray[FourthTileIndex + TileFraction * 4], InFrontTileMask));
			}
			else
			{
				MASK_Add(Floor1FourthTileMaskArray[FourthTileIndex - TileFraction * 4], MASK_WallDetailArea);

				check(!MASK_HasAny(Floor1FourthTileMaskArray[FourthTileIndex - TileFraction * 4], InFrontTileMask));
			}
		}
	}
}
