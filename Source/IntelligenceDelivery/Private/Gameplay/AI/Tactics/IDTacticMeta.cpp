// Scientific Ways

#include "Gameplay/AI/Tactics/IDTacticMeta.h"

#include "Gameplay/AI/IDCrowdManager.h"
#include "Gameplay/AI/Tactics/TacticSettingTypes.h"

AIDTacticMeta::AIDTacticMeta()
{
	if (TacticActionsDataTable)
	{
		TacticActionsDataTable->GetAllRows(TEXT(""), TacticActionComplexArray);
	}
}

void AIDTacticMeta::BeginPlay()
{
	Super::BeginPlay();

	CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));
}
