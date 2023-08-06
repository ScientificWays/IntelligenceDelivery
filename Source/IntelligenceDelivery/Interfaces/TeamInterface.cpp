// Scientific Ways

#include "Interfaces/TeamInterface.h"

const bool ITeamInterface::IsEnemy(AActor* InActor) const
{
	if (TScriptInterface<ITeamInterface> OtherTeamInterface = InActor)
	{
		const FTeamIdentity& OtherTeamIdentity = OtherTeamInterface->GetTeamIdentity();

		if (OtherTeamIdentity.TeamName != FDefaultTeamNames::Spectators && OtherTeamIdentity.TeamName != FDefaultTeamNames::None)
		{
			if (GetTeamIdentity().TeamName != OtherTeamIdentity.TeamName)
			{
				return true;
			}
		}
	}
	return false;
}

const bool ITeamInterface::IsEqualTeam(AActor* InActor) const
{
	if (TScriptInterface<ITeamInterface> OtherTeamInterface = InActor)
	{
		const FTeamIdentity& OtherTeamIdentity = OtherTeamInterface->GetTeamIdentity();

		if (GetTeamIdentity().TeamName == OtherTeamIdentity.TeamName)
		{
			return true;
		}
	}
	return false;
}
