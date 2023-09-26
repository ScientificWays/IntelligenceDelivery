// Scientific Ways

#include "AI/Decorators/BTD_CheckDistanceToActor.h"

UBTD_CheckDistanceToActor::UBTD_CheckDistanceToActor()
{
	NodeName = TEXT("Check distance to actor");

	MinDistance = 500.0f;

	MinDistanceKey.AllowNoneAsValue(true);
	MinDistanceKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, MinDistanceKey));

	TargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, TargetActorKey), AActor::StaticClass());
}

//~ Begin Decorator
bool UBTD_CheckDistanceToActor::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const // UBTDecorator
{
	AAIController* OwnerController = InOwnerTree.GetAIOwner();
	UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent();

	if (OwnerController && BlackboardComponent)
	{
		APawn* OwnerPawn = OwnerController->GetPawn();
		AActor* OtherActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(TargetActorKey.SelectedKeyName));

		if (OwnerPawn && OtherActor)
		{
			float SampleSquaredDistance = OwnerPawn->GetSquaredDistanceTo(OtherActor);

			if (MinDistanceKey.IsSet())
			{
				return SampleSquaredDistance > FMath::Square(BlackboardComponent->GetValueAsFloat(MinDistanceKey.SelectedKeyName));
			}
			else
			{
				return SampleSquaredDistance > FMath::Square(MinDistance);
			}
		}
	}
	return false;
}
//~ End Decorator
