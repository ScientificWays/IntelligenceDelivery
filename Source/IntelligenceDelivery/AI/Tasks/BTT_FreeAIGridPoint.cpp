// Scientific Ways

#include "AI/Tasks/BTT_FreeAIGridPoint.h"

#include "AI/IDAIController.h"

UBTT_FreeAIGridPoint::UBTT_FreeAIGridPoint()
{
	NodeName = TEXT("Free Grid Point");
}

EBTNodeResult::Type UBTT_FreeAIGridPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	/*if (AIDAIController* OwnerController = Cast<AIDAIController>(OwnerComp.GetAIOwner()))
	{
		if (UIDCrowdManager* IDCrowdManager = OwnerController->CrowdManager)
		{
			IDCrowdManager->TryFreeAIGridPoints(OwnerController->GetPawn());
		}
	}*/
	return EBTNodeResult::Succeeded;
}