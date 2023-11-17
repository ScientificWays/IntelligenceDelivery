// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Inventory/ItemDataAsset.h"

#include "AmmoDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAmmoDataAsset : public UItemDataAsset
{
	GENERATED_BODY()

public:

	UAmmoDataAsset();
	
	UPROPERTY(Category = "Usage", BlueprintReadOnly, EditDefaultsOnly)
	TSet<TSubclassOf<class UWeaponDataAsset>> UsedByWeaponsClassesSet;

	UPROPERTY(Category = "Usage", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1", UIMax = "999"))
	int32 MaxAmmo = 40;

	UPROPERTY(Category = "Pickup", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1", UIMax = "999"))
	int32 PickupAmmoMinimal = 5;

	UPROPERTY(Category = "Pickup", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1", UIMax = "999"))
	int32 PickupAmmoFull = 10;
};
