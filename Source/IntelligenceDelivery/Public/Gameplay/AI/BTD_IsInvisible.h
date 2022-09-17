// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_IsInvisible.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_IsInvisible : public UBTDecorator
{
	GENERATED_BODY()
	
public:

	UBTD_IsInvisible();

protected:

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};
