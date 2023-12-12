// Scientific Ways

#include "AI/Estimators/AITargetEstimator_Distance.h"

#include "AI/Types_AI.h"

UAITargetEstimator_Distance::UAITargetEstimator_Distance()
{
	Cost = EEstimatorCost::Low;
	CurrentTargetLocation = FAISystem::InvalidLocation;

	ReferenceLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, ReferenceLocationKey));
	ReferenceLocationKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, ReferenceLocationKey), UObject::StaticClass());
	ReferenceLocationKey.SelectedKeyName = FBlackboard::KeySelf;

	ReferenceDistance = 100.0f;
	CostPerReferenceDistance = -0.1f;
}

//~ Begin Editor
#if WITH_EDITOR
void UAITargetEstimator_Distance::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, bHorizontalDistance))
		{
			if (bHorizontalDistance)
			{
				bVerticalDistance = false;
			}
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, bVerticalDistance))
		{
			if (bVerticalDistance)
			{
				bHorizontalDistance = false;
			}
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Estimator
void UAITargetEstimator_Distance::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UAITargetFilter_Base
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = InTreeAsset.BlackboardAsset)
	{
		ReferenceLocationKey.ResolveSelectedKey(*BlackboardData);
	}
}

void UAITargetEstimator_Distance::PreEstimateSetup(UBehaviorTreeComponent& InOwnerTree, const TArray<FAITargetSortData>& InCurrentSortData) // UAITargetEstimator_Base
{
	if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
	{
		BlackboardComponent->GetLocationFromEntry(ReferenceLocationKey.GetSelectedKeyID(), CurrentTargetLocation);
	}
}

float UAITargetEstimator_Distance::GetActorCost(const AActor* InActor, const TArray<FAITargetSortData>& InCurrentSortData) const // UAITargetEstimator_Base
{
	FVector DistanceVector = CurrentTargetLocation - InActor->GetActorLocation();
	float SquaredDistance = FLT_MAX;

	if (bHorizontalDistance)
	{
		SquaredDistance = DistanceVector.SizeSquared2D();
	}
	else if (bVerticalDistance)
	{
		SquaredDistance = FMath::Square(DistanceVector.Z);
	}
	else
	{
		SquaredDistance = DistanceVector.SizeSquared();
	}
	return (FMath::Sqrt(SquaredDistance) / ReferenceDistance) * CostPerReferenceDistance;
}
//~ End Estimator
