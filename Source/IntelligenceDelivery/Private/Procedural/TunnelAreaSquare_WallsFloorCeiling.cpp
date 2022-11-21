// Scientific Ways

#include "Procedural/TunnelAreaSquare.h"

void ATunnelAreaSquare::CreateWallsFloorCeiling()
{
	const FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	const FCorridorInfo& CorridorInfo = SquareInfoTunnel.CorridorInfo;

	const bool bHasTopSideCorridorCoord = CorridorInfo.TopSideFourthCoord != INDEX_NONE;

	const bool bHasTopSideCorridorCoordBelow = bHasTopSideCorridorCoord && !CorridorInfo.bTopSideAboveRoad;

	const bool bHasTopSideCorridorCoordAbove = bHasTopSideCorridorCoord && CorridorInfo.bTopSideAboveRoad;

	const bool bHasRightSideCorridorCoord = CorridorInfo.RightSideFourthCoord != INDEX_NONE;

	const bool bHasRightSideCorridorCoordBelow = bHasRightSideCorridorCoord && !CorridorInfo.bRightSideAboveRoad;

	const bool bHasRightSideCorridorCoordAbove = bHasRightSideCorridorCoord && CorridorInfo.bRightSideAboveRoad;

	const bool bHasBottomSideCorridorCoord = CorridorInfo.BottomSideFourthCoord != INDEX_NONE;

	const bool bHasBottomSideCorridorCoordBelow = bHasBottomSideCorridorCoord && !CorridorInfo.bBottomSideAboveRoad;

	const bool bHasBottomSideCorridorCoordAbove = bHasBottomSideCorridorCoord && CorridorInfo.bBottomSideAboveRoad;

	const bool bHasLeftSideCorridorCoord = CorridorInfo.LeftSideFourthCoord != INDEX_NONE;

	const bool bHasLeftSideCorridorCoordBelow = bHasLeftSideCorridorCoord && !CorridorInfo.bLeftSideAboveRoad;

	const bool bHasLeftSideCorridorCoordAbove = bHasLeftSideCorridorCoord && CorridorInfo.bLeftSideAboveRoad;

	// Lower left and upper right will be swapped for vertical oriented
	FIntPoint LowerRightBridgeEntranceCoords = INDEX_NONE;

	FIntPoint LowerRightCorridorStartCoords = INDEX_NONE;

	FIntPoint LowerRightCorridorEndCoords = INDEX_NONE;

	FIntPoint UpperLeftBridgeEntranceCoords = INDEX_NONE;

	FIntPoint UpperLeftCorridorStartCoords = INDEX_NONE;

	FIntPoint UpperLeftCorridorEndCoords = INDEX_NONE;

	//FIntPoint PlaceholderCoord;

	// LowRight and UpLeft are swapped for vertical oriented
	//         ||
	// LowLeft || LowRight
	// ===================
	// UpLeft  ||  UpRight
	//         ||
	// 
	// Set up default data (only straight road without any entrance)
	struct FStraightWallData
	{
		FIntPoint StartEndCoords;

		bool bFirstCorner;

		bool bLastCorner;

		bool bCreateEntrance;
	};
	FStraightWallData LowerLeftWallData = {{0, TileFraction / 2}, false, false, false};

	FStraightWallData LowerRightWallData = {{TileFraction / 2 + 1, TileFraction - 1}, false, false, false};

	FStraightWallData UpperLeftWallData = {{0, TileFraction / 2}, false, false, false};

	FStraightWallData UpperRightWallData = {{TileFraction / 2 + 1, TileFraction - 1}, false, false, false};

	if (RoadInfo.LowerTangentRoadStartEndCoords == INDEX_NONE)
	{
		bool bCreateEntrance = false;

		bool bEntranceOnRight = false;

		if (RoadInfo.bHorizontalOriented)
		{
			bCreateEntrance = bHasLeftSideCorridorCoordBelow || bHasBottomSideCorridorCoord || bHasRightSideCorridorCoordBelow;

			bEntranceOnRight = bHasRightSideCorridorCoordBelow ? true : (bHasLeftSideCorridorCoordBelow ? false : Bool_RandomStream);
		}
		else
		{
			bCreateEntrance = bHasBottomSideCorridorCoordBelow || bHasLeftSideCorridorCoord || bHasTopSideCorridorCoordBelow;

			bEntranceOnRight = bHasTopSideCorridorCoord ? true : (bHasBottomSideCorridorCoord ? false : Bool_RandomStream);
		}
		// StartEndCoords were set up before
		if (bCreateEntrance)
		{
			if (bEntranceOnRight)
			{
				LowerRightWallData.bCreateEntrance = true;
			}
			else
			{
				LowerLeftWallData.bCreateEntrance = true;
			}
		}
	}
	else
	{
		int32 LowerRoadStartCoord = RoadInfo.LowerTangentRoadStartEndCoords.X;

		int32 LowerRoadEndCoord = RoadInfo.LowerTangentRoadStartEndCoords.Y;

		FIntPoint TangentStartCoords = {0, LowerRoadStartCoord};

		FIntPoint TangentEndCoords = {RoadInfo.StraightRoadCoord, LowerRoadEndCoord};

		if (RoadInfo.bHorizontalOriented)
		{
			Swap(TangentStartCoords.X, TangentStartCoords.Y);

			Swap(TangentEndCoords.X, TangentEndCoords.Y);
		}
		// Lower left (tangent wall and data)
		{
			LowerLeftWallData.bCreateEntrance = bHasBottomSideCorridorCoordBelow || bHasLeftSideCorridorCoordBelow;

			if (LowerRoadStartCoord > LowerRoadEndCoord)
			{
				CreateTangentWall(WallStaticMesh, TangentStartCoords, TangentEndCoords, false, false, RoadInfo.bHorizontalOriented);
			}
			else
			{
				CreateStraightWall(LowerRoadStartCoord, {0, RoadInfo.StraightRoadCoord - 1}, !RoadInfo.bHorizontalOriented, false, false, true, LowerLeftWallData.bCreateEntrance, BottomLeftCorridorEndCoords);
			}
			LowerLeftWallData.StartEndCoords = {0, FMath::Min(LowerRoadStartCoord, LowerRoadEndCoord) - 1};

			LowerLeftWallData.bLastCorner = true;
		}
		// Lower right (tangent wall and data)
		{
			if (RoadInfo.bHorizontalOriented)
			{
				LowerRightWallData.bCreateEntrance = bHasBottomSideCorridorCoordAbove || bHasRightSideCorridorCoordBelow;
			}
			else
			{
				LowerRightWallData.bCreateEntrance = bHasTopSideCorridorCoordBelow || bHasLeftSideCorridorCoordAbove;
			}
			if (LowerRoadStartCoord < LowerRoadEndCoord)
			{
				CreateTangentWall(WallStaticMesh, TangentStartCoords, TangentEndCoords, false, true, RoadInfo.bHorizontalOriented);
			}
			else
			{
				CreateStraightWall(LowerRoadStartCoord, {0, RoadInfo.StraightRoadCoord - 1}, !RoadInfo.bHorizontalOriented, true, false, true, LowerRightWallData.bCreateEntrance, LowerRightCorridorEndCoords);
			}
			LowerRightWallData.StartEndCoords = {FMath::Max(LowerRoadStartCoord, LowerRoadEndCoord), TileFraction - 1};

			LowerRightWallData.bFirstCorner = true;
		}
		CreateStretchableFloorAndCeiling(false);
	}
	if (RoadInfo.UpperTangentRoadStartEndCoords == INDEX_NONE)
	{
		bool bCreateEntrance = false;

		bool bEntranceOnRight = false;

		FIntPoint* CorridorCoords = nullptr;

		if (RoadInfo.bHorizontalOriented)
		{
			bCreateEntrance = bHasLeftSideCorridorCoordAbove || bHasTopSideCorridorCoord || bHasRightSideCorridorCoordAbove;

			bEntranceOnRight = bHasRightSideCorridorCoordAbove ? true : (bHasLeftSideCorridorCoordAbove ? false : Bool_RandomStream);
		}
		else
		{
			bCreateEntrance = bHasBottomSideCorridorCoordAbove || bHasRightSideCorridorCoord || bHasTopSideCorridorCoordAbove;

			bEntranceOnRight = bHasTopSideCorridorCoordAbove ? true : (bHasBottomSideCorridorCoordAbove ? false : Bool_RandomStream);
		}
		if (bCreateEntrance)
		{
			if (bEntranceOnRight)
			{
				UpperRightWallData.bCreateEntrance = true;
			}
			else
			{
				UpperLeftWallData.bCreateEntrance = true;
			}
		}
	}
	else
	{
		int32 UpperRoadStartCoord = RoadInfo.UpperTangentRoadStartEndCoords.X;

		int32 UpperRoadEndCoord = RoadInfo.UpperTangentRoadStartEndCoords.Y;

		FIntPoint TangentStartCoords = {RoadInfo.StraightRoadCoord, UpperRoadStartCoord};

		FIntPoint TangentEndCoords = {TileFraction, UpperRoadEndCoord};

		if (RoadInfo.bHorizontalOriented)
		{
			Swap(TangentStartCoords.X, TangentStartCoords.Y);

			Swap(TangentEndCoords.X, TangentEndCoords.Y);
		}
		// Upper left
		{
			if (RoadInfo.bHorizontalOriented)
			{
				UpperLeftWallData.bCreateEntrance = bHasTopSideCorridorCoordBelow || bHasLeftSideCorridorCoordAbove;
			}
			else
			{
				UpperLeftWallData.bCreateEntrance = bHasBottomSideCorridorCoordAbove || bHasRightSideCorridorCoordBelow;
			}
			if (UpperRoadStartCoord < UpperRoadEndCoord)
			{
				CreateTangentWall(WallStaticMesh, TangentStartCoords, TangentEndCoords, true, false, RoadInfo.bHorizontalOriented);
			}
			else
			{
				CreateStraightWall(UpperRoadEndCoord, {RoadInfo.StraightRoadCoord, TileFraction - 1}, !RoadInfo.bHorizontalOriented, false, true, false, UpperLeftWallData.bCreateEntrance, UpperLeftCorridorEndCoords);
			}
			UpperLeftWallData.StartEndCoords = {0, FMath::Min(UpperRoadStartCoord, UpperRoadEndCoord) - 1};

			UpperLeftWallData.bLastCorner = true;
		}
		// Upper right
		{
			UpperRightWallData.bCreateEntrance = bHasTopSideCorridorCoordAbove || bHasRightSideCorridorCoordAbove;

			if (UpperRoadStartCoord > UpperRoadEndCoord)
			{
				CreateTangentWall(WallStaticMesh, TangentStartCoords, TangentEndCoords, true, true, RoadInfo.bHorizontalOriented);
			}
			else
			{
				CreateStraightWall(UpperRoadEndCoord, {RoadInfo.StraightRoadCoord, TileFraction - 1}, !RoadInfo.bHorizontalOriented, true, true, false, UpperRightWallData.bCreateEntrance, TopRightCorridorEndCoords);
			}
			UpperRightWallData.StartEndCoords = {FMath::Max(UpperRoadStartCoord, UpperRoadEndCoord), TileFraction - 1};

			UpperRightWallData.bFirstCorner = true;
		}
		CreateStretchableFloorAndCeiling(true);
	}
	// LowRight and UpLeft are swapped for vertical oriented
	//         ||
	// LowLeft || LowRight
	// ===================
	// UpLeft  ||  UpRight
	//         ||
	// 
	// Place potential activities
	LeftWallRoomData = FWallRoomData();

	bool bLeftRoomUpper = false;

	RightWallRoomData = FWallRoomData();

	bool bRightRoomUpper = false;

	int32 LeftBridgeCoord = INDEX_NONE;

	int32 RightBridgeCoord = INDEX_NONE;

	if (LowerLeftWallData.StartEndCoords.Y > 0 && UpperLeftWallData.StartEndCoords.Y > 0)
	{
		TArray<int32> WallBothSideFreeCoords;

		const int32 EndCoord = FMath::Min(LowerLeftWallData.StartEndCoords.Y, UpperLeftWallData.StartEndCoords.Y);

		for (int32 i = 0; i <= EndCoord; ++i)
		{
			WallBothSideFreeCoords.Add(i);
		}
		LeftWallRoomData.StraightRoadCoord = TArray_RandomStream(GenerationStream, WallBothSideFreeCoords);

		WallBothSideFreeCoords.Remove(LeftWallRoomData.StraightRoadCoord);

		bLeftRoomUpper = Bool_RandomStream;

		if (WallBothSideFreeCoords.Num())
		{
			LeftBridgeCoord = TArray_RandomStream(GenerationStream, WallBothSideFreeCoords);
		}
	}
	if (LowerRightWallData.StartEndCoords.Y > 0 && UpperRightWallData.StartEndCoords.Y > 0)
	{
		TArray<int32> WallBothSideFreeCoords;

		const int32 StartCoord = FMath::Max(LowerRightWallData.StartEndCoords.X, UpperRightWallData.StartEndCoords.X);

		for (int32 i = StartCoord; i < TileFraction; ++i)
		{
			WallBothSideFreeCoords.Add(i);
		}
		RightWallRoomData.StraightRoadCoord = TArray_RandomStream(GenerationStream, WallBothSideFreeCoords);

		WallBothSideFreeCoords.Remove(RightWallRoomData.StraightRoadCoord);

		bRightRoomUpper = Bool_RandomStream;

		// For now shifted corner bridge will not align correctly
		WallBothSideFreeCoords.Remove(StartCoord);

		if (WallBothSideFreeCoords.Num())
		{
			RightBridgeCoord = TArray_RandomStream(GenerationStream, WallBothSideFreeCoords);
		}
	}
	// Lower left (straight wall)
	CreateStraightWall(RoadInfo.StraightRoadCoord, LowerLeftWallData.StartEndCoords, RoadInfo.bHorizontalOriented, false, LowerLeftWallData.bFirstCorner, LowerLeftWallData.bLastCorner, LowerLeftWallData.bCreateEntrance, BottomLeftCorridorStartCoords, LeftBridgeCoord, BottomLeftBridgeEntranceCoords, bLeftRoomUpper ? PlaceholderWallRoomData : LeftWallRoomData);

	// Lower right (straight wall)
	CreateStraightWall(RoadInfo.StraightRoadCoord, LowerRightWallData.StartEndCoords, RoadInfo.bHorizontalOriented, false, LowerRightWallData.bFirstCorner, LowerRightWallData.bLastCorner, LowerRightWallData.bCreateEntrance, LowerRightCorridorStartCoords, RightBridgeCoord, LowerRightBridgeEntranceCoords, bRightRoomUpper ? PlaceholderWallRoomData : RightWallRoomData);

	// Upper left (straight wall)
	CreateStraightWall(RoadInfo.StraightRoadCoord, UpperLeftWallData.StartEndCoords, RoadInfo.bHorizontalOriented, true, UpperLeftWallData.bFirstCorner, UpperLeftWallData.bLastCorner, UpperLeftWallData.bCreateEntrance, UpperLeftCorridorStartCoords, LeftBridgeCoord, UpperLeftBridgeEntranceCoords, bLeftRoomUpper ? LeftWallRoomData : PlaceholderWallRoomData);

	// Upper right (straight wall)
	CreateStraightWall(RoadInfo.StraightRoadCoord, UpperRightWallData.StartEndCoords, RoadInfo.bHorizontalOriented, true, UpperRightWallData.bFirstCorner, UpperRightWallData.bLastCorner, UpperRightWallData.bCreateEntrance, TopRightCorridorStartCoords, RightBridgeCoord, TopRightBridgeEntranceCoords, bRightRoomUpper ? RightWallRoomData : PlaceholderWallRoomData);

	// Ceiling above straight road
	CreateStraightCeiling(RoadInfo.StraightRoadCoord, {0, TileFraction - 1}, RoadInfo.bHorizontalOriented, {1, 3});

	bBottomLeftCorridorSecondFloor |= BottomLeftCorridorStartCoords != INDEX_NONE && LeftBridgeCoord != INDEX_NONE;

	bTopRightCorridorSecondFloor |= TopRightCorridorStartCoords != INDEX_NONE && RightBridgeCoord != INDEX_NONE;

	// Swap lower right and upper left for vertical oriented
	if (RoadInfo.bHorizontalOriented)
	{
		bBottomRightCorridorSecondFloor |= BottomRightCorridorStartCoords != INDEX_NONE && RightBridgeCoord != INDEX_NONE;

		bTopLeftCorridorSecondFloor |= TopLeftCorridorStartCoords != INDEX_NONE && LeftBridgeCoord != INDEX_NONE;

		BottomRightBridgeEntranceCoords = LowerRightBridgeEntranceCoords;

		BottomRightCorridorStartCoords = LowerRightCorridorStartCoords;

		BottomRightCorridorEndCoords = LowerRightCorridorEndCoords;

		TopLeftBridgeEntranceCoords = UpperLeftBridgeEntranceCoords;

		TopLeftCorridorStartCoords = UpperLeftCorridorStartCoords;

		TopLeftCorridorEndCoords = UpperLeftCorridorEndCoords;
	}
	else
	{
		bBottomRightCorridorSecondFloor |= BottomRightCorridorStartCoords != INDEX_NONE && LeftBridgeCoord != INDEX_NONE;

		bTopLeftCorridorSecondFloor |= TopLeftCorridorStartCoords != INDEX_NONE && RightBridgeCoord != INDEX_NONE;

		TopLeftBridgeEntranceCoords = LowerRightBridgeEntranceCoords;

		TopLeftCorridorStartCoords = LowerRightCorridorStartCoords;

		TopLeftCorridorEndCoords = LowerRightCorridorEndCoords;

		BottomRightBridgeEntranceCoords = UpperLeftBridgeEntranceCoords;

		BottomRightCorridorStartCoords = UpperLeftCorridorStartCoords;

		BottomRightCorridorEndCoords = UpperLeftCorridorEndCoords;
	}
}

void ATunnelAreaSquare::CreateStraightWall(const int32 InStraightCoords, const FIntPoint& InStartEndCoords, const bool bHorizontal, const bool bUpperSide, const bool bFirstCorner, const bool bLastCorner, const bool bCreateEntrance, FIntPoint& OutCorridorEntranceCoords, int32 InActivityBridgeCoords, FIntPoint& OutBridgeEntranceCoords, FWallRoomData& InOutWallRoomData)
{
	const float TileSize = SquareSize / TileFraction;

	// Multiplication by 4 is done later
	if (bCreateEntrance)
	{
		OutCorridorEntranceCoords.Y = GenerationStream.RandRange(InStartEndCoords.X, InStartEndCoords.Y);
	}
	if (InActivityBridgeCoords != INDEX_NONE)
	{
		OutBridgeEntranceCoords.Y = InActivityBridgeCoords;
	}
	bool bShiftCornerEntrance = false;

	for (int32 i = InStartEndCoords.X; i <= InStartEndCoords.Y; ++i)
	{
		const bool bFirst = i == InStartEndCoords.X;

		const bool bLast = i == InStartEndCoords.Y;

		bool bShiftCorner = false;

		FVector LocationOffset = {i * TileSize, InStraightCoords * TileSize - ROAD_SCALED_WIDTH / 2, 0.0f};

		FRotator RotationOffset = FRotator::ZeroRotator;

		FVector ActorScale = {1.0f, 1.0f, 1.0f};

		FString WallStraightType = FString();

		FIntPoint FourthLocalRange = {0, 3};

		// Corner or normal
		if (bFirstCorner && bFirst)
		{
			WallStraightType = TEXT("WallStraight_Corner");

			bShiftCorner = true;

			LocationOffset.X += ROAD_SCALED_WIDTH / 2;

			FourthLocalRange.X = 1;
		}
		else if (bLastCorner && bLast)
		{
			WallStraightType = TEXT("WallStraight_Corner");

			FourthLocalRange.Y = 2;
		}
		else
		{
			WallStraightType = TEXT("WallStraight_Default");
		}
		// Entrance
		if (bCreateEntrance && i == OutCorridorEntranceCoords.Y)
		{
			WallStraightType += TEXT("_Entrance");

			if (bShiftCorner)
			{
				bShiftCornerEntrance = true;
			}
		}
		// Activity
		if (i == InActivityBridgeCoords)
		{
			WallStraightType += TEXT("_Bridge");
		}
		else if (i == InOutWallRoomData.StraightRoadCoord)
		{
			WallStraightType += TEXT("_Room");
		}
		if (bUpperSide)
		{
			LocationOffset.Y += ROAD_SCALED_WIDTH;

			ActorScale.Y *= -1.0f;
		}
		if (!bHorizontal)
		{
			Swap(LocationOffset.X, LocationOffset.Y);

			RotationOffset.Yaw += 90.0f;

			ActorScale.Y *= -1.0f;

			MarkWallDetailing({InStraightCoords, i}, bHorizontal, bUpperSide, MASK_RoadDetailArea, FourthLocalRange);
		}
		else
		{
			MarkWallDetailing({i, InStraightCoords}, bHorizontal, bUpperSide, MASK_RoadDetailArea, FourthLocalRange);
		}
		AActor*& WallActor = DetailActorArray.Add_GetRef(SpawnActorFromDataTable(FName(WallStraightType), FTransform(RotationOffset, LocationOffset, ActorScale)));

		if (i == InOutWallRoomData.StraightRoadCoord)
		{
			InOutWallRoomData.WallActor = Cast<AGeneratedDetailActor>(WallActor);
		}
	}
	if (bCreateEntrance)
	{
		OutCorridorEntranceCoords.X = InStraightCoords;

		OutCorridorEntranceCoords *= 4;

		if (bUpperSide)
		{
			OutCorridorEntranceCoords.X += WALL_ENTRANCE_DEPTH;
		}
		else
		{
			OutCorridorEntranceCoords.X -= WALL_ENTRANCE_DEPTH;
		}
		OutCorridorEntranceCoords.Y += WALL_ENTRANCE_BIAS;

		if (bShiftCornerEntrance)
		{
			OutCorridorEntranceCoords.Y += 1;
		}
		if (bHorizontal)
		{
			Swap(OutCorridorEntranceCoords.X, OutCorridorEntranceCoords.Y);
		}
	}
	if (InActivityBridgeCoords != INDEX_NONE)
	{
		OutBridgeEntranceCoords.X = InStraightCoords;

		OutBridgeEntranceCoords *= 4;

		if (bUpperSide)
		{
			OutBridgeEntranceCoords.X += WALL_ENTRANCE_DEPTH;
		}
		else
		{
			OutBridgeEntranceCoords.X -= WALL_ENTRANCE_DEPTH;
		}
		OutBridgeEntranceCoords.Y += WALL_ENTRANCE_BIAS_BRIDGE;

		if (bHorizontal)
		{
			Swap(OutBridgeEntranceCoords.X, OutBridgeEntranceCoords.Y);
		}
	}
}

void ATunnelAreaSquare::CreateTangentWall(UStaticMesh* InStaticMesh, const FIntPoint& InStartCoords, const FIntPoint& InEndCoords, const bool bUpperSide, const bool bRightSide, const bool bHorizontalOriented)
{
	const float TileSize = SquareSize / TileFraction;

	ASplineMeshActor* WallActor = GetWorld()->SpawnActor<ASplineMeshActor>();

	WallActor->GetRootComponent()->SetMobility(EComponentMobility::Movable);

	WallActor->AttachToActor(this, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true));

	USplineMeshComponent* WallSpline = WallActor->GetSplineMeshComponent();

	WallSpline->SetStaticMesh(InStaticMesh);

	FVector SplineStartDelta = FVector::ZeroVector;

	FVector SplineEndDelta = FVector::ZeroVector;

	FVector2D SplineScale = {1.0f, WALL_SCALE};

	if (bUpperSide)
	{
		SplineStartDelta.Y -= ROAD_SCALED_WIDTH / 2;

		SplineStartDelta.X += ROAD_SCALED_WIDTH / 2;

		SplineEndDelta.Y -= ROAD_SCALED_WIDTH / 2;

		if (bRightSide)
		{
			SplineEndDelta.Y += ROAD_SCALED_WIDTH;

			SplineStartDelta.Y += ROAD_SCALED_WIDTH;
		}
		else
		{
			SplineScale.X *= -1.0f;
		}
	}
	else
	{
		SplineStartDelta.Y -= ROAD_SCALED_WIDTH / 2;

		SplineEndDelta.X -= ROAD_SCALED_WIDTH / 2;

		if (bRightSide)
		{
			SplineStartDelta.Y += ROAD_SCALED_WIDTH;

			SplineEndDelta.Y += ROAD_SCALED_WIDTH / 2;
		}
		else
		{
			SplineEndDelta.Y -= ROAD_SCALED_WIDTH / 2;

			SplineScale.X *= -1.0f;
		}
	}
	if (bHorizontalOriented)
	{
		Swap(SplineStartDelta.X, SplineStartDelta.Y);

		Swap(SplineEndDelta.X, SplineEndDelta.Y);
	}
	FVector SplineStartPos = FVector(InStartCoords.X * TileSize, InStartCoords.Y * TileSize, 0.0f) + SplineStartDelta;

	FVector SplineEndPos = FVector(InEndCoords.X * TileSize, InEndCoords.Y * TileSize, 0.0f) + SplineEndDelta;

	FVector SplineStartTangent = SplineEndPos - SplineStartPos;

	FVector SplineEndTangent = SplineStartTangent;

	if (bHorizontalOriented)
	{
		SplineStartTangent.X = 0.0f;

		SplineEndTangent.Y = 0.0f;

		SplineScale.X *= -1.0f;
	}
	else
	{
		SplineStartTangent.Y = 0.0f;

		SplineEndTangent.X = 0.0f;
	}
	if (bUpperSide)
	{
		Swap(SplineStartTangent, SplineEndTangent);
	}
	WallSpline->SetStartScale(SplineScale, false);

	WallSpline->SetEndScale(SplineScale, false);

	WallSpline->SetStartAndEnd(SplineStartPos, SplineStartTangent, SplineEndPos, SplineEndTangent);

	DetailActorArray.Add(WallActor);
}

void ATunnelAreaSquare::CreateStraightCeiling(const int32 InStraightCoords, const FIntPoint& InStartEndCoords, const bool bHorizontal, FIntPoint InMinMaxOpen)
{
	if (DISABLE_CEILING)
	{
		return;
	}
	const float TileSize = SquareSize / TileFraction;

	const int32 Length = InStartEndCoords.Y - InStartEndCoords.X + 1;

	check(Length > 0);

	const int32 OpenLength = GenerationStream.RandRange(InMinMaxOpen.X, InMinMaxOpen.Y);

	int32 OpenStart = INDEX_NONE;

	int32 OpenEnd = INDEX_NONE;

	if (OpenLength <= Length)
	{
		if (OpenLength > 0)
		{
			OpenStart = GenerationStream.RandRange(InStartEndCoords.X, InStartEndCoords.Y - OpenLength + 1);

			OpenEnd = OpenStart + OpenLength - 1;
		}
	}
	for (int32 i = InStartEndCoords.X; i <= InStartEndCoords.Y; ++i)
	{
		FVector LocationOffset = {InStraightCoords * TileSize - ROAD_SCALED_WIDTH / 2, i * TileSize, WALL_HEIGHT};

		FRotator RotationOffset = FRotator::ZeroRotator;

		FVector ActorScale = {1.0f, 1.0f, 1.0f};

		FName CeilingStraightType = NAME_None;

		if (i >= OpenStart && i <= OpenEnd)
		{
			CeilingStraightType = FName(TEXT("CeilingStraight_Open"));
		}
		else
		{
			CeilingStraightType = FName(TEXT("CeilingStraight_Default"));
		}
		if (bHorizontal)
		{
			Swap(LocationOffset.X, LocationOffset.Y);
		}
		else
		{
			RotationOffset.Yaw += 90.0f;

			ActorScale.Y *= -1.0f;
		}
		DetailActorArray.Add(SpawnActorFromDataTable(CeilingStraightType, FTransform(RotationOffset, LocationOffset, ActorScale)));

	}
}

void ATunnelAreaSquare::CreateStretchableFloorAndCeiling(const bool bUpperSide)
{
	const float TileSize = SquareSize / TileFraction;

	FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	FVector LocationStart = FVector::ZeroVector;

	FVector LocationEnd = FVector::ZeroVector;

	if (bUpperSide)
	{
		LocationStart = {RoadInfo.UpperTangentRoadStartEndCoords.GetMin() * TileSize - ROAD_SCALED_WIDTH / 2, RoadInfo.StraightRoadCoord * TileSize + ROAD_SCALED_WIDTH / 2, 0.0f};

		LocationEnd = {RoadInfo.UpperTangentRoadStartEndCoords.GetMax() * TileSize + ROAD_SCALED_WIDTH / 2, SquareSize, 0.0f};
	}
	else
	{
		LocationStart = {RoadInfo.LowerTangentRoadStartEndCoords.GetMin() * TileSize - ROAD_SCALED_WIDTH / 2, 0.0f, 0.0f};

		LocationEnd = {RoadInfo.LowerTangentRoadStartEndCoords.GetMax() * TileSize + ROAD_SCALED_WIDTH / 2, RoadInfo.StraightRoadCoord * TileSize - ROAD_SCALED_WIDTH / 2, 0.0f};
	}
	if (!RoadInfo.bHorizontalOriented)
	{
		if (bUpperSide)
		{
			//LocationStart.Y += ROAD_SCALED_WIDTH;
		}
		else
		{
			//LocationEnd.Y -= ROAD_SCALED_WIDTH;
		}
		Swap(LocationStart.X, LocationStart.Y);

		Swap(LocationEnd.X, LocationEnd.Y);
	}
	FVector ActorScale = {(LocationEnd.X - LocationStart.X) / SEGMENT_BASE_SIZE, (LocationEnd.Y - LocationStart.Y) / SEGMENT_BASE_SIZE, 1.0f};

	DetailActorArray.Add(SpawnActorFromDataTable(TEXT("FloorStretchable_Default"), FTransform(FRotator::ZeroRotator, LocationStart, ActorScale)));

	if (DISABLE_CEILING)
	{
		return;
	}
	LocationStart.Z += WALL_HEIGHT;

	LocationEnd.Z += WALL_HEIGHT;

	DetailActorArray.Add(SpawnActorFromDataTable(TEXT("CeilingStretchable_Default"), FTransform(FRotator::ZeroRotator, LocationStart, ActorScale)));
}
