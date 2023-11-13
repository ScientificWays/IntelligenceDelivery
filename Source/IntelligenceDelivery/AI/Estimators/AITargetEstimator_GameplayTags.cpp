// Scientific Ways

#include "AI/Estimators/AITargetEstimator_GameplayTags.h"

#include "GAS/IDGameplayTags.h"

UAITargetEstimator_GameplayTags::UAITargetEstimator_GameplayTags()
{
	Cost = EEstimatorCost::Low;
	TagCostDataArray = {
		//{ FIDGameplayTags::State_Capturing, 1.0f, true },
		{ FIDGameplayTags::State_Captured, -1.0f, true },
		{ FIDGameplayTags::State_Incapped, -1.0f, true }
	};
}

//~ Begin Estimator
float UAITargetEstimator_GameplayTags::GetActorCost(const AActor* InActor, const TArray<FAITargetSortData>& InCurrentSortData) const // UAITargetFilter_Base
{
	float OutCost = 0.0f;

	if (const IGameplayTagAssetInterface* SampleTagInterface = Cast<IGameplayTagAssetInterface>(InActor))
	{
		for (const FEstimatorTagCostData& SampleData : TagCostDataArray)
		{
			if (SampleData.bHasTag == SampleTagInterface->HasMatchingGameplayTag(SampleData.Tag))
			{
				OutCost += SampleData.Cost;
			}
		}
	}
	return OutCost;
}
//~ End Estimator
