// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_CanPlaceBuilding.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CanPlaceBuilding : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_CanPlaceBuilding();

protected:

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};
