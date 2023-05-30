// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/IDDataAsset_Base.h"

#include "MapDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UMapDataAsset : public UIDDataAsset_Base
{
	GENERATED_BODY()

public:

	UMapDataAsset();

//~ Begin Info
public:
	
	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	TSet<FString> SupportedGameModes;
//~ End Info
	
//~ Begin Map
public:
	
	UPROPERTY(Category = "Map", EditDefaultsOnly, meta = (AssetBundles = "Game"))
	TSoftObjectPtr<UWorld> MapAsset;
//~ End Map
};
