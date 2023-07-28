// Scientific Ways

#include "AI/BTServices/BTS_TakeNearestOpenedAIGridPoint.h"

#include "AI/IDAIController.h"

UBTS_TakeNearestOpenedAIGridPoint::UBTS_TakeNearestOpenedAIGridPoint()
{
	NodeName = TEXT("Take nearest opened AIGridPoint");

	InPointKey.AllowNoneAsValue(true);

	InContextActorKey.AllowNoneAsValue(true);

	//InContextLocationKey.AllowNoneAsValue(true);

	OutAIGridPointLocationKey.AllowNoneAsValue(true);
}

void UBTS_TakeNearestOpenedAIGridPoint::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = IDAIController->GetPawn())
			{
				if (IDAIController->CrowdManager)
				{
					FVector Point = OwnerBlackboardComponent->GetValueAsVector(InPointKey.SelectedKeyName);

					FVector ContextLocation = FVector::ZeroVector;

					APawn* ContextPawn = Cast<APawn>(OwnerBlackboardComponent->GetValueAsObject(InContextActorKey.SelectedKeyName));

					/*if (AActor* ContextActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(InContextActorKey.SelectedKeyName)))
					{
						ContextLocation = ContextActor->GetActorLocation();
					}
					else
					{
						ContextLocation = OwnerBlackboardComponent->GetValueAsVector(InContextLocationKey.SelectedKeyName);
					}*/
					FVector OutAIGridPointLocation = IDAIController->CrowdManager->TakeNearestAIGridPointOpenedForPoint(Point, ContextPawn);

					OwnerBlackboardComponent->SetValueAsVector(OutAIGridPointLocationKey.SelectedKeyName, OutAIGridPointLocation);

					if (bDrawDebug)
					{
						DrawDebugBox(GetWorld(), OutAIGridPointLocation, FVector(25, 25, 10), FColor::Yellow, false, InDeltaSeconds, 1, 10);

						DrawDebugLine(GetWorld(), OutAIGridPointLocation, OwnerPawn->GetActorLocation(), FColor::Yellow, false, InDeltaSeconds, 0, 5);

						DrawDebugString(GetWorld(), OutAIGridPointLocation, TEXT("Nearest opened AIGridPoint"), 0, FColor::Yellow, InDeltaSeconds, false, 1);
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
