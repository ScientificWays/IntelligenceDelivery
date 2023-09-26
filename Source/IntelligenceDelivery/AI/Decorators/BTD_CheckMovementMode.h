// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Decorators/BTD_Tickable_Base.h"

#include "BTD_CheckMovementMode.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckMovementMode : public UBTD_Tickable_Base
{
	GENERATED_BODY()
	
public:

	UBTD_CheckMovementMode();

//~ Begin Decorator
protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override; // UBTDecorator
//~ End Decorator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	TEnumAsByte<EMovementMode> RequiredMode;

	UPROPERTY(Category = "Settings", EditAnywhere)
	uint8 RequiredCustomMode;
//~ End Settings
};
