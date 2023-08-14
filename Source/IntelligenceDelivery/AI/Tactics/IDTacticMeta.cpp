// Scientific Ways

#include "AI/Tactics/IDTacticMeta.h"

#include "AI/Tactics/TacticSettingTypes.h"

#include "Framework/IDGameMode.h"

AIDTacticMeta::AIDTacticMeta()
{
	
}

void AIDTacticMeta::BeginPlay()
{
	Super::BeginPlay();

	CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));

	check(CrowdManager);

	if (TacticStepsDataTable)
	{
		TacticStepsDataTable->GetAllRows(TEXT(""), TacticStepArray);
	}
	if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
	{
		Analyst = IDGameMode->GetAnalyst();
	}
}

bool AIDTacticMeta::IsAllowedFollowerTeam(FName InTeamName)
{
	return AllowedTacticFollowerTeamNameArray.Contains(InTeamName);
}

const FTacticStep* AIDTacticMeta::GetTacticStep(const int32 InTacticStepIndex)
{
	if (InTacticStepIndex < 0 || TacticStepArray.Num() <= InTacticStepIndex) return nullptr;

	return TacticStepArray[InTacticStepIndex];
}

const FGroupTacticAction* AIDTacticMeta::GetGroupTacticAction(const int32 InTacticStepIndex, const int32 InGroupIndex)
{
	if (const FTacticStep* TacticStep = GetTacticStep(InTacticStepIndex))
	{
		return &TacticStep->GroupTacticActionArray[InGroupIndex];
	}
	return nullptr;
}
