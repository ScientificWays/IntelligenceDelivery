// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Decorators/BTD_Tickable_Base.h"

#include "BTD_CheckDistanceToActor.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckDistanceToActor : public UBTD_Tickable_Base
{
	GENERATED_BODY()
	
public:

	UBTD_CheckDistanceToActor();

//~ Begin Decorator
protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override; // UBTDecorator
//~ End Decorator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!MinDistanceKey.IsSet()"))
	float MinDistance;

	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector MinDistanceKey;

	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector TargetActorKey;
//~ End Settings
};
