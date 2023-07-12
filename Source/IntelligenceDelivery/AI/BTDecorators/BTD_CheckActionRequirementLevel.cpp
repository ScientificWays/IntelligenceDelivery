// Scientific Ways

#include "AI/BTDecorators/BTD_CheckActionRequirementLevel.h"

#include "AI/IDAIController.h"

UBTD_CheckActionRequirementLevel::UBTD_CheckActionRequirementLevel()
{
	NodeName = TEXT("Check action requirement level");
}

bool UBTD_CheckActionRequirementLevel::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (IDAIController->StoredTacticTask)
		{
			return CheckingActionRequirementLevel == IDAIController->StoredTacticTask->ActionRequirementLevel;
		}
	}
	return false;
}
