// Scientific Ways

#include "Gameplay/AI/BTDecorators/BTD_IsSelectedTacticActionType.h"

#include "Gameplay/AI/IDAIController.h"

UBTD_IsSelectedTacticActionType::UBTD_IsSelectedTacticActionType()
{
	NodeName = TEXT("Is selected tactic action type");
}

bool UBTD_IsSelectedTacticActionType::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(OwnerComp.GetAIOwner()))
	{
		if (OwnerController->StoredTacticTask)
		{
			return SelectedGroupTacticActionType == OwnerController->StoredTacticTask->GroupTacticActionType;
		}
		else
		{
			return SelectedGroupTacticActionType == EGroupTacticActionType::DefaultBehaviour;
		}
	}
	return false;
}
