// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_IsLocationOpened.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_IsLocationOpened : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_IsLocationOpened();

protected:

	bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const override;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InTargetLocationKey;
};
