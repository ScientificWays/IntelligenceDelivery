// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Decorators/BTD_Tickable.h"

#include "BTD_CheckDistance.generated.h"

/**
 *	Check distance between two Targets and pass if it more than MinDistance.
 *	If either Target is not set, first key (likely SelfActor) is used.
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckDistance : public UBTD_Tickable
{
	GENERATED_BODY()
	
public:

	UBTD_CheckDistance();

//~ Begin Decorator
protected:
	virtual void InitializeFromAsset(UBehaviorTree& InTreeAsset) override; // UBTNode
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override; // UBTDecorator
//~ End Decorator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector FromTargetKey;

	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector ToTargetKey;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!MinDistanceKey.IsSet()"))
	float MinDistance;

	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector MinDistanceKey;
//~ End Settings
};
