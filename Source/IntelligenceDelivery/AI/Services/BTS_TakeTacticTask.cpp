// Scientific Ways

#include "AI/Services/BTS_TakeTacticTask.h"

#include "AI/IDAIController.h"
#include "AI/IDCrowdManager.h"

#include "AI/Tactics/TacticSettingTypes.h"

UBTS_TakeTacticTask::UBTS_TakeTacticTask()
{
	NodeName = TEXT("Take tactic task");

	OutSuppressiveFireKey.AllowNoneAsValue(true);

	OutDesiredRadiusKey.AllowNoneAsValue(true);

	OutRequiredRadiusKey.AllowNoneAsValue(true);

	OutTargetCenterLocationKey.AllowNoneAsValue(true);
}

void UBTS_TakeTacticTask::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds)
{
	/*if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboard = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (UIDCrowdManager* IDCrowdManager = OwnerController->CrowdManager)
				{
					if (FTacticTask* TacticTask = IDCrowdManager->TryTakeTacticTask(OwnerPawn))
					{
						OwnerBlackboard->SetValueAsBool(OutSuppressiveFireKey.SelectedKeyName, TacticTask->bSuppressiveFire);

						OwnerBlackboard->SetValueAsFloat(OutDesiredRadiusKey.SelectedKeyName, TacticTask->DesiredRadius);

						OwnerBlackboard->SetValueAsFloat(OutRequiredRadiusKey.SelectedKeyName, TacticTask->RequiredRadius);

						if (TacticTask->TargetCenterType == ETargetCenterType::CenterActor)
						{
							OwnerBlackboard->SetValueAsVector(OutTargetCenterLocationKey.SelectedKeyName, TacticTask->CenterActor->GetActorLocation());
						}
						else
						{
							OwnerBlackboard->SetValueAsVector(OutTargetCenterLocationKey.SelectedKeyName, TacticTask->TargetCenterLocation);
						}
						OwnerController->StoredTacticTask = TacticTask;
					}
					else
					{
						OwnerBlackboard->SetValueAsBool(OutSuppressiveFireKey.SelectedKeyName, false);

						OwnerBlackboard->SetValueAsFloat(OutDesiredRadiusKey.SelectedKeyName, 404.0f);

						OwnerBlackboard->SetValueAsFloat(OutRequiredRadiusKey.SelectedKeyName, 404.0f);

						OwnerBlackboard->SetValueAsVector(OutTargetCenterLocationKey.SelectedKeyName, OwnerPawn->GetActorLocation());

						OwnerController->StoredTacticTask = nullptr;
					}
				}
			}
		}
	}*/
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
