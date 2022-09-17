// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_IsInCover.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_IsInCover : public UBTDecorator
{
	GENERATED_BODY()
	
public:

	UBTD_IsInCover();

protected:

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};
