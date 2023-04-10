// Scientific Ways

#include "Gameplay/AI/BTDecorators/BTD_CheckDistanceToLocation.h"

UBTD_CheckDistanceToLocation::UBTD_CheckDistanceToLocation()
{
	NodeName = TEXT("Check distance to location");

	InLocationKey.AllowNoneAsValue(true);

	InConditionalDistanceKey.AllowNoneAsValue(true);
}

bool UBTD_CheckDistanceToLocation::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				FVector Location = OwnerBlackboardComponent->GetValueAsVector(InLocationKey.SelectedKeyName);

				if (bUseConditionalDistanceFromKey)
				{
					return FMath::Square(OwnerBlackboardComponent->GetValueAsFloat(InConditionalDistanceKey.SelectedKeyName)) < (OwnerPawn->GetActorLocation() - Location).SizeSquared();
				}
				else
				{
					return FMath::Square(InConditionalDistance) < (OwnerPawn->GetActorLocation() - Location).SizeSquared();
				}
			}
		}
	}
	return false;
}

