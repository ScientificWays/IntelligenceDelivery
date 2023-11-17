// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Materials.h"

#include "ItemDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UItemDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UItemDataAsset();
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& InContext) const override; // UObject
#endif
//~ End Editor
	
public:

	UPROPERTY(Category = "Name", BlueprintReadOnly, EditDefaultsOnly)
	FName UniqueName = NAME_None;

	UPROPERTY(Category = "Name", BlueprintReadOnly, EditDefaultsOnly)
	FText DisplayName = FText::GetEmpty();

	UPROPERTY(Category = "Widgets", BlueprintReadOnly, EditDefaultsOnly)
	TSoftObjectPtr<UTexture2D> Thumbnail = nullptr;

	UPROPERTY(Category = "Widgets", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1.0", UIMin = "64.0", UIMax = "256", Delta = "1.0"))
	FVector2D SlotSize = FVector2D(64.0f, 64.0f);

	UPROPERTY(Category = "Widgets", BlueprintReadOnly, EditDefaultsOnly)
	FWidgetTransform ThumbnailTransform = FWidgetTransform();

	/**
	 *	Used for several different things:
	 *	1) Make AI pick up better item if teammate player doesn't need it
	 *	2) Make character cosmetic reaction (e.g. voice acting) which depends quality
	 */
	UPROPERTY(Category = "Quality", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float DefaultQuality = 1.0f;

	UPROPERTY(Category = "Pickup", BlueprintReadOnly, EditDefaultsOnly)
	bool bHasPickup = true;

	UPROPERTY(Category = "Pickup", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bHasPickup", EditConditionHides))
	TObjectPtr<UStaticMesh> PickupStaticMesh = nullptr;

	UPROPERTY(Category = "Pickup", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bHasPickup", EditConditionHides))
	FOutlineData PickupOutlineData = FOutlineData();

	UPROPERTY(Category = "Pickup", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bHasPickup", EditConditionHides))
	TSubclassOf<class UIDWidget_ItemHint> PickupHintWidgetClass = nullptr;
};
