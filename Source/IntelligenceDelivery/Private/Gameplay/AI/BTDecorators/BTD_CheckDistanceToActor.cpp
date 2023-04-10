// Scientific Ways

#include "Gameplay/AI/BTDecorators/BTD_CheckDistanceToActor.h"

UBTD_CheckDistanceToActor::UBTD_CheckDistanceToActor()
{
	NodeName = TEXT("Check distance to actor");

	InActorKey.AllowNoneAsValue(true);

	InConditionalDistanceKey.AllowNoneAsValue(true);
}

bool UBTD_CheckDistanceToActor::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				AActor* OtherActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(InActorKey.SelectedKeyName));

				if (bUseConditionalDistanceFromKey)
				{
					return OwnerBlackboardComponent->GetValueAsFloat(InConditionalDistanceKey.SelectedKeyName) < OwnerPawn->GetDistanceTo(OtherActor);
				}
				else
				{
					return InConditionalDistance < OwnerPawn->GetDistanceTo(OtherActor);
				}
			}
		}
	}
	return false;
}
