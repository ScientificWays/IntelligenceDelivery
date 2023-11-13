// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Estimators/AITargetEstimator_Base.h"

#include "AITargetEstimator_GameplayTags.generated.h"

USTRUCT(BlueprintType)
struct FEstimatorTagCostData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Cost", BlueprintReadWrite, EditAnywhere)
	FGameplayTag Tag = FGameplayTag();

	/* Cost can be negative */
	UPROPERTY(Category = "Cost", BlueprintReadWrite, EditAnywhere)
	float Cost = 0.0f;

	UPROPERTY(Category = "Cost", BlueprintReadWrite, EditAnywhere)
	bool bHasTag = true;
};

/**
 *	Sort actors by their Gameplay Tags. Target Actors without IGameplayTagAssetInterface implemented will have 0 (neutral) priority.
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAITargetEstimator_GameplayTags : public UAITargetEstimator_Base
{
	GENERATED_BODY()

public:

	UAITargetEstimator_GameplayTags();
	
//~ Begin Estimator
public:
	virtual float GetActorCost(const AActor* InActor, const TArray<FAITargetSortData>& InCurrentSortData) const override; // UAITargetFilter_Base
//~ End Estimator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	TArray<FEstimatorTagCostData> TagCostDataArray;
//~ End Settings
};
