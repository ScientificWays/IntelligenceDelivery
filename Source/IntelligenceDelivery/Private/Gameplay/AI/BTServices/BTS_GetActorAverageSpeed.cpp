// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_GetActorAverageSpeed.h"
#include "Framework/IDGameMode.h"
#include "Framework/Analyst.h"


UBTS_GetActorAverageSpeed::UBTS_GetActorAverageSpeed()
{
	NodeName = TEXT("Get actor average speed");

	InActorKey.AllowNoneAsValue(true);
}

void UBTS_GetActorAverageSpeed::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	if (AAIController* Controller = OwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = OwnerComp.GetBlackboardComponent())
		{
			if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
			{
				if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
				{
					if (APawn* TargetPawn = Cast<APawn>(OwnerBlackboardComponent->GetValueAsObject(InActorKey.SelectedKeyName)))
					{
						OwnerBlackboardComponent->SetValueAsFloat(OutAverageSpeedKey.SelectedKeyName, Analyst->GetPawnMovementData(TargetPawn).AverageSpeed);
					}
				}
			}
		}
	}
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
}
