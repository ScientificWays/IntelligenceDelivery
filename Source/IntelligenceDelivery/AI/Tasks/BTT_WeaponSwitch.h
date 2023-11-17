// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Inventory/Types_Weapon.h"

#include "BTT_WeaponSwitch.generated.h"

/**
 * 
 */
UCLASS(meta = (KeyWords = "TryUseAbility, TryActivateAbility"))
class INTELLIGENCEDELIVERY_API UBTT_WeaponSwitch : public UBTTaskNode
{
	GENERATED_BODY()

public:

	UBTT_WeaponSwitch();

//~ Begin Task
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTTaskNode
//~ End Task

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!bUseSlotType"))
	const TSubclassOf<class UWeaponDataAsset> WeaponAssetClass;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!bUseSlotType"))
	bool bSkipDepleted;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bUseSlotType;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "bUseSlotType"))
	ESlotType SlotType;
//~ End Settings
};
