// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_CheckThreat.h"

#include "Framework/IDGameMode.h"
#include "Framework/Analyst.h"

UBTS_CheckThreat::UBTS_CheckThreat()
{
	NodeName = TEXT("Check threat");

	bHasThreatKey.AllowNoneAsValue(true);
}

void UBTS_CheckThreat::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
			{
				if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
				{
					if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
					{
						bool bHasThreat = Analyst->IsThreatenedPawn(OwnerPawn);

						OwnerBlackboardComponent->SetValueAsBool(bHasThreatKey.SelectedKeyName, bHasThreat);

						if (bHasThreat)
						{
							DrawDebugString(GetWorld(), OwnerPawn->GetActorLocation() + FVector(0.0f, 0.0f, 110.0f), TEXT("Scared"), 0, FColor::Red, InDeltaSeconds);
						}
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
