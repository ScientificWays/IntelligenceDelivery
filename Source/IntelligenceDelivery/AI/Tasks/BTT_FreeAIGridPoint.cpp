// Scientific Ways

#include "AI/Tasks/BTT_FreeAIGridPoint.h"

#include "AI/IDAIController.h"
#include "AI/CrowdManager/IDCrowdManager.h"

UBTT_FreeAIGridPoint::UBTT_FreeAIGridPoint()
{
	IDCrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));

	NodeName = TEXT("Free Grid Point");
}

EBTNodeResult::Type UBTT_FreeAIGridPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(OwnerComp.GetAIOwner()))
	{
		IDCrowdManager->TryFreeAIGridPoints(OwnerController->GetPawn());
	}
	return EBTNodeResult::Succeeded;
}