// Scientific Ways

#include "AI/BTServices/BTS_GetNearestOpenedAIGridPoint.h"

#include "AI/IDAIController.h"

UBTS_GetNearestOpenedAIGridPoint::UBTS_GetNearestOpenedAIGridPoint()
{
	NodeName = TEXT("Get nearest opened AIGridPoint");

	InPointKey.AllowNoneAsValue(true);

	InContextActorKey.AllowNoneAsValue(true);

	InContextLocationKey.AllowNoneAsValue(true);

	OutAIGridPointLocationKey.AllowNoneAsValue(true);
}

void UBTS_GetNearestOpenedAIGridPoint::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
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

					if (AActor* ContextActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(InContextActorKey.SelectedKeyName)))
					{
						ContextLocation = ContextActor->GetActorLocation();
					}
					else
					{
						ContextLocation = OwnerBlackboardComponent->GetValueAsVector(InContextLocationKey.SelectedKeyName);
					}
					FVector OutAIGridPointLocation = IDAIController->CrowdManager->GetNearestAIGridPointOpenedForPoint(Point, ContextLocation);

					OwnerBlackboardComponent->SetValueAsVector(OutAIGridPointLocationKey.SelectedKeyName, OutAIGridPointLocation);

					if (bDrawDebug)
					{
						DrawDebugBox(GetWorld(), OutAIGridPointLocation, FVector(25, 25, 10), FColor::Orange, false, InDeltaSeconds, 1, 10);

						DrawDebugLine(GetWorld(), OutAIGridPointLocation, OwnerPawn->GetActorLocation(), FColor::Orange, false, InDeltaSeconds, 0, 5);
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
