// Scientific Ways

#include "Gameplay/AI/BTTasks/BTT_FreeAIGridPoint.h"

#include "Gameplay/AI/IDAIController.h"

UBTT_FreeAIGridPoint::UBTT_FreeAIGridPoint()
{
	NodeName = TEXT("Free Grid Point");
}

EBTNodeResult::Type UBTT_FreeAIGridPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(OwnerComp.GetAIOwner()))
	{
		if (OwnerController->StoredAIGridPoint)
		{
			OwnerController->StoredAIGridPoint->HolderPawn = nullptr;

			OwnerController->StoredAIGridPoint = nullptr;
		}
	}
	return EBTNodeResult::Succeeded;
}