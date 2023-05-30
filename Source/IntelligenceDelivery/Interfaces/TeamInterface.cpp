// Scientific Ways

#include "Interfaces/TeamInterface.h"

const bool ITeamInterface::IsEnemy(AController* InController) const
{
	if (TScriptInterface<ITeamInterface> OtherTeamInterface = InController)
	{
		const FTeamIdentity& OtherTeamIdentity = OtherTeamInterface->GetTeamIdentity();

		if (OtherTeamIdentity.TeamName != FDefaultTeams::Spectators && OtherTeamIdentity.TeamName != FDefaultTeams::None)
		{
			if (GetTeamIdentity().TeamName != OtherTeamIdentity.TeamName)
			{
				return true;
			}
		}
	}
	return false;
}