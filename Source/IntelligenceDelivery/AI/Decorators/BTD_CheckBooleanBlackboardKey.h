// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_CheckBooleanBlackboardKey.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckBooleanBlackboardKey : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_CheckBooleanBlackboardKey();

protected:

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override;

	UPROPERTY(Category = "Keys", EditAnywhere, BlueprintReadWrite)
	FBlackboardKeySelector InBooleanKey;
};
