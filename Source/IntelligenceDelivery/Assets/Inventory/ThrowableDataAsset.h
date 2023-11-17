// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Inventory/WeaponDataAsset.h"

#include "ThrowableDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UThrowableDataAsset : public UWeaponDataAsset
{
	GENERATED_BODY()

public:

	UThrowableDataAsset();
	
	UPROPERTY(Category = "Raise", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData RaiseMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Throw", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData ThrowMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Throw", BlueprintReadOnly, EditDefaultsOnly)
	TSoftClassPtr<class AIDThrowable> ThrowableClass = nullptr;

	UPROPERTY(Category = "Throw", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 ThrowMaxCharges = 1;
};
