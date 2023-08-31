// Scientific Ways

#include "AI/BTDecorators/BTD_IsActorOpened.h"

UBTD_IsActorOpened::UBTD_IsActorOpened()
{
	NodeName = TEXT("Actor opened");

	InTargetActorKey.AllowNoneAsValue(true);
}

bool UBTD_IsActorOpened::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (AActor* TargetActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(InTargetActorKey.SelectedKeyName)))
				{
					FVector TargetLocation = TargetActor->GetActorLocation();

					if (bUseTargetViewLocation)
					{
						if (APawn* TargetPawn = Cast<APawn>(TargetActor))
						{
							TargetLocation = TargetPawn->GetPawnViewLocation();
						}
					}
					return !GetWorld()->LineTraceTestByChannel(OwnerPawn->GetPawnViewLocation(), TargetLocation, ECC_OnlyCharacterIgnore);
				}
			}
		}
	}
	return false;
}
