// Scientific Ways

#include "Gameplay/AI/IDAIController_Building.h"

#include "Gameplay/IDBuilding.h"

AIDAIController_Building::AIDAIController_Building()
{
	bWantsPlayerState = false;

}

//~ Begin Info
const FTeamIdentity& AIDAIController_Building::GetTeamIdentity() const // IControllerInterface
{
	return Super::GetTeamIdentity();
}
//~ End Info