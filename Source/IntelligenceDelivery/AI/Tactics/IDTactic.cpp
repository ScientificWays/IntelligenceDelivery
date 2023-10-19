// Scientific Ways

#include "AI/Tactics/IDTactic.h"

#include "AI/Tactics/TacticSettingTypes.h"

#include "Framework/IDGameMode.h"

AIDTactic::AIDTactic()
{
	
}

void AIDTactic::BeginPlay()
{
	Super::BeginPlay();

	CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));

	check(CrowdManager);

	if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
	{
		Analyst = IDGameMode->GetAnalyst();
	}
}

bool AIDTactic::IsAllowedFollowerTeam(FName InTeamName)
{
	return AllowedTacticFollowerTeamNameArray.Contains(InTeamName);
}

const FTacticStep* AIDTactic::GetTacticStep(const int32 InTacticStepIndex)
{
	if (InTacticStepIndex < 0 || TacticStepArray.Num() <= InTacticStepIndex) return nullptr;

	return &TacticStepArray[InTacticStepIndex];
}

const FGroupTacticAction* AIDTactic::GetGroupTacticAction(const int32 InTacticStepIndex, const int32 InGroupIndex)
{
	if (const FTacticStep* TacticStep = GetTacticStep(InTacticStepIndex))
	{
		return &TacticStep->GroupTacticActionArray[InGroupIndex];
	}
	return nullptr;
}
