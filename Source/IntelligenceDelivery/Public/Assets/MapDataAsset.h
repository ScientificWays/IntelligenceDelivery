// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "MapDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UMapDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UMapDataAsset();

//~ Begin Info
public:
	
	UPROPERTY(Category = "Menu", EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;
	
	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	FString UniqueName;
	
	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly, meta = (AssetBundles = "Menu"))
	TSoftObjectPtr<UTexture2D> Icon;

	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	TSet<FString> SupportedGameModes;
//~ End Info
	
//~ Begin Map
public:
	
	UPROPERTY(Category = "Map", EditDefaultsOnly, meta = (AssetBundles = "Game"))
	TSoftObjectPtr<UWorld> MapAsset;
//~ End Map
};
