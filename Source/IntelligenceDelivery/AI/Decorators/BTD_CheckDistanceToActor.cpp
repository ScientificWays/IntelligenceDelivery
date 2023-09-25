// Scientific Ways

#include "AI/Decorators/BTD_CheckDistanceToActor.h"

UBTD_CheckDistanceToActor::UBTD_CheckDistanceToActor()
{
	NodeName = TEXT("Check distance to actor");
	bNotifyTick = true;
	bTickIntervals = true;

	MinDistance = 500.0f;

	TargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, TargetActorKey), AActor::StaticClass());
	MinDistanceKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, MinDistanceKey));

	CheckRate = 1.0f;
}

//~ Begin Decorator
void UBTD_CheckDistanceToActor::OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree) // UBTNode
{
	Super::OnInstanceCreated(InOwnerTree);

	bNotifyTick = CheckRate > 0.0f;
}

void UBTD_CheckDistanceToActor::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) // UBTAuxiliaryNode
{
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);

	CalculateRawConditionValue(InOwnerTree, InNodeMemory);
	SetNextTickTime(InNodeMemory, CheckRate);
}

bool UBTD_CheckDistanceToActor::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const // UBTDecorator
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				AActor* OtherActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(TargetActorKey.SelectedKeyName));
				float SampleSquaredDistance = OwnerPawn->GetSquaredDistanceTo(OtherActor);

				if (MinDistanceKey.IsSet())
				{
					return SampleSquaredDistance < FMath::Square(BlackboardComponent->GetValueAsFloat(MinDistanceKey.SelectedKeyName));
				}
				else
				{
					return SampleSquaredDistance < FMath::Square(MinDistance);
				}
			}
		}
	}
	return false;
}
//~ End Decorator
