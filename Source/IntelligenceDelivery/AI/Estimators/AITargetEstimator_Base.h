// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AITargetEstimator_Base.generated.h"

struct FAITargetSortData
{
	AActor* Actor;
	float Cost;

	FORCEINLINE bool operator<(const FAITargetSortData& InOther) const { return Cost < InOther.Cost; }
};

/**
 * 
 */
UCLASS(Abstract, Const, EditInlineNew, Blueprintable)
class INTELLIGENCEDELIVERY_API UAITargetEstimator_Base : public UObject
{
	GENERATED_BODY()
	
public:

	UAITargetEstimator_Base();
	
//~ Begin Editor
#if WITH_EDITOR
	/**
	 * Allow each Target Filter to validate its own data. Any warnings/errors will immediately show up in the Editor.
	 * The default implementation ensures we only have a single type of any given class.
	 */
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& InContext) const override; // UObject
#endif
//~ End Editor

//~ Begin Sort
public:
	uint8 GetCostValue() const { return static_cast<uint8>(Cost); }
	virtual void InitializeFromAsset(UBehaviorTree& InTreeAsset) {};
	void EstimateActors(UBehaviorTreeComponent& InOwnerTree, TArray<FAITargetSortData>& InOutActorCostArray);
protected:
	virtual void PreEstimateSetup(UBehaviorTreeComponent& InOwnerTree, const TArray<FAITargetSortData>& InCurrentSortData) {}
	virtual float GetActorCost(const AActor* InActor, const TArray<FAITargetSortData>& InCurrentSortData) const { return 0; }

	enum EEstimatorCost : uint8
	{
		/** Linearly scaled reading, math operations. */
		Low,
		/** Exponentially scaled from actors number or when processing data from multiple sources. */
		Medium,
		/** Really expensive calls (e.g. visibility traces, pathfinding).  */
		High
	};
	EEstimatorCost Cost;
//~ End Sort
};
