// Scientific Ways

#include "AI/Estimators/AITargetEstimator_ObserverNum.h"

UAITargetEstimator_ObserverNum::UAITargetEstimator_ObserverNum()
{
	Cost = EEstimatorCost::Medium;
	ObserverPresenceCost = -0.25f;
}

//~ Begin Estimator
float UAITargetEstimator_ObserverNum::GetActorCost(const AActor* InActor, const TArray<FAITargetSortData>& InActorCostArray) const // UAITargetEstimator_Base
{
	float OutCost = 0.0f;

	const FAISenseID SenseId = UAISense::GetSenseID(UAISense_Sight::StaticClass());

	for (const FAITargetSortData& SampleActorCost : InActorCostArray)
	{
		if (const IAIPerceptionListenerInterface* SampleListener = Cast<IAIPerceptionListenerInterface>(SampleActorCost.Actor))
		{
			UAIPerceptionComponent* PerceptionComponent = const_cast<IAIPerceptionListenerInterface*>(SampleListener)->GetPerceptionComponent();
			check(PerceptionComponent);

			if (PerceptionComponent->HasActiveStimulus(*SampleActorCost.Actor, SenseId))
			{
				OutCost += ObserverPresenceCost;
			}
		}
	}
	return OutCost;
}
//~ End Estimator
