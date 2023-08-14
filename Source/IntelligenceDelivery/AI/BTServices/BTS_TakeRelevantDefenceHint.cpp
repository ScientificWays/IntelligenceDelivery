// Scientific Ways

#include "AI/BTServices/BTS_TakeRelevantDefenceHint.h"

#include "Framework/IDGameMode.h"
#include "Framework/Analyst.h"

#include "Mapping/SquadHint_Defence.h"

UBTS_TakeRelevantDefenceHint::UBTS_TakeRelevantDefenceHint()
{
	NodeName = TEXT("Take relevant defence hint");

	OutRelevantDefenceHintKey.AllowNoneAsValue(true);

	OutDefenceDesiredRadiusKey.AllowNoneAsValue(true);
	
	OutDefenceRequiredRadiusKey.AllowNoneAsValue(true);

	OutDefenseTargetDirectionFocalPointKey.AllowNoneAsValue(true);
}

void UBTS_TakeRelevantDefenceHint::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
			{
				if (AAnalyst* Analyst = GetWorld()->GetAuthGameMode<AIDGameMode>()->GetAnalyst())
				{
					ASquadHint_Defence* RelevantDefenceHint = Analyst->TakeRelevantDefenceTarget(OwnerPawn);

					OwnerBlackboardComponent->SetValueAsObject(OutRelevantDefenceHintKey.SelectedKeyName, Analyst->TakeRelevantDefenceTarget(OwnerPawn));

					if (RelevantDefenceHint)
					{
						OwnerBlackboardComponent->SetValueAsFloat(OutDefenceDesiredRadiusKey.SelectedKeyName, RelevantDefenceHint->GetDefenceDesiredRadius());
						
						OwnerBlackboardComponent->SetValueAsFloat(OutDefenceRequiredRadiusKey.SelectedKeyName, RelevantDefenceHint->GetDefenceRequiredRadius());
						
						OwnerBlackboardComponent->SetValueAsVector(OutDefenseTargetDirectionFocalPointKey.SelectedKeyName, RelevantDefenceHint->GetActorRotation().Vector() * 100000.0f + RelevantDefenceHint->GetActorLocation());
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
