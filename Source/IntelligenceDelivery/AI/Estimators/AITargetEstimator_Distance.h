// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Estimators/AITargetEstimator_Base.h"

#include "AITargetEstimator_Distance.generated.h"

/**
 *	Sort actors by distance to Target. Target Actors without IGameplayTagAssetInterface implemented will be filtered!
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAITargetEstimator_Distance : public UAITargetEstimator_Base
{
	GENERATED_BODY()

public:

	UAITargetEstimator_Distance();
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Estimator
public:
	virtual void InitializeFromAsset(UBehaviorTree& InTreeAsset) override; // UAITargetEstimator_Base
protected:
	virtual void PreEstimateSetup(UBehaviorTreeComponent& InOwnerTree, const TArray<FAITargetSortData>& InCurrentSortData) override; // UAITargetEstimator_Base
	virtual float GetActorCost(const AActor* InActor, const TArray<FAITargetSortData>& InCurrentSortData) const override; // UAITargetEstimator_Base
	FVector CurrentTargetLocation;
//~ End Estimator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector ReferenceLocationKey;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bHorizontalDistance;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bVerticalDistance;

	UPROPERTY(Category = "Settings", EditAnywhere)
	float ReferenceDistance;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (ClampMin = "0.0"))
	float CostPerReferenceDistance;
//~ End Settings
};
