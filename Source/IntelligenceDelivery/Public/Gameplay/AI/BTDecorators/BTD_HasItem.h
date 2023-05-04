// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Inventory.h"

#include "BTD_HasItem.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_HasItem : public UBTDecorator
{
	GENERATED_BODY()
	
public:

	UBTD_HasItem();

protected:

	UPROPERTY(EditAnywhere, Category = "Settings")
	ESlotType BySlotType;

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};
