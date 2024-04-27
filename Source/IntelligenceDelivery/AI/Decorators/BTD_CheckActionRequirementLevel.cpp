// Scientific Ways

#include "AI/Decorators/BTD_CheckActionRequirementLevel.h"

#include "AI/IDAIController.h"
#include "AI/CrowdManager/IDCrowdManager.h"

UBTD_CheckActionRequirementLevel::UBTD_CheckActionRequirementLevel()
{
	NodeName = TEXT("Check action requirement level");
}

bool UBTD_CheckActionRequirementLevel::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		//if (IDAIController->StoredTacticTask)
		{
			//return CheckingActionRequirementLevel == IDAIController->StoredTacticTask->ActionRequirementLevel;
		}
	}
	return false;
}
