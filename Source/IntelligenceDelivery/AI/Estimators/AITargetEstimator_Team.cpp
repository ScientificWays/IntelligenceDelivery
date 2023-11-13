// Scientific Ways

#include "AI/Estimators/AITargetEstimator_Team.h"

#include "Interfaces/TeamInterface.h"

UAITargetEstimator_Team::UAITargetEstimator_Team()
{
	Cost = EEstimatorCost::Low;
}

//~ Begin Estimator
float UAITargetEstimator_Team::GetActorCost(const AActor* InActor, const TArray<FAITargetSortData>& InCurrentSortData) const // UAITargetFilter_Base
{
	float OutCost = 0.0f;

	if (const ITeamInterface* SampleTeamInterface = Cast<ITeamInterface>(InActor))
	{
		if (const float* SampleCost = TeamCostMap.Find(SampleTeamInterface->GetTeamName()))
		{
			OutCost += *SampleCost;
		}
	}
	return OutCost;
}
//~ End Estimator
