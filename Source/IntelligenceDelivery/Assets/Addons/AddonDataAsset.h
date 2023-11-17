// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AddonDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAddonDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UAddonDataAsset();
	
//~ Begin Info
public:
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FText DisplayName = FText();
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FString UniqueName = FString();
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly, meta = (AssetBundles = "Menu"))
	TSoftObjectPtr<UTexture2D> Image = nullptr;
//~ End Info

//~ Begin Lists
public:

	UPROPERTY(Category = "Lists", BlueprintReadOnly, EditDefaultsOnly)
	bool bHideInGameLists = false;
//~ End Lists
};
