// Scientific Ways

#include "Gameplay/AI/Tactics/IDTacticMeta.h"

#include "Gameplay/AI/Tactics/TacticSettingTypes.h"

AIDTacticMeta::AIDTacticMeta()
{
	
}

void AIDTacticMeta::BeginPlay()
{
	Super::BeginPlay();

	CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));

	check(CrowdManager);

	if (TacticActionsDataTable)
	{
		TacticActionsDataTable->GetAllRows(TEXT(""), TacticActionComplexArray);
	}
}

bool AIDTacticMeta::IsAllowedUserTeam(FName InTeamName)
{
	return AllowedTacticUserTeamNameArray.Contains(InTeamName);
}

const FTacticActionComplex* AIDTacticMeta::GetTacticActionComplex(const int32 InTacticActionComplexIndex)
{
	if (InTacticActionComplexIndex < 0 || TacticActionComplexArray.Num() <= InTacticActionComplexIndex) return nullptr;

	return TacticActionComplexArray[InTacticActionComplexIndex];
}
