// Scientific Ways

#include "AI/Services/BTS_GetRandomReachablePointInRadius.h"

UBTS_GetRandomReachablePointInRadius::UBTS_GetRandomReachablePointInRadius()
{
	NodeName = TEXT("Get random reachable point in radius");

	InCenterActorKey.AllowNoneAsValue(true);

	InCenterLocationKey.AllowNoneAsValue(true);

	InRadiusKey.AllowNoneAsValue(true);

	OutPointKey.AllowNoneAsValue(true);
}

void UBTS_GetRandomReachablePointInRadius::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) // UBTAuxiliaryNode
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (UNavigationSystemV1* NavSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem()))
				{
					FVector CenterLocation = FVector::ZeroVector;

					FNavLocation OutNavPoint;

					switch (LocationContextType)
					{
					case ELocationContextType::Actor:
					{
						if (AActor* CenterActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(InCenterActorKey.SelectedKeyName)))
						{
							CenterLocation = CenterActor->GetActorLocation();
						}
					}
					break;

					case ELocationContextType::Location:
					{
						CenterLocation = OwnerBlackboardComponent->GetValueAsVector(InCenterLocationKey.SelectedKeyName);
					}
					break;

					default: break;
					}
					if (bUseRadiusFromKey)
					{
						NavSystem->GetRandomReachablePointInRadius(CenterLocation, InRadius, OutNavPoint);
					}
					else
					{
						float RadiusFromKey = OwnerBlackboardComponent->GetValueAsFloat(InRadiusKey.SelectedKeyName);

						NavSystem->GetRandomReachablePointInRadius(CenterLocation, RadiusFromKey, OutNavPoint);
					}
					OwnerBlackboardComponent->SetValueAsVector(OutPointKey.SelectedKeyName, OutNavPoint.Location);
				}
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
