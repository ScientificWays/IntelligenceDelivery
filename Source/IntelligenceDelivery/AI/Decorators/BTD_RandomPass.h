// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_RandomPass.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_RandomPass : public UBTDecorator
{
	GENERATED_BODY()
	
public:

	UBTD_RandomPass();

protected:

	bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float PassProbability = 0.5f;
};
