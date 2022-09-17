// Scientific Ways

#include "Procedural/TunnelAreaSquare.h"

void ATunnelAreaSquare::CreateBridgeActivities()
{
	const float TileSize = SquareSize / TileFraction;

	const float FourthTileSize = TileSize / 4.0f;

	FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	const int32& PreviousResolveDirection = SquareInfo.PreviousResolveDirection;

	const int32& NextResolveDirection = SquareInfo.NextResolveDirection;

	const bool bLeftBridgeOnThePath = RoadInfo.bHorizontalOriented
		? PreviousResolveDirection == RESOLVE_RIGHT || NextResolveDirection == RESOLVE_LEFT // Can't be RESOLVE_LEFT, here for symmetry
		: PreviousResolveDirection == RESOLVE_TOP || NextResolveDirection == RESOLVE_BOTTOM;

	const bool bRightBridgeOnThePath = RoadInfo.bHorizontalOriented
		? PreviousResolveDirection == RESOLVE_LEFT || NextResolveDirection == RESOLVE_RIGHT // Can't be RESOLVE_LEFT too
		: PreviousResolveDirection == RESOLVE_BOTTOM || NextResolveDirection == RESOLVE_TOP;

	if (RoadInfo.bHorizontalOriented)
	{
		// Left bridge with second floor
		if (bLeftBridgeOnThePath && ((BottomLeftCorridorStartCoords != INDEX_NONE && bBottomLeftCorridorSecondFloor)
			|| (TopLeftCorridorStartCoords != INDEX_NONE && bTopLeftCorridorSecondFloor)))
		{
			bool bCreateAvalanche = false;

			const bool bBridgeUpper = true;

			check(BottomLeftBridgeEntranceCoords.X == TopLeftBridgeEntranceCoords.X);

			if (bBridgeUpper)
			{
				int32 MostLeftEntranceX = FMath::Min(BottomLeftCorridorStartCoords != INDEX_NONE ? BottomLeftCorridorStartCoords.X : INT_MAX,
					TopLeftCorridorStartCoords != INDEX_NONE ? TopLeftCorridorStartCoords.X : INT_MAX);

				bCreateAvalanche = MostLeftEntranceX < BottomLeftBridgeEntranceCoords.X;
			}
			if (bCreateAvalanche)
			{
				FRotator AvalancheRotation = FRotator::ZeroRotator;

				FVector Avalanche = {BottomLeftBridgeEntranceCoords.X * FourthTileSize, RoadInfo.StraightRoadCoord * TileSize, 0.0f};

				DetailActorArray.Add(SpawnActorFromDataTable(TEXT("BridgeAvalanche_Default"), FTransform(FRotator::ZeroRotator, Avalanche)));
			}
		}
		// Right bridge with second floor
		if (bRightBridgeOnThePath && ((BottomRightCorridorStartCoords != INDEX_NONE && bBottomRightCorridorSecondFloor)
			|| (TopRightCorridorStartCoords != INDEX_NONE && bTopRightCorridorSecondFloor)))
		{
			bool bCreateAvalanche = false;

			const bool bBridgeUpper = true;

			check(BottomRightBridgeEntranceCoords.X == TopRightBridgeEntranceCoords.X);

			if (bBridgeUpper)
			{
				int32 MostLeftEntranceX = FMath::Min(BottomRightCorridorStartCoords != INDEX_NONE ? BottomRightCorridorStartCoords.X : INT_MAX,
					TopRightCorridorStartCoords != INDEX_NONE ? TopRightCorridorStartCoords.X : INT_MAX);

				bCreateAvalanche = MostLeftEntranceX < BottomRightBridgeEntranceCoords.X;
			}
			if (bCreateAvalanche)
			{
				FRotator AvalancheRotation = FRotator::ZeroRotator;

				FVector Avalanche = {BottomRightBridgeEntranceCoords.X * FourthTileSize, RoadInfo.StraightRoadCoord * TileSize, 0.0f};

				DetailActorArray.Add(SpawnActorFromDataTable(TEXT("BridgeAvalanche_Default"), FTransform(FRotator::ZeroRotator, Avalanche)));
			}
		}
	}
	else
	{
		// Left bridge with second floor
		if (bLeftBridgeOnThePath && ((BottomLeftCorridorStartCoords != INDEX_NONE && bBottomLeftCorridorSecondFloor)
			|| (BottomRightCorridorStartCoords != INDEX_NONE && bBottomRightCorridorSecondFloor)))
		{
			bool bCreateAvalanche = false;

			const bool bBridgeUpper = PreviousResolveDirection == RESOLVE_TOP;

			check(BottomLeftBridgeEntranceCoords.Y == BottomRightBridgeEntranceCoords.Y);

			if (bBridgeUpper)
			{
				int32 MostLeftEntranceY = FMath::Min(BottomLeftCorridorStartCoords != INDEX_NONE ? BottomLeftCorridorStartCoords.Y : INT_MAX,
					BottomRightCorridorStartCoords != INDEX_NONE ? BottomRightCorridorStartCoords.Y : INT_MAX);

				bCreateAvalanche = MostLeftEntranceY < BottomLeftBridgeEntranceCoords.Y;
			}
			else
			{
				int32 MostRightEntranceY = FMath::Max(BottomLeftCorridorStartCoords != INDEX_NONE ? BottomLeftCorridorStartCoords.Y : NULL,
					BottomRightCorridorStartCoords != INDEX_NONE ? BottomRightCorridorStartCoords.Y : NULL);

				bCreateAvalanche = MostRightEntranceY > BottomLeftBridgeEntranceCoords.Y;
			}
			if (bCreateAvalanche)
			{
				FRotator AvalancheRotation = FRotator::ZeroRotator;

				FVector Avalanche = {RoadInfo.StraightRoadCoord * TileSize, BottomLeftBridgeEntranceCoords.Y * FourthTileSize, 0.0f};

				DetailActorArray.Add(SpawnActorFromDataTable(TEXT("BridgeAvalanche_Default"), FTransform(FRotator::ZeroRotator, Avalanche)));
			}
		}
		// Right bridge with second floor
		if (bRightBridgeOnThePath && ((TopLeftCorridorStartCoords != INDEX_NONE && bTopLeftCorridorSecondFloor)
			|| (TopRightCorridorStartCoords != INDEX_NONE && bTopRightCorridorSecondFloor)))
		{
			bool bCreateAvalanche = false;

			const bool bBridgeUpper = PreviousResolveDirection == RESOLVE_BOTTOM;

			check(TopLeftBridgeEntranceCoords.Y == TopRightBridgeEntranceCoords.Y);

			if (bBridgeUpper)
			{
				int32 MostLeftEntranceY = FMath::Min(TopLeftCorridorStartCoords != INDEX_NONE ? TopLeftCorridorStartCoords.Y : INT_MAX,
					TopRightCorridorStartCoords != INDEX_NONE ? TopRightCorridorStartCoords.Y : INT_MAX);

				bCreateAvalanche = MostLeftEntranceY < TopLeftBridgeEntranceCoords.Y;
			}
			else
			{
				int32 MostRightEntranceY = FMath::Max(TopLeftCorridorStartCoords != INDEX_NONE ? TopLeftCorridorStartCoords.Y : NULL,
					TopRightCorridorStartCoords != INDEX_NONE ? TopRightCorridorStartCoords.Y : NULL);

				bCreateAvalanche = MostRightEntranceY > TopLeftBridgeEntranceCoords.Y;
			}
			if (bCreateAvalanche)
			{
				FRotator AvalancheRotation = FRotator::ZeroRotator;

				FVector Avalanche = {RoadInfo.StraightRoadCoord * TileSize, TopLeftBridgeEntranceCoords.Y * FourthTileSize, 0.0f};

				DetailActorArray.Add(SpawnActorFromDataTable(TEXT("BridgeAvalanche_Default"), FTransform(FRotator::ZeroRotator, Avalanche)));
			}
		}
	}
}

void ATunnelAreaSquare::CreateRoomActivities()
{
	const float TileSize = SquareSize / TileFraction;

	FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	const int32& PreviousResolveDirection = SquareInfo.PreviousResolveDirection;

	const int32& NextResolveDirection = SquareInfo.NextResolveDirection;

	const bool bLeftRoomOnThePath = RoadInfo.bHorizontalOriented
		? PreviousResolveDirection == RESOLVE_RIGHT || NextResolveDirection == RESOLVE_LEFT // Can't be RESOLVE_LEFT, here for symmetry
		: PreviousResolveDirection == RESOLVE_TOP || NextResolveDirection == RESOLVE_BOTTOM;

	const bool bRightRoomOnThePath = RoadInfo.bHorizontalOriented
		? PreviousResolveDirection == RESOLVE_LEFT || NextResolveDirection == RESOLVE_RIGHT // Can't be RESOLVE_LEFT too
		: PreviousResolveDirection == RESOLVE_BOTTOM || NextResolveDirection == RESOLVE_TOP;

	// Left force field
	if (LeftWallRoomData.StraightRoadCoord != INDEX_NONE && bLeftRoomOnThePath)
	{
		const bool bFieldOnUpperSide = RoadInfo.bHorizontalOriented ? true : PreviousResolveDirection == RESOLVE_TOP;

		FRotator ForceFieldRotation = FRotator::ZeroRotator;

		FVector ForceFieldOffset = {LeftWallRoomData.StraightRoadCoord * TileSize, RoadInfo.StraightRoadCoord * TileSize - ROAD_SCALED_WIDTH / 2, 0.0f};

		ForceFieldOffset += LeftWallRoomData.WallActor->GetForceFieldOffset(bFieldOnUpperSide);

		if (!RoadInfo.bHorizontalOriented)
		{
			ForceFieldRotation.Yaw = 90.0f;

			ForceFieldOffset.Y += ROAD_SCALED_WIDTH;

			Swap(ForceFieldOffset.X, ForceFieldOffset.Y);
		}
		LeftWallRoomData.ForceFieldActor = Cast<AGeneratedDetailActor>(DetailActorArray.Add_GetRef(SpawnActorFromDataTable(TEXT("ForceField_Default"), FTransform(ForceFieldRotation, ForceFieldOffset))));

		check(LeftWallRoomData.ForceFieldActor);

		LeftWallRoomData.WallActor->ActivatedDelegate.AddUObject(LeftWallRoomData.ForceFieldActor, &AGeneratedDetailActor::Activate);

		LeftWallRoomData.WallActor->DeactivatedDelegate.AddUObject(LeftWallRoomData.ForceFieldActor, &AGeneratedDetailActor::Deactivate);
	}
	// Right force field
	if (RightWallRoomData.StraightRoadCoord != INDEX_NONE && bRightRoomOnThePath)
	{
		const bool bFieldOnUpperSide = RoadInfo.bHorizontalOriented ? true : PreviousResolveDirection != RESOLVE_BOTTOM;

		FRotator ForceFieldRotation = FRotator::ZeroRotator;

		FVector ForceFieldOffset = {RightWallRoomData.StraightRoadCoord * TileSize, RoadInfo.StraightRoadCoord * TileSize - ROAD_SCALED_WIDTH / 2, 0.0f};

		ForceFieldOffset += RightWallRoomData.WallActor->GetForceFieldOffset(bFieldOnUpperSide);

		if (!RoadInfo.bHorizontalOriented)
		{
			ForceFieldRotation.Yaw = 90.0f;

			ForceFieldOffset.Y += ROAD_SCALED_WIDTH;

			Swap(ForceFieldOffset.X, ForceFieldOffset.Y);
		}
		RightWallRoomData.ForceFieldActor = Cast<AGeneratedDetailActor>(DetailActorArray.Add_GetRef(SpawnActorFromDataTable(TEXT("ForceField_Default"), FTransform(ForceFieldRotation, ForceFieldOffset))));

		RightWallRoomData.WallActor->ActivatedDelegate.AddUObject(RightWallRoomData.ForceFieldActor, &AGeneratedDetailActor::Activate);

		RightWallRoomData.WallActor->DeactivatedDelegate.AddUObject(RightWallRoomData.ForceFieldActor, &AGeneratedDetailActor::Deactivate);

		check(RightWallRoomData.ForceFieldActor);
	}
}
