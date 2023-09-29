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
	const FGenericTeamId SpectatorsTeamID = ITeamInterface::GetTeamID(FDefaultTeamNames::Spectators);

	if (InA == SpectatorsTeamID || InB == SpectatorsTeamID)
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

TMap<FName, FGenericTeamId> ITeamInterface::TeamNameToIDMap = TMap<FName, FGenericTeamId>();

void ITeamInterface::RegisterTeamNameToID(const FName& InTeamName, FGenericTeamId InTeamID)
{
	TeamNameToIDMap.Add(InTeamName, InTeamID);
}

FGenericTeamId ITeamInterface::GetTeamID(const FName& FromTeamName)
{
	if (const FGenericTeamId* SampleTeamIDPtr = TeamNameToIDMap.Find(FromTeamName))
	{
		return *SampleTeamIDPtr;
	}
	return FGenericTeamId::NoTeam;
}

const FName& ITeamInterface::GetTeamName(FGenericTeamId FromTeamID)
{
	if (const FName* SampleTeamNamePtr = TeamNameToIDMap.FindKey(FromTeamID))
	{
		return *SampleTeamNamePtr;
	}
	return FDefaultTeamNames::None;
}

FGenericTeamId ITeamInterface::GetGenericTeamId() const // IGenericTeamAgentInterface
{
	return GetTeamID(GetTeamIdentity().TeamName);
}

void ITeamInterface::SetGenericTeamId(const FGenericTeamId& InTeamID) // IGenericTeamAgentInterface
{
	SetTeamIdentity(GetTeamName(InTeamID));
}

ETeamAttitude::Type ITeamInterface::K2_GetTeamAttitudeTowards(const AActor* InOtherActor) const
{
	return InOtherActor ? GetTeamAttitudeTowards(*InOtherActor) : ETeamAttitude::Neutral;
}

bool ITeamInterface::IsEqualTeam(const AActor* InOtherActor) const
{
	const IGenericTeamAgentInterface* OtherTeamAgent = Cast<const IGenericTeamAgentInterface>(InOtherActor);
	return OtherTeamAgent ? GetGenericTeamId() == OtherTeamAgent->GetGenericTeamId() : false;
}
