// Scientific Ways

#include "AI/IDAIController_Building.h"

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

//~ Begin Pawn
void AIDAIController_Building::OnPossess(APawn* InPawn) // AController
{
	Super::OnPossess(InPawn);

	
}

void AIDAIController_Building::OnUnPossess() // AController
{
	Super::OnUnPossess();

	
}
//~ End Pawn
