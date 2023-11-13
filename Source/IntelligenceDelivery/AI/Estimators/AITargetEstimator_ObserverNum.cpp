// Scientific Ways

#include "AI/Estimators/AITargetEstimator_ObserverNum.h"

UAITargetEstimator_ObserverNum::UAITargetEstimator_ObserverNum()
{
	Cost = EEstimatorCost::Medium;
	ObserverPresenceCost = -0.25f;
}

//~ Begin Estimator
float UAITargetEstimator_ObserverNum::GetActorCost(const AActor* InActor, const TArray<FAITargetSortData>& InCurrentSortData) const // UAITargetEstimator_Base
{
	float OutCost = 0.0f;

	const FAISenseID SenseId = UAISense::GetSenseID(UAISense_Sight::StaticClass());

	for (const FAITargetSortData& SampleTargetSortData : InCurrentSortData)
	{
		if (const IAIPerceptionListenerInterface* SampleListener = Cast<IAIPerceptionListenerInterface>(SampleTargetSortData.Actor))
		{
			UAIPerceptionComponent* PerceptionComponent = const_cast<IAIPerceptionListenerInterface*>(SampleListener)->GetPerceptionComponent();
			check(PerceptionComponent);

			if (PerceptionComponent->HasActiveStimulus(*SampleTargetSortData.Actor, SenseId))
			{
				OutCost += ObserverPresenceCost;
			}
		}
	}
	return OutCost;
}
//~ End Estimator
