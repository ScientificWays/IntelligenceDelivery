// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Addons/AddonDataAsset.h"

#include "MapDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UMapDataAsset : public UAddonDataAsset
{
	GENERATED_BODY()

public:

	UMapDataAsset();

//~ Begin Info
public:
	
	UFUNCTION(Category = "Config", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	bool CanSupportGameMode(const FString& InGameModeName) const;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	TSet<FString> SupportedGameModesPrefixSet;
//~ End Info
	
//~ Begin Map
public:
	
	UPROPERTY(Category = "Map", EditDefaultsOnly, meta = (AssetBundles = "Game"))
	TSoftObjectPtr<UWorld> MapAsset;
//~ End Map
};
