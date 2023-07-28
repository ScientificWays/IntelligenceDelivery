// Scientific Ways

#include "AI/BTServices/BTS_FindBackStepAwayLocation.h"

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
						if (NavSystem->ProjectPointToNavigation(OwnerPawnBackwardDirection * InDistanceToLocation + OwnerPawn->GetActorLocation() + AddContextLocationOffset, NewNavLocation, NavigationExtent))
						{
							AcceptableLocationArray.Add(NewNavLocation.Location);
						}
						OwnerPawnBackwardDirection = FRotator(0.0f, 40.0f, 0.0f).RotateVector(OwnerPawnBackwardDirection);
					}
					FVector OutBackStepAwayLocation = OwnerPawn->GetActorLocation();

					if (!AcceptableLocationArray.IsEmpty())
					{
						OutBackStepAwayLocation = AcceptableLocationArray[FMath::RandRange(0, AcceptableLocationArray.Num() - 1)];
					}
					OwnerBlackboardComponent->SetValueAsVector(OutBackStepAwayLocationKey.SelectedKeyName, OutBackStepAwayLocation);

					if (bDrawDebug)
					{
						DrawDebugLine(GetWorld(), OwnerPawn->GetPawnViewLocation(), OutBackStepAwayLocation, FColor::Blue, false, InDeltaSeconds, 0, 5);

						DrawDebugBox(GetWorld(), OutBackStepAwayLocation, FVector(25.0f, 25.0f, 10.0f), FColor::Blue, false, InDeltaSeconds, 0, 5.0f);

						DrawDebugString(GetWorld(), OutBackStepAwayLocation, TEXT("Back step away location"), 0, FColor::Blue, InDeltaSeconds, false, 1);
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
