// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Inventory/WeaponDataAsset.h"

#include "PlaceableDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UPlaceableDataAsset : public UWeaponDataAsset
{
	GENERATED_BODY()

public:

	UPlaceableDataAsset();
	
	UPROPERTY(Category = "Place", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData PlaceMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Place", BlueprintReadOnly, EditDefaultsOnly)
	TSoftClassPtr<AActor> PlaceableClass = nullptr;

	UPROPERTY(Category = "Place", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 PlaceMaxCharges = 1;

	UPROPERTY(Category = "Place", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 MaxPlaced = 10;

	UPROPERTY(Category = "Preview", BlueprintReadOnly, EditDefaultsOnly)
	TSoftClassPtr<class AIDPreview> PreviewClass = nullptr;

	UPROPERTY(Category = "Preview", BlueprintReadOnly, EditDefaultsOnly)
	float PreviewInitialYawOffset = 0.0f;
};
