// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Decorators/BTD_Tickable.h"

#include "BTD_CanShoot.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CanShoot : public UBTD_Tickable
{
	GENERATED_BODY()

public:

	UBTD_CanShoot();

//~ Begin Decorator
protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override; // UBTDecorator
//~ End Decorator
};
