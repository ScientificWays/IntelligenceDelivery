// Scientific Ways

#include "Framework/IDNPCController.h"

#include "Gameplay/Characters/NonPlayableCharacter.h"

AIDNPCController::AIDNPCController()
{
	bWantsPlayerState = false;
}

//~ Begin Team
const FTeamIdentity& AIDNPCController::GetTeamIdentity() const // ITeamInterface
{
	if (ANonPlayableCharacter* NPCCharacter = GetPawn<ANonPlayableCharacter>())
	{
		return NPCCharacter->GetTeamIdentity();
	}
	return FDefaultTeamIdentity::None;
}

const bool AIDNPCController::IsEnemy(AController* InController) const // ITeamInterface
{
	if (TScriptInterface<ITeamInterface> CheckedTeamInterface = InController)
	{
		const FTeamIdentity& CheckedTeamIdentity = CheckedTeamInterface->GetTeamIdentity();

		if (CheckedTeamIdentity.TeamName != FDefaultTeams::Spectator && CheckedTeamIdentity.TeamName != FDefaultTeams::None)
		{
			if (GetTeamIdentity().TeamName != CheckedTeamIdentity.TeamName)
			{
				return true;
			}
		}
	}
	return false;
}
//~ End Team
