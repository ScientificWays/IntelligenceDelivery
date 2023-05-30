// Scientific Ways

#include "Procedural/TunnelAreaSquare.h"

void ATunnelAreaSquare::UpdateSecondFloorBoolDataFromPreviousSquare()
{
	const FCorridorInfo& CorridorInfo = SquareInfoTunnel.CorridorInfo;

	if (ATunnelAreaSquare* PreviousAreaSquare = Cast<ATunnelAreaSquare>(SquareInfo.PreviousAreaSquare))
	{
		const int32& PreviousResolveDirection = SquareInfo.PreviousResolveDirection;

		if (PreviousResolveDirection == RESOLVE_TOP)
		{
			bBottomLeftCorridorSecondFloor |= BottomLeftCorridorStartCoords != INDEX_NONE && PreviousAreaSquare->bTopLeftCorridorSecondFloor;

			bBottomRightCorridorSecondFloor |= BottomRightCorridorStartCoords != INDEX_NONE && PreviousAreaSquare->bTopRightCorridorSecondFloor;
		}
		if (PreviousResolveDirection == RESOLVE_RIGHT)
		{
			bBottomLeftCorridorSecondFloor |= BottomLeftCorridorStartCoords != INDEX_NONE && PreviousAreaSquare->bBottomRightCorridorSecondFloor;
			
			bTopLeftCorridorSecondFloor |= TopLeftCorridorStartCoords != INDEX_NONE && PreviousAreaSquare->bTopRightCorridorSecondFloor;
		}
		if (PreviousResolveDirection == RESOLVE_BOTTOM)
		{
			bTopLeftCorridorSecondFloor |= TopLeftCorridorStartCoords != INDEX_NONE && PreviousAreaSquare->bBottomLeftCorridorSecondFloor;
			
			bTopRightCorridorSecondFloor |= TopRightCorridorStartCoords != INDEX_NONE && PreviousAreaSquare->bBottomRightCorridorSecondFloor;
		}
		if (PreviousResolveDirection == RESOLVE_LEFT)
		{
			bBottomRightCorridorSecondFloor |= BottomRightCorridorStartCoords != INDEX_NONE && PreviousAreaSquare->bBottomLeftCorridorSecondFloor;
			
			bTopRightCorridorSecondFloor |= TopRightCorridorStartCoords != INDEX_NONE && PreviousAreaSquare->bTopLeftCorridorSecondFloor;
		}
	}
}

void ATunnelAreaSquare::MarkCorridorsAndRooms()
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

	if (BottomLeftCorridorStartCoords != INDEX_NONE)
	{
		if (BottomLeftCorridorEndCoords != INDEX_NONE)
		{
			FIntPoint StartCoords = BottomLeftCorridorStartCoords;

			FIntPoint EndCoords = BottomLeftCorridorEndCoords;

			if (!RoadInfo.bHorizontalOriented)
			{
				Swap(StartCoords, EndCoords);
			}
			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(EndCoords, MiddleCoords, true, false, true);
			{
				FIntPoint MinRoomAreaCoords = {StartCoords.X + 1, MiddleCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {EndCoords.X - 1, StartCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_BOTTOM : RESOLVE_LEFT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
			if (RoadInfo.bHorizontalOriented && bHasBottomSideCorridorCoordBelow)
			{
				FIntPoint MinRoomAreaCoords = {StartCoords.X + 1, 1};

				FIntPoint MaxRoomAreaCoords = {EndCoords.X - 1, MiddleCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_TOP : RESOLVE_LEFT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bHasBottomSideCorridorCoordBelow)
		{
			FIntPoint StartCoords = BottomLeftCorridorStartCoords;

			FIntPoint EndCoords = {CorridorInfo.BottomSideFourthCoord, 0};

			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			if (!RoadInfo.bHorizontalOriented)
			{
				MiddleCoords = {EndCoords.X, StartCoords.Y};
			}
			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(MiddleCoords, EndCoords, false, false, true);

			if (!RoadInfo.bHorizontalOriented)
			{
				FIntPoint MinRoomAreaCoords = {EndCoords.X + 1, 1};

				FIntPoint MaxRoomAreaCoords = {StartCoords.X - 1, StartCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_BOTTOM : RESOLVE_LEFT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bHasLeftSideCorridorCoordBelow)
		{
			FIntPoint StartCoords = BottomLeftCorridorStartCoords;

			FIntPoint EndCoords = {0, CorridorInfo.LeftSideFourthCoord};

			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			if (!RoadInfo.bHorizontalOriented)
			{
				MiddleCoords = {EndCoords.X, StartCoords.Y};
			}
			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(MiddleCoords, EndCoords, false, false, true);

			if (RoadInfo.bHorizontalOriented)
			{
				FIntPoint MinRoomAreaCoords = {1, MiddleCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {StartCoords.X - 1, StartCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_BOTTOM : RESOLVE_RIGHT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bBottomLeftCorridorSecondFloor)
		{
			FIntPoint StaircaseCoords = INDEX_NONE;

			// For simplicity place in area only until entrance, but not entire bottom left side
			if (MarkStaircaseTileInArea({0, 0}, BottomLeftCorridorStartCoords.ComponentMax(2), StaircaseCoords))
			{
				if (BottomLeftBridgeEntranceCoords != INDEX_NONE)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = BottomLeftBridgeEntranceCoords;

					FIntPoint MiddleCoords = {EndCoords.X, StartCoords.Y};

					if (!RoadInfo.bHorizontalOriented)
					{
						MiddleCoords =  {StartCoords.X, EndCoords.Y};
					}
					MarkCorridorLine(StartCoords, MiddleCoords, false, false, false);

					MarkCorridorLine(EndCoords, MiddleCoords, true, false, false);
				}
				if (bHasBottomSideCorridorCoordBelow)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = {CorridorInfo.BottomSideFourthCoord, 0};

					FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

					MarkCorridorLine(StartCoords, MiddleCoords, false, false, false);

					MarkCorridorLine(MiddleCoords, EndCoords, false, false, false);
				}
				if (bHasLeftSideCorridorCoordBelow)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = {0, CorridorInfo.LeftSideFourthCoord};

					FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

					MarkCorridorLine(StartCoords, MiddleCoords, true, false, false);

					MarkCorridorLine(MiddleCoords, EndCoords, false, false, false);
				}
			}
			else
			{
				// Probably entrance is in the very first coord
				checkNoEntry();
			}
		}
	}
	if (BottomRightCorridorStartCoords != INDEX_NONE)
	{
		if (BottomRightCorridorEndCoords != INDEX_NONE)
		{
			FIntPoint StartCoords = BottomRightCorridorStartCoords;

			FIntPoint EndCoords = BottomRightCorridorEndCoords;

			if (!RoadInfo.bHorizontalOriented)
			{
				Swap(StartCoords, EndCoords);
			}
			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(EndCoords, MiddleCoords, true, false, true);
			{
				FIntPoint MinRoomAreaCoords = {EndCoords.X + 1, MiddleCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {StartCoords.X - 1, StartCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_BOTTOM : RESOLVE_RIGHT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
			if (RoadInfo.bHorizontalOriented && bHasBottomSideCorridorCoordAbove)
			{
				FIntPoint MinRoomAreaCoords = {EndCoords.X + 1, 1};

				FIntPoint MaxRoomAreaCoords = {StartCoords.X - 1, MiddleCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_TOP : RESOLVE_LEFT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bHasBottomSideCorridorCoordAbove)
		{
			FIntPoint StartCoords = BottomRightCorridorStartCoords;

			FIntPoint EndCoords = {CorridorInfo.BottomSideFourthCoord, 0};

			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			if (!RoadInfo.bHorizontalOriented)
			{
				MiddleCoords = {EndCoords.X, StartCoords.Y};
			}
			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(MiddleCoords, EndCoords, false, false, true);

			if (!RoadInfo.bHorizontalOriented)
			{
				FIntPoint MinRoomAreaCoords = {StartCoords.X + 1, 1};

				FIntPoint MaxRoomAreaCoords = {MiddleCoords.X - 1, MiddleCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_TOP : RESOLVE_RIGHT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bHasRightSideCorridorCoordBelow)
		{
			FIntPoint StartCoords = BottomRightCorridorStartCoords;

			FIntPoint EndCoords = {TileFraction * 4 - 1, CorridorInfo.RightSideFourthCoord};

			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			if (!RoadInfo.bHorizontalOriented)
			{
				MiddleCoords = {EndCoords.X, StartCoords.Y};
			}
			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(MiddleCoords, EndCoords, false, false, true);

			if (RoadInfo.bHorizontalOriented)
			{
				FIntPoint MinRoomAreaCoords = {MiddleCoords.X + 1, MiddleCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {EndCoords.X - 1, StartCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_BOTTOM : RESOLVE_LEFT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bBottomRightCorridorSecondFloor)
		{
			FIntPoint StaircaseCoords = INDEX_NONE;

			// For simplicity place in area only from entrance, but not entire bottom right side
			if (MarkStaircaseTileInArea(BottomRightCorridorStartCoords.ComponentMax(2), {TileFraction * 4 - 1, 0}, StaircaseCoords))
			{
				if (BottomRightBridgeEntranceCoords != INDEX_NONE)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = BottomRightBridgeEntranceCoords;

					FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

					MarkCorridorLine(StartCoords, MiddleCoords, false, false, false);

					MarkCorridorLine(EndCoords, MiddleCoords, true, false, false);
				}
				if (bHasBottomSideCorridorCoordAbove)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = {CorridorInfo.BottomSideFourthCoord, 0};

					FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

					MarkCorridorLine(StartCoords, MiddleCoords, false, false, false);

					MarkCorridorLine(MiddleCoords, EndCoords, false, false, false);
				}
				if (bHasRightSideCorridorCoordBelow)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = {TileFraction * 4 - 1, CorridorInfo.RightSideFourthCoord};

					FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

					MarkCorridorLine(StartCoords, MiddleCoords, false, false, false);

					MarkCorridorLine(MiddleCoords, EndCoords, false, false, false);
				}
			}
			else
			{
				checkNoEntry();
			}
		}
	}
	if (TopLeftCorridorStartCoords != INDEX_NONE)
	{
		if (TopLeftCorridorEndCoords != INDEX_NONE)
		{
			FIntPoint StartCoords = TopLeftCorridorStartCoords;

			FIntPoint EndCoords = TopLeftCorridorEndCoords;

			if (!RoadInfo.bHorizontalOriented)
			{
				Swap(StartCoords, EndCoords);
			}
			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(EndCoords, MiddleCoords, true, false, true);
			{
				FIntPoint MinRoomAreaCoords = {StartCoords.X + 1, StartCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {EndCoords.X - 1, EndCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_TOP : RESOLVE_LEFT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
			if (RoadInfo.bHorizontalOriented && bHasTopSideCorridorCoordBelow)
			{
				FIntPoint MinRoomAreaCoords = {MiddleCoords.X + 1, MiddleCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {EndCoords.X - 1, TileFraction * 4 - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_BOTTOM : RESOLVE_LEFT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bHasTopSideCorridorCoordBelow)
		{
			FIntPoint StartCoords = TopLeftCorridorStartCoords;

			FIntPoint EndCoords = {CorridorInfo.TopSideFourthCoord, TileFraction * 4 - 1};

			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			if (!RoadInfo.bHorizontalOriented)
			{
				MiddleCoords = {EndCoords.X, StartCoords.Y};
			}
			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(MiddleCoords, EndCoords, false, false, true);

			if (!RoadInfo.bHorizontalOriented)
			{
				FIntPoint MinRoomAreaCoords = {MiddleCoords.X + 1, MiddleCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {StartCoords.X - 1, EndCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_BOTTOM : RESOLVE_LEFT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bHasLeftSideCorridorCoordAbove)
		{
			FIntPoint StartCoords = TopLeftCorridorStartCoords;

			FIntPoint EndCoords = {0, CorridorInfo.LeftSideFourthCoord};

			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			if (!RoadInfo.bHorizontalOriented)
			{
				MiddleCoords = {EndCoords.X, StartCoords.Y};
			}
			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(MiddleCoords, EndCoords, false, false, true);

			if (RoadInfo.bHorizontalOriented)
			{
				FIntPoint MinRoomAreaCoords = {1, StartCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {MiddleCoords.X - 1, MiddleCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_TOP : RESOLVE_RIGHT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bTopLeftCorridorSecondFloor)
		{
			FIntPoint StaircaseCoords = INDEX_NONE;

			// For simplicity place in area only from entrance, but not entire bottom right side
			if (MarkStaircaseTileInArea(TopLeftCorridorStartCoords.ComponentMax(2), {0, TileFraction * 4 - 1}, StaircaseCoords))
			{
				if (TopLeftBridgeEntranceCoords != INDEX_NONE)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = TopLeftBridgeEntranceCoords;

					FIntPoint MiddleCoords = {EndCoords.X, StartCoords.Y};

					if (!RoadInfo.bHorizontalOriented)
					{
						MiddleCoords =  {StartCoords.X, EndCoords.Y};
					}
					MarkCorridorLine(StartCoords, MiddleCoords, false, false, false);

					MarkCorridorLine(EndCoords, MiddleCoords, true, false, false);
				}
				if (bHasTopSideCorridorCoordBelow)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = {CorridorInfo.TopSideFourthCoord, TileFraction * 4 - 1};

					FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

					MarkCorridorLine(StartCoords, MiddleCoords, false, false, false);

					MarkCorridorLine(MiddleCoords, EndCoords, false, false, false);
				}
				if (bHasLeftSideCorridorCoordAbove)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = {0, CorridorInfo.LeftSideFourthCoord};

					FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

					MarkCorridorLine(StartCoords, MiddleCoords, false, false, false);

					MarkCorridorLine(MiddleCoords, EndCoords, false, false, false);
				}
			}
			else
			{
				checkNoEntry();
			}
		}
	}
	if (TopRightCorridorStartCoords != INDEX_NONE)
	{
		if (TopRightCorridorEndCoords != INDEX_NONE)
		{
			FIntPoint StartCoords = TopRightCorridorStartCoords;

			FIntPoint EndCoords = TopRightCorridorEndCoords;

			if (!RoadInfo.bHorizontalOriented)
			{
				Swap(StartCoords, EndCoords);
			}
			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(EndCoords, MiddleCoords, true, false, true);
			{
				FIntPoint MinRoomAreaCoords = {EndCoords.X + 1, StartCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {MiddleCoords.X - 1, MiddleCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_TOP : RESOLVE_RIGHT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
			if (RoadInfo.bHorizontalOriented && bHasTopSideCorridorCoordAbove)
			{
				FIntPoint MinRoomAreaCoords = {EndCoords.X + 1, EndCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {StartCoords.X - 1, TileFraction * 4 - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_BOTTOM : RESOLVE_RIGHT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bHasTopSideCorridorCoordAbove)
		{
			FIntPoint StartCoords = TopRightCorridorStartCoords;

			FIntPoint EndCoords = {CorridorInfo.TopSideFourthCoord, TileFraction * 4 - 1};

			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			if (!RoadInfo.bHorizontalOriented)
			{
				MiddleCoords = {EndCoords.X, StartCoords.Y};
			}
			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(MiddleCoords, EndCoords, false, false, true);

			if (!RoadInfo.bHorizontalOriented)
			{
				FIntPoint MinRoomAreaCoords = {StartCoords.X + 1, StartCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {EndCoords.X - 1, EndCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_BOTTOM : RESOLVE_RIGHT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bHasRightSideCorridorCoordAbove)
		{
			FIntPoint StartCoords = TopRightCorridorStartCoords;

			FIntPoint EndCoords = {TileFraction * 4 - 1, CorridorInfo.RightSideFourthCoord};

			FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

			if (!RoadInfo.bHorizontalOriented)
			{
				MiddleCoords = {EndCoords.X, StartCoords.Y};
			}
			MarkCorridorLine(StartCoords, MiddleCoords, true, false, true);

			MarkCorridorLine(MiddleCoords, EndCoords, false, false, true);

			if (RoadInfo.bHorizontalOriented)
			{
				FIntPoint MinRoomAreaCoords = {StartCoords.X + 1, StartCoords.Y + 1};

				FIntPoint MaxRoomAreaCoords = {EndCoords.X - 1, EndCoords.Y - 1};

				const int32 EntranceDirection = Bool_RandomStream ? RESOLVE_BOTTOM : RESOLVE_RIGHT;

				MarkRoomArea(MinRoomAreaCoords, MaxRoomAreaCoords, EntranceDirection, true);
			}
		}
		if (bTopRightCorridorSecondFloor)
		{
			FIntPoint StaircaseCoords = INDEX_NONE;

			// For simplicity place in area only from entrance, but not entire bottom right side
			if (MarkStaircaseTileInArea(TopRightCorridorStartCoords.ComponentMax(2), {TileFraction * 4 - 1, TileFraction * 4 - 1}, StaircaseCoords))
			{
				if (TopRightBridgeEntranceCoords != INDEX_NONE)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = TopRightBridgeEntranceCoords;

					FIntPoint MiddleCoords = {EndCoords.X, StartCoords.Y};

					if (!RoadInfo.bHorizontalOriented)
					{
						MiddleCoords = {StartCoords.X, EndCoords.Y};
					}
					MarkCorridorLine(StartCoords, MiddleCoords, false, false, false);

					MarkCorridorLine(EndCoords, MiddleCoords, true, false, false);
				}
				if (bHasTopSideCorridorCoordAbove)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = {CorridorInfo.TopSideFourthCoord, TileFraction * 4 - 1};

					FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

					MarkCorridorLine(StartCoords, MiddleCoords, false, false, false);

					MarkCorridorLine(MiddleCoords, EndCoords, false, false, false);
				}
				if (bHasRightSideCorridorCoordAbove)
				{
					FIntPoint StartCoords = StaircaseCoords;

					FIntPoint EndCoords = {TileFraction * 4 - 1, CorridorInfo.RightSideFourthCoord};

					FIntPoint MiddleCoords = {StartCoords.X, EndCoords.Y};

					MarkCorridorLine(StartCoords, MiddleCoords, false, false, false);

					MarkCorridorLine(MiddleCoords, EndCoords, false, false, false);
				}
			}
			else
			{
				checkNoEntry();
			}
		}
	}
}

void ATunnelAreaSquare::MarkCorridorLine(FIntPoint InStartFourthCoords, FIntPoint InEndFourthCoords, const bool bStartEntrance, const bool bEndEntrance, const bool bFirstFloor)
{
	const float TileSize = SquareSize / TileFraction;

	const float FourthTileSize = TileSize / 4.0f;

	TArray<uint16>& FourthTileMaskArray = bFirstFloor ? Floor1FourthTileMaskArray : Floor2FourthTileMaskArray;

	const bool bStraightX = InStartFourthCoords.Y == InEndFourthCoords.Y;

	if (bStartEntrance)
	{
		MASK_Remove(FourthTileMaskArray[InStartFourthCoords.X * (TileFraction * 4) + InStartFourthCoords.Y], MASK_Corridor);

		MASK_Add(FourthTileMaskArray[InStartFourthCoords.X * (TileFraction * 4) + InStartFourthCoords.Y], MASK_Entrance);
	}
	if (bEndEntrance)
	{
		MASK_Remove(FourthTileMaskArray[InEndFourthCoords.X * (TileFraction * 4) + InEndFourthCoords.Y], MASK_Corridor);

		MASK_Add(FourthTileMaskArray[InEndFourthCoords.X * (TileFraction * 4) + InEndFourthCoords.Y], MASK_Entrance);
	}
	if (bStraightX)
	{
		if (InStartFourthCoords.X > InEndFourthCoords.X)
		{
			Swap(InStartFourthCoords, InEndFourthCoords);
		}
		for (int32 x = InStartFourthCoords.X; x <= InEndFourthCoords.X; ++x)
		{
			int32 FourthTileIndex = x * (TileFraction * 4) + InStartFourthCoords.Y;

			if (!MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_Entrance))
			{
				MASK_Add(FourthTileMaskArray[FourthTileIndex], MASK_Corridor);
			}
		}
	}
	else
	{
		if (InStartFourthCoords.Y > InEndFourthCoords.Y)
		{
			Swap(InStartFourthCoords, InEndFourthCoords);
		}
		for (int32 y = InStartFourthCoords.Y; y <= InEndFourthCoords.Y; ++y)
		{
			int32 FourthTileIndex = InStartFourthCoords.X * (TileFraction * 4) + y;

			if (!MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_Entrance))
			{
				MASK_Add(FourthTileMaskArray[FourthTileIndex], MASK_Corridor);
			}
		}
	}
}

void ATunnelAreaSquare::MarkRoomArea(FIntPoint InMinRoomAreaCoords, FIntPoint InMaxRoomAreaCoords, const int32 InEntranceDirection, const bool bFirstFloor)
{
	if (InMinRoomAreaCoords.X > InMaxRoomAreaCoords.X || InMinRoomAreaCoords.Y > InMaxRoomAreaCoords.Y)
	{
		UE_LOG(LogProcedural, Warning, TEXT("%s MarkRoomArea() min coords exceed max coords!"), *GetName());

		return;
	}
	TArray<uint16>& FourthTileMaskArray = bFirstFloor ? Floor1FourthTileMaskArray : Floor2FourthTileMaskArray;

	const bool bVertical = InEntranceDirection == RESOLVE_LEFT || InEntranceDirection == RESOLVE_RIGHT;

	int32 TopSide = InMaxRoomAreaCoords.Y;

	int32 RightSide = InMaxRoomAreaCoords.X;

	int32 BottomSide = InMinRoomAreaCoords.Y;

	int32 LeftSide = InMinRoomAreaCoords.X;

	int32 MaxWidth = InMaxRoomAreaCoords.X - InMinRoomAreaCoords.X;

	int32 MaxHeight = InMaxRoomAreaCoords.Y - InMinRoomAreaCoords.Y;

	if (bVertical)
	{
		Swap(MaxWidth, MaxHeight);
	}
	const int32 FinalWidth = GenerationStream.RandRange(1, MaxWidth);

	const int32 FinalHeight = GenerationStream.RandRange(1, FMath::Min(FinalWidth, MaxHeight));

	if (bVertical)
	{
		BottomSide = GenerationStream.RandRange(BottomSide, TopSide - FinalWidth + 1);

		TopSide = BottomSide + FinalWidth - 1;
	}
	else
	{
		LeftSide = GenerationStream.RandRange(LeftSide, RightSide - FinalWidth + 1);

		RightSide = LeftSide + FinalWidth - 1;
	}
	if (InEntranceDirection == RESOLVE_TOP)
	{
		BottomSide = TopSide - FinalHeight + 1;

		int32 EntranceX = GenerationStream.RandRange(LeftSide, RightSide);

		int32 EntranceTileIndex = EntranceX * (TileFraction * 4) + TopSide;

		MASK_Add(FourthTileMaskArray[EntranceTileIndex + 1], MASK_RoomEntrance);
	}
	if (InEntranceDirection == RESOLVE_RIGHT)
	{
		LeftSide = RightSide - FinalHeight + 1;

		int32 EntranceY = GenerationStream.RandRange(BottomSide, TopSide);

		int32 EntranceTileIndex = RightSide * (TileFraction * 4) + EntranceY;

		MASK_Add(FourthTileMaskArray[EntranceTileIndex + (TileFraction * 4)], MASK_RoomEntrance);
	}
	if (InEntranceDirection == RESOLVE_BOTTOM)
	{
		TopSide = BottomSide + FinalHeight - 1;

		int32 EntranceX = GenerationStream.RandRange(LeftSide, RightSide);

		int32 EntranceTileIndex = EntranceX * (TileFraction * 4) + BottomSide;

		MASK_Add(FourthTileMaskArray[EntranceTileIndex - 1], MASK_RoomEntrance);
	}
	if (InEntranceDirection == RESOLVE_LEFT)
	{
		RightSide = LeftSide + FinalHeight - 1;

		int32 EntranceY = GenerationStream.RandRange(BottomSide, TopSide);

		int32 EntranceTileIndex = LeftSide * (TileFraction * 4) + EntranceY;

		MASK_Add(FourthTileMaskArray[EntranceTileIndex - (TileFraction * 4)], MASK_RoomEntrance);
	}
	for (int32 x = LeftSide; x <= RightSide; ++x)
	{
		for (int32 y = BottomSide; y <= TopSide; ++y)
		{
			int32 FourthTileIndex = x * (TileFraction * 4) + y;

			MASK_Add(FourthTileMaskArray[FourthTileIndex], MASK_Room);

			check(!MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_Corridor));
		}
	}
}

bool ATunnelAreaSquare::MarkStaircaseTileInArea(FIntPoint InMinRoomAreaCoords, FIntPoint InMaxRoomAreaCoords, FIntPoint& OutStaircaseCoords)
{
	FIntPoint AreaStart = InMinRoomAreaCoords.ComponentMin(InMaxRoomAreaCoords);

	FIntPoint AreaEnd = InMinRoomAreaCoords.ComponentMax(InMaxRoomAreaCoords);

	TArray<uint16>& FourthTileMaskArray = Floor1FourthTileMaskArray;

	TArray<int32> PossibleStaircaseCoords;

	for (int32 x = AreaStart.X; x <= AreaEnd.X; ++x)
	{
		for (int32 y = AreaStart.Y; y <= AreaEnd.Y; ++y)
		{
			int32 FourthTileIndex = x * TileFraction * 4 + y;

			bool bGoodCoord = false;

			if (MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_Corridor + MASK_Entrance))
			{
				continue;
			}
			// Top
			if (FourthTileMaskArray.IsValidIndex(FourthTileIndex + 1)
				&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex + 1], MASK_Corridor)
				&& !MASK_HasAny(FourthTileMaskArray[FourthTileIndex + 1], MASK_RoomEntrance))
			{
				bGoodCoord = true;
			}
			// Right
			if (FourthTileMaskArray.IsValidIndex(FourthTileIndex + TileFraction * 4)
				&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex + TileFraction * 4], MASK_Corridor)
				&& !MASK_HasAny(FourthTileMaskArray[FourthTileIndex + TileFraction * 4], MASK_RoomEntrance))
			{
				bGoodCoord = true;
			}
			// Bottom
			if (FourthTileMaskArray.IsValidIndex(FourthTileIndex - 1)
				&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex - 1], MASK_Corridor)
				&& !MASK_HasAny(FourthTileMaskArray[FourthTileIndex - 1], MASK_RoomEntrance))
			{
				bGoodCoord = true;
			}
			// Left
			if (FourthTileMaskArray.IsValidIndex(FourthTileIndex - TileFraction * 4)
				&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex - TileFraction * 4], MASK_Corridor)
				&& !MASK_HasAny(FourthTileMaskArray[FourthTileIndex - TileFraction * 4], MASK_RoomEntrance))
			{
				bGoodCoord = true;
			}
			if (bGoodCoord)
			{
				PossibleStaircaseCoords.Add(FourthTileIndex);
			}
		}
	}
	if (PossibleStaircaseCoords.Num())
	{
		const int32 FinalStaircaseCoord = TArray_RandomStream(GenerationStream, PossibleStaircaseCoords);

		MASK_Clear(Floor1FourthTileMaskArray[FinalStaircaseCoord]);

		MASK_Add(Floor1FourthTileMaskArray[FinalStaircaseCoord], MASK_Staircase);

		MASK_Add(Floor2FourthTileMaskArray[FinalStaircaseCoord], MASK_Staircase);

		OutStaircaseCoords = {FinalStaircaseCoord / (TileFraction * 4), FinalStaircaseCoord % (TileFraction * 4)};

		// Top
		if (FourthTileMaskArray.IsValidIndex(FinalStaircaseCoord + 1)
			&& MASK_HasAny(FourthTileMaskArray[FinalStaircaseCoord + 1], MASK_Corridor)
			&& !MASK_HasAny(FourthTileMaskArray[FinalStaircaseCoord + 1], MASK_RoomEntrance))
		{
			MASK_Add(FourthTileMaskArray[FinalStaircaseCoord + 1], MASK_StaircaseEntrance);
		}
		// Right
		else if (FourthTileMaskArray.IsValidIndex(FinalStaircaseCoord + TileFraction * 4)
			&& MASK_HasAny(FourthTileMaskArray[FinalStaircaseCoord + TileFraction * 4], MASK_Corridor)
			&& !MASK_HasAny(FourthTileMaskArray[FinalStaircaseCoord + TileFraction * 4], MASK_RoomEntrance))
		{
			MASK_Add(FourthTileMaskArray[FinalStaircaseCoord + TileFraction * 4], MASK_StaircaseEntrance);
		}
		// Bottom
		else if (FourthTileMaskArray.IsValidIndex(FinalStaircaseCoord - 1)
			&& MASK_HasAny(FourthTileMaskArray[FinalStaircaseCoord - 1], MASK_Corridor)
			&& !MASK_HasAny(FourthTileMaskArray[FinalStaircaseCoord - 1], MASK_RoomEntrance))
		{
			MASK_Add(FourthTileMaskArray[FinalStaircaseCoord - 1], MASK_StaircaseEntrance);
		}
		// Left
		else 
		{
			check(FourthTileMaskArray.IsValidIndex(FinalStaircaseCoord - TileFraction * 4)
				&& MASK_HasAny(FourthTileMaskArray[FinalStaircaseCoord - TileFraction * 4], MASK_Corridor)
				&& !MASK_HasAny(FourthTileMaskArray[FinalStaircaseCoord - TileFraction * 4], MASK_RoomEntrance));

			MASK_Add(FourthTileMaskArray[FinalStaircaseCoord - TileFraction * 4], MASK_StaircaseEntrance);
		}
		return true;
	}
	else
	{
		return false;
	}
}

void ATunnelAreaSquare::HandleBridgeBlockedCorridors()
{
	const float TileSize = SquareSize / TileFraction;

	const float FourthTileSize = TileSize / 4.0f;

	const FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	// Block bottom left
	if (BottomLeftBridgeEntranceCoords != INDEX_NONE && !bBottomLeftCorridorSecondFloor)
	{
		FVector BlockOffset = {BottomLeftBridgeEntranceCoords.X * FourthTileSize, BottomLeftBridgeEntranceCoords.Y * FourthTileSize, CORRIDOR_HEIGHT};

		FRotator BlockRotator = FRotator::ZeroRotator;

		int32 FourthTileIndex = BottomLeftBridgeEntranceCoords.X * (TileFraction * 4) + BottomLeftBridgeEntranceCoords.Y;

		MASK_Add(Floor2FourthTileMaskArray[FourthTileIndex], MASK_Entrance);

		if (RoadInfo.bHorizontalOriented)
		{
			BlockOffset.Y -= FourthTileSize;

			BlockRotator.Yaw = 0.0f;

			FourthTileIndex -= 1;
		}
		else
		{
			BlockOffset.X -= FourthTileSize;

			BlockRotator.Yaw = 270.0f;

			FourthTileIndex -= TileFraction * 4;
		}
		DetailActorArray.Add(SpawnActorFromDataTable(FName(TEXT("CorridorBlock_Default")), FTransform(BlockRotator, BlockOffset)));

		MASK_Add(Floor2FourthTileMaskArray[FourthTileIndex], MASK_Corridor);
	}
	// Block bottom right
	if (BottomRightBridgeEntranceCoords != INDEX_NONE && !bBottomRightCorridorSecondFloor)
	{
		FVector BlockOffset = {BottomRightBridgeEntranceCoords.X * FourthTileSize, BottomRightBridgeEntranceCoords.Y * FourthTileSize, CORRIDOR_HEIGHT};

		FRotator BlockRotator = FRotator::ZeroRotator;

		int32 FourthTileIndex = BottomRightBridgeEntranceCoords.X * (TileFraction * 4) + BottomRightBridgeEntranceCoords.Y;

		MASK_Add(Floor2FourthTileMaskArray[FourthTileIndex], MASK_Entrance);

		if (RoadInfo.bHorizontalOriented)
		{
			BlockOffset.Y -= FourthTileSize;

			BlockRotator.Yaw = 0.0f;

			FourthTileIndex -= 1;
		}
		else
		{
			BlockOffset.X += FourthTileSize;

			BlockRotator.Yaw = 90.0f;

			FourthTileIndex += TileFraction * 4;
		}
		DetailActorArray.Add(SpawnActorFromDataTable(FName(TEXT("CorridorBlock_Default")), FTransform(BlockRotator, BlockOffset)));

		MASK_Add(Floor2FourthTileMaskArray[FourthTileIndex], MASK_Corridor);
	}
	// Block top left
	if (TopLeftBridgeEntranceCoords != INDEX_NONE && !bTopLeftCorridorSecondFloor)
	{
		FVector BlockOffset = {TopLeftBridgeEntranceCoords.X * FourthTileSize, TopLeftBridgeEntranceCoords.Y * FourthTileSize, CORRIDOR_HEIGHT};

		FRotator BlockRotator = FRotator::ZeroRotator;

		int32 FourthTileIndex = TopLeftBridgeEntranceCoords.X * (TileFraction * 4) + TopLeftBridgeEntranceCoords.Y;

		MASK_Add(Floor2FourthTileMaskArray[FourthTileIndex], MASK_Entrance);

		if (RoadInfo.bHorizontalOriented)
		{
			BlockOffset.Y += FourthTileSize;

			BlockRotator.Yaw = 180.0f;

			FourthTileIndex += 1;
		}
		else
		{
			BlockOffset.X -= FourthTileSize;

			BlockRotator.Yaw = 270.0f;

			FourthTileIndex -= TileFraction * 4;
		}
		DetailActorArray.Add(SpawnActorFromDataTable(FName(TEXT("CorridorBlock_Default")), FTransform(BlockRotator, BlockOffset)));

		MASK_Add(Floor2FourthTileMaskArray[FourthTileIndex], MASK_Corridor);
	}
	// Block top right
	if (TopRightBridgeEntranceCoords != INDEX_NONE && !bTopRightCorridorSecondFloor)
	{
		FVector BlockOffset = {TopRightBridgeEntranceCoords.X * FourthTileSize, TopRightBridgeEntranceCoords.Y * FourthTileSize, CORRIDOR_HEIGHT};

		FRotator BlockRotator = FRotator::ZeroRotator;

		int32 FourthTileIndex = TopRightBridgeEntranceCoords.X * (TileFraction * 4) + TopRightBridgeEntranceCoords.Y;

		MASK_Add(Floor2FourthTileMaskArray[FourthTileIndex], MASK_Entrance);

		if (RoadInfo.bHorizontalOriented)
		{
			BlockOffset.Y += FourthTileSize;

			BlockRotator.Yaw = 180.0f;

			FourthTileIndex += 1;
		}
		else
		{
			BlockOffset.X += FourthTileSize;

			BlockRotator.Yaw = 90.0f;

			FourthTileIndex += TileFraction * 4;
		}
		DetailActorArray.Add(SpawnActorFromDataTable(FName(TEXT("CorridorBlock_Default")), FTransform(BlockRotator, BlockOffset)));

		MASK_Add(Floor2FourthTileMaskArray[FourthTileIndex], MASK_Corridor);
	}
}

void ATunnelAreaSquare::CreateCorridorAndRoomActors(const bool bFirstFloor)
{
	const float TileSize = SquareSize / TileFraction;

	const float FourthTileSize = TileSize / 4.0f;

	TArray<uint16>& FourthTileMaskArray = bFirstFloor ? Floor1FourthTileMaskArray : Floor2FourthTileMaskArray;

	const FCorridorInfo& CorridorInfo = SquareInfoTunnel.CorridorInfo;

	int32 TopSideCorridorCoord = CorridorInfo.TopSideFourthCoord;

	int32 RightSideCorridorCoord = CorridorInfo.RightSideFourthCoord;

	int32 BottomSideCorridorCoord = CorridorInfo.BottomSideFourthCoord;

	int32 LeftSideCorridorCoord = CorridorInfo.LeftSideFourthCoord;

	const int32& NextResolveDirection = SquareInfo.NextResolveDirection;

	const int32& PreviousResolveDirection = SquareInfo.PreviousResolveDirection;

	if (bFirstFloor)
	{
		// Block top
		if (TopSideCorridorCoord != INDEX_NONE && NextResolveDirection != RESOLVE_TOP && PreviousResolveDirection != RESOLVE_BOTTOM)
		{
			int32 x = TopSideCorridorCoord;

			int32 y = TileFraction * 4 - 1;

			int32 FourthTileIndex = x * TileFraction * 4 + y;

			FTransform BlockTransform = FTransform(FVector(x * FourthTileSize, y * FourthTileSize, 0.0f));

			DetailActorArray.Add(SpawnActorFromDataTable(FName(TEXT("CorridorBlock_Default")), BlockTransform));
		}
		// Block right
		if (RightSideCorridorCoord != INDEX_NONE && NextResolveDirection != RESOLVE_RIGHT && PreviousResolveDirection != RESOLVE_LEFT)
		{
			int32 x = TileFraction * 4 - 1;

			int32 y = RightSideCorridorCoord;

			int32 FourthTileIndex = x * TileFraction * 4 + y;

			FTransform BlockTransform = FTransform(FVector(x * FourthTileSize, y * FourthTileSize, 0.0f));

			DetailActorArray.Add(SpawnActorFromDataTable(FName(TEXT("CorridorBlock_Default")), BlockTransform));
		}
		// Block bottom
		if (BottomSideCorridorCoord != INDEX_NONE && NextResolveDirection != RESOLVE_BOTTOM && PreviousResolveDirection != RESOLVE_TOP)
		{
			int32 x = BottomSideCorridorCoord;

			int32 y = 0;

			int32 FourthTileIndex = x * TileFraction * 4 + y;

			FTransform BlockTransform = FTransform(FVector(x * FourthTileSize, y * FourthTileSize, 0.0f));

			DetailActorArray.Add(SpawnActorFromDataTable(FName(TEXT("CorridorBlock_Default")), BlockTransform));
		}
		// Block left
		if (LeftSideCorridorCoord != INDEX_NONE && NextResolveDirection != RESOLVE_LEFT && PreviousResolveDirection != RESOLVE_RIGHT)
		{
			int32 x = 0;

			int32 y = LeftSideCorridorCoord;

			int32 FourthTileIndex = x * TileFraction * 4 + y;

			FTransform BlockTransform = FTransform(FVector(x * FourthTileSize, y * FourthTileSize, 0.0f));

			DetailActorArray.Add(SpawnActorFromDataTable(FName(TEXT("CorridorBlock_Default")), BlockTransform));
		}
	}
	else
	{
		// Clear connections (Keep it simple)
		TopSideCorridorCoord = INDEX_NONE;

		RightSideCorridorCoord = INDEX_NONE;

		BottomSideCorridorCoord = INDEX_NONE;

		LeftSideCorridorCoord = INDEX_NONE;
	}
	for (int32 x = 0; x < TileFraction * 4; ++x)
	{
		for (int32 y = 0; y < TileFraction * 4; ++y)
		{
			int32 FourthTileIndex = x * TileFraction * 4 + y;

			// Debug entrance
			/*if (MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_Entrance))
			{
				DrawDebugBox(GetWorld(), GetActorLocation() + FVector(x * FourthTileSize, y * FourthTileSize, bFirstFloor ? FourthTileSize / 4 : FourthTileSize / 2 + FourthTileSize / 4), FVector(FourthTileSize / 2, FourthTileSize / 2, 500.0f), FColor::Green, true);
			}*/
			// Staircase, corridor and room segments
			uint16 ConnectionCheckMask = MASK_None;

			FString ActorTypePrefix = FString();

			FString ActorTypePostfix = FString();

			// Staircase
			if (MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_Staircase))
			{
				if (bFirstFloor)
				{
					FVector StaircaseOffset = {x * FourthTileSize, y * FourthTileSize, 0.0f};

					FRotator StaircaseRotation = FRotator::ZeroRotator;

					// Top
					if (FourthTileMaskArray.IsValidIndex(FourthTileIndex + 1)
						&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex + 1], MASK_Corridor))
					{
						StaircaseRotation.Yaw = 0.0f;

						goto FinishStaircaseCreate;
					}
					// Right
					if (FourthTileMaskArray.IsValidIndex(FourthTileIndex + TileFraction * 4)
						&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex + TileFraction * 4], MASK_Corridor))
					{
						StaircaseRotation.Yaw = 270.0f;

						goto FinishStaircaseCreate;
					}
					// Bottom
					if (FourthTileMaskArray.IsValidIndex(FourthTileIndex - 1)
						&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex - 1], MASK_Corridor))
					{
						StaircaseRotation.Yaw = 180.0f;

						goto FinishStaircaseCreate;
					}
					// Left
					if (FourthTileMaskArray.IsValidIndex(FourthTileIndex - TileFraction * 4)
						&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex - TileFraction * 4], MASK_Corridor))
					{
						StaircaseRotation.Yaw = 90.0f;

						goto FinishStaircaseCreate;
					}
				FinishStaircaseCreate:

					DetailActorArray.Add(SpawnActorFromDataTable(FName("Staircase_Default"), FTransform(StaircaseRotation, StaircaseOffset)));

					continue;
				}
				else
				{
					ConnectionCheckMask = MASK_Corridor + MASK_Entrance;

					ActorTypePrefix = "Corridor";

					ActorTypePostfix = "_NoFloor";
				}
			}
			// Corridor with entrance to room or staircase
			else if (MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_RoomEntrance)
				|| MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_StaircaseEntrance))
			{
				ConnectionCheckMask += MASK_Corridor + MASK_Entrance;

				if (MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_RoomEntrance))
				{
					check(!MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_Room));

					FVector EntranceOffset = {x * FourthTileSize, y * FourthTileSize, 0.0f};

					FRotator EntranceRotation = FRotator::ZeroRotator;

					// Top
					if (FourthTileMaskArray.IsValidIndex(FourthTileIndex + 1)
						&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex + 1], MASK_Room))
					{
						EntranceRotation.Yaw = 0.0f;

						DetailActorArray.Add(SpawnActorFromDataTable(FName("RoomEntrance_Default"), FTransform(EntranceRotation, EntranceOffset)));
					}
					// Right
					if (FourthTileMaskArray.IsValidIndex(FourthTileIndex + TileFraction * 4)
						&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex + TileFraction * 4], MASK_Room))
					{
						EntranceRotation.Yaw = 270.0f;

						DetailActorArray.Add(SpawnActorFromDataTable(FName("RoomEntrance_Default"), FTransform(EntranceRotation, EntranceOffset)));
					}
					// Bottom
					if (FourthTileMaskArray.IsValidIndex(FourthTileIndex - 1)
						&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex - 1], MASK_Room))
					{
						EntranceRotation.Yaw = 180.0f;

						DetailActorArray.Add(SpawnActorFromDataTable(FName("RoomEntrance_Default"), FTransform(EntranceRotation, EntranceOffset)));
					}
					// Left
					if (FourthTileMaskArray.IsValidIndex(FourthTileIndex - TileFraction * 4)
						&& MASK_HasAny(FourthTileMaskArray[FourthTileIndex - TileFraction * 4], MASK_Room))
					{
						EntranceRotation.Yaw = 90.0f;

						DetailActorArray.Add(SpawnActorFromDataTable(FName("RoomEntrance_Default"), FTransform(EntranceRotation, EntranceOffset)));
					}
					ConnectionCheckMask += MASK_Room;
				}
				if (MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_StaircaseEntrance))
				{
					ConnectionCheckMask += MASK_Staircase;
				}
				ActorTypePrefix = "Corridor";

				ActorTypePostfix = "_Default";
			}
			// Normal corridor
			else if (MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_Corridor))
			{
				check(!MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_Room));

				ConnectionCheckMask = MASK_Corridor + MASK_Entrance;

				ActorTypePrefix = "Corridor";

				ActorTypePostfix = "_Default";
			}
			// Normal room
			else if (MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_Room))
			{
				check(!MASK_HasAny(FourthTileMaskArray[FourthTileIndex], MASK_Corridor));

				ConnectionCheckMask = MASK_Room + MASK_RoomEntrance;

				ActorTypePrefix = "Room";

				ActorTypePostfix = "_Default";
			}
			else
			{
				continue;
			}
			uint8 ConnectionBitmask = MASK_None;

			// Top
			if (y == TileFraction * 4 - 1 ? x == TopSideCorridorCoord
				: FourthTileMaskArray.IsValidIndex(FourthTileIndex + 1) && MASK_HasAny(FourthTileMaskArray[FourthTileIndex + 1], ConnectionCheckMask))
			{
				MASK_Add(ConnectionBitmask, TILE_Top);
			}
			// Right
			if (x == TileFraction * 4 - 1 ? y == RightSideCorridorCoord
				: FourthTileMaskArray.IsValidIndex(FourthTileIndex + TileFraction * 4) && MASK_HasAny(FourthTileMaskArray[FourthTileIndex + TileFraction * 4], ConnectionCheckMask))
			{
				MASK_Add(ConnectionBitmask, TILE_Right);
			}
			// Bottom
			if (y == 0 ? x == BottomSideCorridorCoord
				: FourthTileMaskArray.IsValidIndex(FourthTileIndex - 1) && MASK_HasAny(FourthTileMaskArray[FourthTileIndex - 1], ConnectionCheckMask))
			{
				MASK_Add(ConnectionBitmask, TILE_Bottom);
			}
			// Left
			if (x == 0 ? y == LeftSideCorridorCoord
				: FourthTileMaskArray.IsValidIndex(FourthTileIndex - TileFraction * 4) && MASK_HasAny(FourthTileMaskArray[FourthTileIndex - TileFraction * 4], ConnectionCheckMask))
			{
				MASK_Add(ConnectionBitmask, TILE_Left);
			}
			bool bTypeFound = false;

			for (const FConnectionData* ConnectionData : ConnectionDataArray)
			{
				if (MASK_HasAll(ConnectionBitmask, ConnectionData->ConnectionRequiredBitmask) && MASK_HasAll(~ConnectionBitmask, ConnectionData->EmptyRequiredBitmask))
				{
					FTransform SegmentTransform = ConnectionData->ActorExtraTransform;

					SegmentTransform.AddToTranslation({x * FourthTileSize, y * FourthTileSize, bFirstFloor ? 0.0f : CORRIDOR_HEIGHT});

					DetailActorArray.Add(SpawnActorFromDataTable(FName(ActorTypePrefix + ConnectionData->BaseType + ActorTypePostfix), SegmentTransform));

					bTypeFound = true;

					break;
				}
			}
			if (!bTypeFound)
			{
				UE_LOG(LogProcedural, Error, TEXT("%s CreateCorridorAndRoomActors() can't find good actor type!"), *GetName());
			}
		}
	}
}
