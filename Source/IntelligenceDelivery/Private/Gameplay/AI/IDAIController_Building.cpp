// Scientific Ways

#include "Gameplay/AI/IDAIController_Building.h"

#include "Gameplay/IDBuilding.h"

AIDAIController_Building::AIDAIController_Building()
{

}

//~ Begin Info
const FTeamIdentity& AIDAIController_Building::GetTeamIdentity() const // IControllerInterface
{
	AIDBuilding* BuildingActor = GetPawn<AIDBuilding>();

	return BuildingActor ? BuildingActor->GetTeamIdentity() : FDefaultTeamIdentity::None;
}
//~ End Info