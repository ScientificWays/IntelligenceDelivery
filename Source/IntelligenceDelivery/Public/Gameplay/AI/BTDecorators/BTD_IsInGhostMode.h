// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_IsInGhostMode.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_IsInGhostMode : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_IsInGhostMode();

protected:

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};
