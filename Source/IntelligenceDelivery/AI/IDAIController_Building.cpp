// Scientific Ways

#include "AI/IDAIController_Building.h"

AIDAIController_Building::AIDAIController_Building()
{
	bWantsPlayerState = false;

}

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
