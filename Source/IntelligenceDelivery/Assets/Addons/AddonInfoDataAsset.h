// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"

#include "Assets/Addons/AddonDataAsset.h"

#include "AddonInfoDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAddonInfoDataAsset : public UAddonDataAsset
{
	GENERATED_BODY()

public:

	UAddonInfoDataAsset();
	
//~ Begin Info
public:
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	EAddonType Type;
//~ End Info
};
