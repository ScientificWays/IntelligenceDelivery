// Scientific Ways

#include "Interfaces/TeamInterface.h"

#include "Framework/IDGameState.h"

UTeamInterface::UTeamInterface()
{
	FGenericTeamId::SetAttitudeSolver(&UTeamInterface::TeamIntefaceAttiduteSolver);
}

//UE_DISABLE_OPTIMIZATION

ETeamAttitude::Type UTeamInterface::TeamIntefaceAttiduteSolver(FGenericTeamId InA, FGenericTeamId InB)
{
	const FGenericTeamId SpectatorsTeamId = ITeamInterface::GetTeamId(FDefaultTeamNames::Spectators);

	if (InA == SpectatorsTeamId || InB == SpectatorsTeamId)
	{
		return ETeamAttitude::Neutral;
	}
	else if (InA == FGenericTeamId::NoTeam || InB == FGenericTeamId::NoTeam)
	{
		return ETeamAttitude::Neutral;
	}
	else if (InA == InB)
	{
		return ETeamAttitude::Friendly;
	}
	else
	{
		return ETeamAttitude::Hostile;
	}
}

//UE_ENABLE_OPTIMIZATION

TMap<FName, FGenericTeamId> ITeamInterface::TeamNameToIdMap = TMap<FName, FGenericTeamId>();

ETeamAttitude::Type ITeamInterface::GetAttitude(const FName& InTeamA, const FName& InTeamB)
{
	return FGenericTeamId::GetAttitude(GetTeamId(InTeamA), GetTeamId(InTeamB));
}

void ITeamInterface::RegisterTeamName(const FName& InTeamName)
{
	if (TeamNameToIdMap.Contains(InTeamName))
	{
		return;
	}
	for (int32 SampleIndex = 0; SampleIndex < TeamNameToIdMap.Num(); ++SampleIndex)
	{
		if (TeamNameToIdMap.FindKey(SampleIndex) == nullptr)
		{
			TeamNameToIdMap.Add(InTeamName, SampleIndex);
			return;
		}
	}
	check(TeamNameToIdMap.FindKey(TeamNameToIdMap.Num()) == nullptr);
	TeamNameToIdMap.Add(InTeamName, TeamNameToIdMap.Num());
}

void ITeamInterface::UnRegisterTeamName(const FName& InTeamName)
{	
	TeamNameToIdMap.Remove(InTeamName);
}

FGenericTeamId ITeamInterface::GetTeamId(const FName& FromTeamName)
{
	if (const FGenericTeamId* SampleTeamIdPtr = TeamNameToIdMap.Find(FromTeamName))
	{
		return *SampleTeamIdPtr;
	}
	return FGenericTeamId::NoTeam;
}

const FName& ITeamInterface::GetTeamName(FGenericTeamId FromTeamId)
{
	if (const FName* SampleTeamNamePtr = TeamNameToIdMap.FindKey(FromTeamId))
	{
		return *SampleTeamNamePtr;
	}
	return FDefaultTeamNames::None;
}

FGenericTeamId ITeamInterface::GetGenericTeamId() const // IGenericTeamAgentInterface
{
	return GetTeamId(GetTeamName());
}

void ITeamInterface::SetGenericTeamId(const FGenericTeamId& InTeamId) // IGenericTeamAgentInterface
{
	SetTeamIdentity(GetTeamName(InTeamId));
}

ETeamAttitude::Type ITeamInterface::BP_GetTeamAttitudeTowards(TScriptInterface<ITeamInterface> InOther) const
{
	return InOther ? FGenericTeamId::GetAttitude(GetGenericTeamId(), InOther->GetGenericTeamId()) : ETeamAttitude::Neutral;
}

bool ITeamInterface::IsEqualTeam(TScriptInterface<ITeamInterface> InOther) const
{
	return InOther ? GetTeamName() == InOther->GetTeamName() : false;
}
