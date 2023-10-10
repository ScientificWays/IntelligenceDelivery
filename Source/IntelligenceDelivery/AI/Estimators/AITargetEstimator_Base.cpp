// Scientific Ways

#include "AI/Estimators/AITargetEstimator_Base.h"

#define LOCTEXT_NAMESPACE "AITargetSort"

UAITargetEstimator_Base::UAITargetEstimator_Base()
{
	Cost = EEstimatorCost::Low;
}

//~ Begin Editor
#if WITH_EDITOR
EDataValidationResult UAITargetEstimator_Base::IsDataValid(FDataValidationContext& InContext) const // UObject
{
	EDataValidationResult Result = Super::IsDataValid(InContext);
	return Result;
}
#endif
//~ End Editor

//~ Begin Estimator
void UAITargetEstimator_Base::EstimateActors(UBehaviorTreeComponent& InOwnerTree, TArray<FAITargetSortData>& InOutActorCostArray) // UAITargetFilter_Base
{
	check(!InOutActorCostArray.IsEmpty());

	PreEstimateSetup(InOwnerTree, InOutActorCostArray);

	for (FAITargetSortData& SampleActorCost : InOutActorCostArray)
	{
		SampleActorCost.Cost += GetActorCost(SampleActorCost.Actor, InOutActorCostArray);
	}
}
//~ End Estimator

#undef LOCTEXT_NAMESPACE
