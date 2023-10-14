// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Inventory.h"

#include "BTT_ItemSwitch.generated.h"

/**
 * 
 */
UCLASS(meta = (KeyWords = "TryUseAbility, TryActivateAbility"))
class INTELLIGENCEDELIVERY_API UBTT_ItemSwitch : public UBTTaskNode
{
	GENERATED_BODY()

public:

	UBTT_ItemSwitch();

//~ Begin Task
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTTaskNode
//~ End Task

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!bUseSlotType"))
	EItemType ItemType;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!bUseSlotType"))
	bool bSkipDepleted;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bUseSlotType;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "bUseSlotType"))
	ESlotType SlotType;
//~ End Settings
};
