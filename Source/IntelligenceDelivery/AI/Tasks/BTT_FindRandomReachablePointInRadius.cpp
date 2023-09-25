// Scientific Ways

#include "AI/Tasks/BTT_FindRandomReachablePointInRadius.h"

UBTT_FindRandomReachablePointInRadius::UBTT_FindRandomReachablePointInRadius()
{
	NodeName = TEXT("Find random reachable point in radius");

	CenterKey.AllowNoneAsValue(true);
	CenterKey.AddObjectFilter(this, TEXT("CenterActor"), AActor::StaticClass());
	CenterKey.AddVectorFilter(this, TEXT("CenterLocation"));

	Radius = 500.0f;

	OutLocationKey.AllowNoneAsValue(true);
}

//~ Begin Task
EBTNodeResult::Type UBTT_FindRandomReachablePointInRadius::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTask
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (UNavigationSystemV1* NavSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem()))
				{
					FVector CenterLocation = FVector::ZeroVector;

					if (bCenterKeyType)
					{
						CenterLocation = BlackboardComponent->GetValueAsVector(CenterKey.SelectedKeyName);
					}
					else
					{
						if (AActor* CenterActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(CenterKey.SelectedKeyName)))
						{
							CenterLocation = CenterActor->GetActorLocation();
						}
					}
					FNavLocation NavPoint;
					NavSystem->GetRandomReachablePointInRadius(CenterLocation, Radius, NavPoint);
					BlackboardComponent->SetValueAsVector(OutLocationKey.SelectedKeyName, NavPoint.Location);
				}
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
//~ End Task
