// Scientific Ways

#include "Procedural/TunnelAreaSquareFinale.h"

void ATunnelAreaSquareFinale::CreateWallsFloorCeiling()
{
	const float TileSize = SquareSize / TileFraction;

	const FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	// Not INDEX_NONE when inherited from previous finale square
	if (StraightRailwayCoord == INDEX_NONE)
	{
		StraightRailwayCoord = GenerationStream.RandRange(RoadInfo.StraightRoadCoord + 1, TileFraction - 2);
	}
	// Lower wall opposite to trainstation
	if (RoadInfo.LowerTangentRoadStartEndCoords == INDEX_NONE)
	{
		CreateStraightWall(RoadInfo.StraightRoadCoord, {0, TileFraction - 1}, false, false, false, false, false);
	}
	else
	{
		bool bCreateEntrance = false;

		bool bEntranceOnSecondHalf = false;

		int32 LowerFillStartCoord = RoadInfo.LowerTangentRoadStartEndCoords.X;

		int32 LowerFillEndCoord = RoadInfo.LowerTangentRoadStartEndCoords.Y;

		FIntPoint TangentStartCoords = {0, LowerFillStartCoord};

		FIntPoint TangentEndCoords = {RoadInfo.StraightRoadCoord, LowerFillEndCoord};

		if (LowerFillStartCoord > LowerFillEndCoord)
		{
			CreateTangentWall(WallStaticMesh, TangentStartCoords, TangentEndCoords, false, false, false);
		}
		else
		{
			CreateStraightWall(LowerFillStartCoord, {0, RoadInfo.StraightRoadCoord - 1}, true, false, false, true, false);
		}
		CreateStraightWall(RoadInfo.StraightRoadCoord, {0, FMath::Min(LowerFillStartCoord, LowerFillEndCoord) - 1}, false, false, false, true, false);

		if (LowerFillStartCoord < LowerFillEndCoord)
		{
			CreateTangentWall(WallStaticMesh, TangentStartCoords, TangentEndCoords, false, true, false);
		}
		else
		{
			CreateStraightWall(LowerFillStartCoord, {0, RoadInfo.StraightRoadCoord - 1}, true, true, false, true, false);
		}
		CreateStraightWall(RoadInfo.StraightRoadCoord, {FMath::Max(LowerFillStartCoord, LowerFillEndCoord), TileFraction - 1}, false, false, true, false, false);

		CreateStretchableFloorAndCeiling(false);
	}
	// Upper wall with entrance to trainstation
	CreateStraightWall(RoadInfo.StraightRoadCoord, {0, TileFraction / 2}, false, true, false, false, SquareInfo.NextResolveDirection == RESOLVE_BOTTOM || SquareInfo.PreviousResolveDirection == RESOLVE_TOP, RailwayCorridorLowerCoords);

	CreateStraightWall(RoadInfo.StraightRoadCoord, {TileFraction / 2 + 1, TileFraction - 1}, false, true, false, false, SquareInfo.NextResolveDirection == RESOLVE_TOP || SquareInfo.PreviousResolveDirection == RESOLVE_BOTTOM, RailwayCorridorUpperCoords);

	CreateStraightCeiling(RoadInfo.StraightRoadCoord, {0, TileFraction - 1}, false, {1, 3});
}
