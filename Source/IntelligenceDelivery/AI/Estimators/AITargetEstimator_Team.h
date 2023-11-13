// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Estimators/AITargetEstimator_Base.h"

#include "AITargetEstimator_Team.generated.h"

/**
 *	Sort actors by their Team. Target Actors without ITeamInterface implemented will have 0 (neutral) priority.
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAITargetEstimator_Team : public UAITargetEstimator_Base
{
	GENERATED_BODY()

public:

	UAITargetEstimator_Team();
	
//~ Begin Estimator
public:
	virtual float GetActorCost(const AActor* InActor, const TArray<FAITargetSortData>& InCurrentSortData) const override; // UAITargetFilter_Base
//~ End Estimator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	TMap<FName, float> TeamCostMap;
//~ End Settings
};
