// Scientific Ways


#include "Gameplay/AI/BTTasks/BTT_TakeRelevantDefenceTarget.h"

#include "Framework/IDGameMode.h"
#include "Framework/Analyst.h"

#include "Mapping/SquadHint_Defence.h"

UBTT_TakeRelevantDefenceTarget::UBTT_TakeRelevantDefenceTarget()
{
	NodeName = TEXT("Take relevant defence target");

	OutRelevantDefenceHintKey.AllowNoneAsValue(true);
}

EBTNodeResult::Type UBTT_TakeRelevantDefenceTarget::ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
			{
				if (AAnalyst* Analyst = GetWorld()->GetAuthGameMode<AIDGameMode>()->GetAnalyst())
				{
					ASquadHint_Defence* RelevantDefenceTarget = Analyst->TakeRelevantDefenceTarget(OwnerPawn);

					OwnerBlackboardComponent->SetValueAsObject(OutRelevantDefenceHintKey.SelectedKeyName, RelevantDefenceTarget);
				}
			}
		}
	}
	return EBTNodeResult::Succeeded;
}

