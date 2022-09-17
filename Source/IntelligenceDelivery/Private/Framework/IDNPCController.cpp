// Scientific Ways

#include "Framework/IDNPCController.h"

#include "Gameplay/Characters/NonPlayableCharacter.h"

AIDNPCController::AIDNPCController()
{
	bWantsPlayerState = false;
}

//~ Begin Team
const FTeamIdentity& AIDNPCController::GetTeamIdentity() const // IControllerInterface
{
	if (ANonPlayableCharacter* NPCCharacter = GetPawn<ANonPlayableCharacter>())
	{
		return NPCCharacter->GetTeamIdentity();
	}
	return FDefaultTeamIdentity::None;
}
//~ End Team
