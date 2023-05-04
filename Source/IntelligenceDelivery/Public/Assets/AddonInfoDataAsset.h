// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"

#include "AddonInfoDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAddonInfoDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UAddonInfoDataAsset();
	
//~ Begin Menu
public:
	
	UPROPERTY(Category = "Menu", EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;
	
	UPROPERTY(Category = "Menu", EditDefaultsOnly, BlueprintReadOnly)
	EAddonType Type;

	UPROPERTY(Category = "Menu", EditDefaultsOnly, BlueprintReadOnly)
	TSoftObjectPtr<UTexture2D> Icon;
//~ End Menu
};
