// Scientific Ways

#include "Gameplay/AI/BTTasks/BTT_TakeAIGridPoint.h"

#include "Gameplay/AI/IDAIController.h"

UBTT_TakeAIGridPoint::UBTT_TakeAIGridPoint()
{
	NodeName = TEXT("Take Grid Point");
}

EBTNodeResult::Type UBTT_TakeAIGridPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	/*if (AIDAIController* OwnerController = Cast<AIDAIController>(OwnerComp.GetAIOwner()))
	{
		if (OwnerController->StoredAIGridPoint && !OwnerController->StoredAIGridPoint->bTaken)
		{
			OwnerController->StoredAIGridPoint->bTaken = true;
		}
	}*/
	return EBTNodeResult::Succeeded;
}