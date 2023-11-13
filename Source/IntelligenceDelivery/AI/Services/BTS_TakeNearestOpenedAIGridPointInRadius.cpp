// Scientific Ways

#include "AI/Services/BTS_TakeNearestOpenedAIGridPointInRadius.h"

#include "AI/IDAIController.h"
#include "AI/IDCrowdManager.h"

UBTS_TakeNearestOpenedAIGridPointInRadius::UBTS_TakeNearestOpenedAIGridPointInRadius()
{
	NodeName = TEXT("Take nearest opened AIGridPoint in radius");

	InPointKey.AllowNoneAsValue(true);

	InContextPawnKey.AllowNoneAsValue(true);

	InContextPawnKey.SelectedKeyName = TEXT("SelfActor");

	InCenterLocationKey.AllowNoneAsValue(true);

	InRadiusKey.AllowNoneAsValue(true);

	OutAIGridPointLocationKey.AllowNoneAsValue(true);
}

void UBTS_TakeNearestOpenedAIGridPointInRadius::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds)
{
	/*if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = IDAIController->GetPawn())
			{
				if (IDAIController->CrowdManager)
				{
					FVector Point = OwnerBlackboardComponent->GetValueAsVector(InPointKey.SelectedKeyName);

					FVector ContextLocation = FVector::ZeroVector;

					APawn* ContextPawn = Cast<APawn>(OwnerBlackboardComponent->GetValueAsObject(InContextPawnKey.SelectedKeyName));

					FVector CenterLocation = OwnerBlackboardComponent->GetValueAsVector(InCenterLocationKey.SelectedKeyName);

					if (bUseRadiusFromKey)
					{
						Radius = OwnerBlackboardComponent->GetValueAsFloat(InRadiusKey.SelectedKeyName);
					}
					FVector OutAIGridPointLocation = FVector::ZeroVector;

					if (IDAIController->CrowdManager->TryTakeNearestAIGridPointOpenedFromPointInRadius(Point, ContextPawn, CenterLocation, Radius, OutAIGridPointLocation))
					{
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
	}*/
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
