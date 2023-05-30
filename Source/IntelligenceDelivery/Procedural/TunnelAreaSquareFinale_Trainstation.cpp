// Scientific Ways

#include "Procedural/TunnelAreaSquareFinale.h"

void ATunnelAreaSquareFinale::CreateTrainstation()
{
	const float TileSize = SquareSize / TileFraction;

	FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	// Railway
	for (int32 i = 0; i < TileFraction; ++i)
	{
		FRotator RailwayRotation = {0.0f, 90.0f, 0.0f};

		FVector RailwayOffset = {StraightRailwayCoord * TileSize, i * TileSize, 0.0f};

		bool bCovered = false;

		if (RailwayCorridorLowerCoords != INDEX_NONE)
		{
			check(RailwayCorridorUpperCoords == INDEX_NONE);

			bCovered = i == 0 ? Bool_RandomStream : i > RailwayCorridorLowerCoords.Y / 4;
		}
		else if (RailwayCorridorUpperCoords != INDEX_NONE)
		{
			check(RailwayCorridorLowerCoords == INDEX_NONE);

			bCovered = i == TileFraction - 1 ? Bool_RandomStream : i < RailwayCorridorUpperCoords.Y / 4;
		}
		DetailActorArray.Add(SpawnActorFromDataTable(bCovered ? TEXT("RailwayStraight_Covered") : TEXT("RailwayStraight_Default"), FTransform(RailwayRotation, RailwayOffset)));
	}
	// Walls
	FIntPoint WallStartEndCoord = {0, TileFraction - 1};

	// Corridor side walls
	if (RailwayCorridorLowerCoords != INDEX_NONE)
	{
		check(RailwayCorridorUpperCoords == INDEX_NONE);

		WallStartEndCoord.Y = RailwayCorridorLowerCoords.Y / 4;

		CreateStraightWall(StraightRailwayCoord, WallStartEndCoord, false, false, false, false, true);
	}
	else if (RailwayCorridorUpperCoords != INDEX_NONE)
	{
		check(RailwayCorridorLowerCoords == INDEX_NONE);

		WallStartEndCoord.X = RailwayCorridorUpperCoords.Y / 4;

		CreateStraightWall(StraightRailwayCoord, WallStartEndCoord, false, false, false, false, true);
	}
	// Opposite side walls
	CreateStraightWall(StraightRailwayCoord, WallStartEndCoord, false, true, false, false, false);

	CreateStraightCeiling(StraightRailwayCoord, WallStartEndCoord, false, {0, 0});

	// Railway blocks
	if (RailwayCorridorLowerCoords == INDEX_NONE)
	{
		check(RailwayCorridorUpperCoords != INDEX_NONE);

		FVector LowerBlockOffset = {StraightRailwayCoord * TileSize, 0.0f, 0.0f};

		FRotator LowerBlockRotation = {0.0f, 90.0f, 0.0f};

		DetailActorArray.Add(SpawnActorFromDataTable(TEXT("RailwayBlock_Black"), FTransform(LowerBlockRotation, LowerBlockOffset)));
	}
	else if (RailwayCorridorUpperCoords == INDEX_NONE)
	{
		check(RailwayCorridorLowerCoords != INDEX_NONE);

		FVector UpperBlockOffset = {StraightRailwayCoord * TileSize, SquareSize, 0.0f};

		FRotator UpperBlockRotation = {0.0f, -90.0f, 0.0f};

		DetailActorArray.Add(SpawnActorFromDataTable(TEXT("RailwayBlock_Black"), FTransform(UpperBlockRotation, UpperBlockOffset)));
	}
}

void ATunnelAreaSquareFinale::CreateTrainstationDetailActors()
{

}

void ATunnelAreaSquareFinale::MarkCorridorsAndRooms()
{
	Super::MarkCorridorsAndRooms();

	const float TileSize = SquareSize / TileFraction;

	const float FourthTileSize = TileSize / 4.0f;

	const FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	if (RailwayCorridorLowerCoords != INDEX_NONE)
	{
		FIntPoint LowerStartCoords = RailwayCorridorLowerCoords;

		FIntPoint LowerEndCoords = FIntPoint::ZeroValue;

		LowerEndCoords = {StraightRailwayCoord * 4, RailwayCorridorLowerCoords.Y};

		int32 AdditiveX = 1;

		if (RoadInfo.StraightRoadCoord < StraightRailwayCoord)
		{
			AdditiveX *= -1;
		}
		LowerEndCoords.X += AdditiveX;

		MarkCorridorLine(LowerStartCoords, LowerEndCoords, true, true, true);
	}
	if (RailwayCorridorUpperCoords != INDEX_NONE)
	{
		FIntPoint UpperStartCoords = RailwayCorridorUpperCoords;

		FIntPoint UpperEndCoords = FIntPoint::ZeroValue;

		UpperEndCoords = {StraightRailwayCoord * 4, RailwayCorridorUpperCoords.Y};

		int32 AdditiveX = 1;

		if (RoadInfo.StraightRoadCoord < StraightRailwayCoord)
		{
			AdditiveX *= -1;
		}
		UpperEndCoords.X += AdditiveX;

		MarkCorridorLine(UpperStartCoords, UpperEndCoords, true, true, true);
	}
}
