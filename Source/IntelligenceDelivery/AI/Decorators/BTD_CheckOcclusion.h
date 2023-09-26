// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Decorators/BTD_Tickable_Base.h"

#include "BTD_CheckOcclusion.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckOcclusion : public UBTD_Tickable_Base
{
	GENERATED_BODY()
	
public:

	UBTD_CheckOcclusion();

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

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "ToTargetKey.SelectedKeyName.IsNone()"))
	float Distance;

	UPROPERTY(Category = "Settings", EditAnywhere)
	FRotator RotationOffset;

	UPROPERTY(Category = "Settings", EditAnywhere)
	TEnumAsByte<ETraceTypeQuery> TraceChannel;

	UPROPERTY(Category = "Settings", EditAnywhere)
	TEnumAsByte<EDrawDebugTrace::Type> DrawDebugTraceType;
//~ End Settings
};
