// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_IsInDefenceRequiredRadius.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_IsInDefenceRequiredRadius : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_IsInDefenceRequiredRadius();

protected:

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const override;
};
