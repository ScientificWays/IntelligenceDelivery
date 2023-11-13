// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Estimators/AITargetEstimator_Base.h"

#include "AITargetEstimator_ObserverNum.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAITargetEstimator_ObserverNum : public UAITargetEstimator_Base
{
	GENERATED_BODY()

public:

	UAITargetEstimator_ObserverNum();
	
//~ Begin Estimator
protected:
	virtual float GetActorCost(const AActor* InActor, const TArray<FAITargetSortData>& InCurrentSortData) const override; // UAITargetFilter_Base
//~ End Estimator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	float ObserverPresenceCost;
//~ End Settings
};
