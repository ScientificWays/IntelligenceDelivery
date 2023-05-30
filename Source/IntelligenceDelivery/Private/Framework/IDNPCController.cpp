// Scientific Ways

#include "Framework/IDNPCController.h"

#include "Gameplay/Characters/NonPlayerCharacter.h"

AIDNPCController::AIDNPCController()
{
	bWantsPlayerState = false;
}

//~ Begin Team
const FTeamIdentity& AIDNPCController::GetTeamIdentity() const // ITeamInterface
{
	if (ANonPlayerCharacter* NPCCharacter = GetPawn<ANonPlayerCharacter>())
	{
		return NPCCharacter->GetTeamIdentity();
	}
	return FDefaultTeamIdentity::None;
}
//~ End Team
