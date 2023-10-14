// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Inventory.h"

#include "AI/Decorators/BTD_Tickable.h"

#include "BTD_HasAmmo.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_HasAmmo : public UBTD_Tickable
{
	GENERATED_BODY()

public:

	UBTD_HasAmmo();

//~ Begin Decorator
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override; // UBTDecorator
//~ End Decorator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	ESlotType SlotType;
//~ End Settings
};
