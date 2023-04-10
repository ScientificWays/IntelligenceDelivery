// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_TakeTacticTask.h"

#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AI/IDCrowdManager.h"

UBTS_TakeTacticTask::UBTS_TakeTacticTask()
{
	NodeName = TEXT("Take tactic task");

	OutMoveToDestinationKey.AllowNoneAsValue(true);
}

void UBTS_TakeTacticTask::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboard = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (UIDCrowdManager* IDCrowdManager = OwnerController->CrowdManager)
				{
					if (FTacticTask* TacticTask = IDCrowdManager->TryTakeTacticTask(OwnerPawn))
					{
						OwnerBlackboard->SetValueAsVector(OutMoveToDestinationKey.SelectedKeyName, TacticTask->TargetDestination);

						OwnerController->StoredTacticTask = TacticTask;
					}
					else
					{
						OwnerBlackboard->SetValueAsVector(OutMoveToDestinationKey.SelectedKeyName, OwnerPawn->GetActorLocation());

						OwnerController->StoredTacticTask = nullptr;
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
