// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_FindBackStepAwayLocation.h"

UBTS_FindBackStepAwayLocation::UBTS_FindBackStepAwayLocation()
{
	NodeName = TEXT("Find back step away location");

	OutBackStepAwayLocationKey.AllowNoneAsValue(true);
}

void UBTS_FindBackStepAwayLocation::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (UNavigationSystemV1* NavSystem = Cast< UNavigationSystemV1>(GetWorld()->GetNavigationSystem()))
				{
					FVector OwnerPawnBackwardDirection = -OwnerController->GetControlRotation().Vector();

					OwnerPawnBackwardDirection.Z = 0.0f;

					OwnerPawnBackwardDirection = FRotator(0.0f, -60.0f, 0.0f).RotateVector(OwnerPawnBackwardDirection);

					TArray<FVector> AcceptableLocationArray;

					AcceptableLocationArray.Reset(4);

					FNavLocation NewNavLocation;

					for (int32 i = 0; i < 4; i++)
					{
						OwnerPawnBackwardDirection = FRotator(0.0f, i * 40.0f, 0.0f).RotateVector(OwnerPawnBackwardDirection);

						if (NavSystem->ProjectPointToNavigation(OwnerPawnBackwardDirection * InDistanceToLocation + OwnerPawn->GetActorLocation(), NewNavLocation, CheckNavigablenessExtent))
						{
							AcceptableLocationArray.Add(NewNavLocation.Location);
						}
					}
					if (!AcceptableLocationArray.IsEmpty())
					{
						OwnerBlackboardComponent->SetValueAsVector(OutBackStepAwayLocationKey.SelectedKeyName, AcceptableLocationArray[FMath::RandRange(0, AcceptableLocationArray.Num() - 1)]);
					}
					else
					{
						OwnerBlackboardComponent->SetValueAsVector(OutBackStepAwayLocationKey.SelectedKeyName, OwnerPawn->GetActorLocation());
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
