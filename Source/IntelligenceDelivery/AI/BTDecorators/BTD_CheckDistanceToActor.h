// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_CheckDistanceToActor.generated.h"

/** Pass if current distance less than conditional distance
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckDistanceToActor : public UBTDecorator
{
	GENERATED_BODY()
	
public:

	UBTD_CheckDistanceToActor();

protected:

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const override;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bUseConditionalDistanceFromKey = false;

	// Decorator pass if distance more than value
	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!bUseConditionalDistanceFromKey"))
	float InConditionalDistance = 0.0f;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InActorKey; // AActor*

	// Decorator pass if distance more than value
	UPROPERTY(Category = "Input keys", EditAnywhere, meta = (EditCondition = "bUseConditionalDistanceFromKey"))
	FBlackboardKeySelector InConditionalDistanceKey; // float
};
