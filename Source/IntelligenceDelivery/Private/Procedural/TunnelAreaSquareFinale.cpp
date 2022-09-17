// Scientific Ways

#include "Procedural/TunnelAreaSquareFinale.h"

#include "Framework/Architect.h"
#include "Framework/IDGameMode.h"

ATunnelAreaSquareFinale::ATunnelAreaSquareFinale()
{

}

void ATunnelAreaSquareFinale::Initialize(const FSquareInfo& InSquareInfo)
{
	RailwayCorridorLowerCoords = INDEX_NONE;

	RailwayCorridorUpperCoords = INDEX_NONE;

	Super::Initialize(InSquareInfo);

	CreateTrainstation();

	CreateTrainstationDetailActors();
}

void ATunnelAreaSquareFinale::ServerGenerateSquareInfoSpecial()
{
	check(HasAuthority());

	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	AArchitect* Architect = IDGameMode->GetArchitect();

	const FSquareMapInfo& SquareMapInfo = Architect->GetSquareMapInfo();

	const TArray<FSquareInfo>& SquareInfoArray = Architect->GetSquareInfoArray();

	const int32 SquareIndex = SquareInfo.Coords.X * SquareMapInfo.Size.Y + SquareInfo.Coords.Y;

	const bool bHasSquareTop = SquareInfo.Coords.Y + 1 < SquareMapInfo.Size.Y;

	AAreaSquareBase* TopAreaSquare = bHasSquareTop ? Cast<AAreaSquareBase>(SquareInfoArray[SquareIndex + 1].AreaSquareActor) : nullptr;

	const bool bHasSquareRight = SquareInfo.Coords.X + 1 < SquareMapInfo.Size.X;

	AAreaSquareBase* RightAreaSquare = bHasSquareRight ? Cast<AAreaSquareBase>(SquareInfoArray[SquareIndex + SquareMapInfo.Size.Y].AreaSquareActor) : nullptr;

	const bool bHasSquareBottom = SquareInfo.Coords.Y > 0;

	AAreaSquareBase* BottomAreaSquare = bHasSquareBottom ? Cast<AAreaSquareBase>(SquareInfoArray[SquareIndex - 1].AreaSquareActor) : nullptr;

	const bool bHasSquareLeft = SquareInfo.Coords.X > 0;

	AAreaSquareBase* LeftAreaSquare = bHasSquareLeft ? Cast<AAreaSquareBase>(SquareInfoArray[SquareIndex - SquareMapInfo.Size.Y].AreaSquareActor) : nullptr;

	const int32& PreviousResolveDirection = SquareInfo.PreviousResolveDirection;

	StraightRailwayCoord = INDEX_NONE;
	
	FTunnelRoadInfo& RoadInfo = SquareInfoTunnel.RoadInfo;

	RoadInfo.bHorizontalOriented = false;

	RoadInfo.LowerTangentRoadStartEndCoords = INDEX_NONE;

	RoadInfo.UpperTangentRoadStartEndCoords = INDEX_NONE;

	FCorridorInfo& CorridorInfo = SquareInfoTunnel.CorridorInfo;

	CorridorInfo.TopSideFourthCoord = INDEX_NONE;

	CorridorInfo.RightSideFourthCoord = INDEX_NONE;

	CorridorInfo.BottomSideFourthCoord = INDEX_NONE;

	CorridorInfo.LeftSideFourthCoord = INDEX_NONE;

	if (SquareInfo.PreviousResolveDirection == RESOLVE_RIGHT)
	{
		ATunnelAreaSquare* LeftTunnelAreaSquare = Cast<ATunnelAreaSquare>(LeftAreaSquare);

		check(LeftTunnelAreaSquare);

		RoadInfo.LowerTangentRoadStartEndCoords = {LeftTunnelAreaSquare->SquareInfoTunnel.RoadInfo.bHorizontalOriented
			? LeftTunnelAreaSquare->SquareInfoTunnel.RoadInfo.StraightRoadCoord
			: LeftTunnelAreaSquare->SquareInfoTunnel.RoadInfo.UpperTangentRoadStartEndCoords.Y, TileFraction_Rand};

		RoadInfo.StraightRoadCoord = GenerationStream.RandRange(1, TileFraction / 2);
	}
	else
	{
		if (SquareInfo.PreviousResolveDirection == RESOLVE_TOP)
		{
			ATunnelAreaSquareFinale* BottomTunnelTrainAreaSquare = Cast<ATunnelAreaSquareFinale>(BottomAreaSquare);

			check(BottomTunnelTrainAreaSquare);

			RoadInfo.StraightRoadCoord = BottomTunnelTrainAreaSquare->SquareInfoTunnel.RoadInfo.StraightRoadCoord;

			StraightRailwayCoord = BottomTunnelTrainAreaSquare->StraightRailwayCoord;
		}
		else
		{
			check(SquareInfo.PreviousResolveDirection == RESOLVE_BOTTOM);

			ATunnelAreaSquareFinale* TopTunnelTrainAreaSquare = Cast<ATunnelAreaSquareFinale>(TopAreaSquare);

			check(TopTunnelTrainAreaSquare);

			RoadInfo.StraightRoadCoord = TopTunnelTrainAreaSquare->SquareInfoTunnel.RoadInfo.StraightRoadCoord;

			StraightRailwayCoord = TopTunnelTrainAreaSquare->StraightRailwayCoord;
		}
	}
}
