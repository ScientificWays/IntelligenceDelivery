// Scientific Ways

#include "AI/Services/BTS_TakeNearestOpenedAIGridPointInRadius.h"

#include "AI/IDAIController.h"
#include "AI/CrowdManager/IDCrowdManager.h"

UBTS_TakeNearestOpenedAIGridPointInRadius::UBTS_TakeNearestOpenedAIGridPointInRadius()
{
	IDCrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));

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
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = IDAIController->GetPawn())
			{
				FVector Point = OwnerBlackboardComponent->GetValueAsVector(InPointKey.SelectedKeyName);

				FVector ContextLocation = FVector::ZeroVector;

				APawn* ContextPawn = Cast<APawn>(OwnerBlackboardComponent->GetValueAsObject(InContextPawnKey.SelectedKeyName));

				FVector CenterLocation = OwnerBlackboardComponent->GetValueAsVector(InCenterLocationKey.SelectedKeyName);

				if (bUseRadiusFromKey)
				{
					Radius = OwnerBlackboardComponent->GetValueAsFloat(InRadiusKey.SelectedKeyName);
				}
				FVector OutAIGridPointLocation = IDCrowdManager->TakeNearestAIGridPointOpenedForPointInRadius(Point, ContextPawn, CenterLocation, Radius);
				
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
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
