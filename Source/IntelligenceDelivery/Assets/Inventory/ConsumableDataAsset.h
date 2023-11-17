// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Inventory/WeaponDataAsset.h"

#include "ConsumableDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UConsumableDataAsset : public UWeaponDataAsset
{
	GENERATED_BODY()

public:

	UConsumableDataAsset();
	
	UPROPERTY(Category = "Consume", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData ConsumeMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Consume", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> ConsumeEffectClass = nullptr;

	UPROPERTY(Category = "Consume", BlueprintReadOnly, EditDefaultsOnly)
	bool bHealing = false;

	UPROPERTY(Category = "Consume", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 ConsumeMaxCharges = 1;
};
