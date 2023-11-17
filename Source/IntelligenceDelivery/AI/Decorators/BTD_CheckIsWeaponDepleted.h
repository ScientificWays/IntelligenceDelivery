// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Inventory/Types_Weapon.h"

#include "AI/Decorators/BTD_Tickable.h"

#include "BTD_CheckIsWeaponDepleted.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckIsWeaponDepleted : public UBTD_Tickable
{
	GENERATED_BODY()

public:

	UBTD_CheckIsWeaponDepleted();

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
