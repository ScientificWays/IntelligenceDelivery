// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Decorators/BTD_Tickable.h"

#include "BTD_CanInteract.generated.h"

/**
 *	Check if Owner can interact with target from BlackboardKey
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CanInteract : public UBTD_Tickable
{
	GENERATED_BODY()

public:

	UBTD_CanInteract();

//~ Begin Decorator
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual void InitializeFromAsset(UBehaviorTree& InTreeAsset) override; // UBTNode
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override; // UBTDecorator
//~ End Decorator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector SourceKey;

	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector TargetKey;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bCheckDistance;
//~ End Settings
};
