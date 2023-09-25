// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_CheckDistanceToActor.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckDistanceToActor : public UBTDecorator
{
	GENERATED_BODY()
	
public:

	UBTD_CheckDistanceToActor();

//~ Begin Decorator
protected:
	virtual void OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree) override; // UBTNode
	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override; // UBTDecorator
//~ End Decorator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!bDistanceFromKey"))
	float MinDistance;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "bDistanceFromKey"))
	FBlackboardKeySelector MinDistanceKey;

	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector TargetActorKey;

	UPROPERTY(Category = "Settings", EditAnywhere)
	float CheckRate;
//~ End Settings
};
