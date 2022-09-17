// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "IDAssetManager.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAssetManager : public UAssetManager
{
	GENERATED_BODY()

public:

	static FPrimaryAssetType AddonInfoDataAssetType;
	static FPrimaryAssetType GameModeDataAssetType;
	static FPrimaryAssetType MapDataAssetType;
	static FPrimaryAssetType ConfigDataAssetType;

	static UIDAssetManager& Get();

	UIDAssetManager();

//~ Begin Paths
protected:
	void ScanPrimaryAssetTypesFromConfig() override; // UAssetManager
//~ End Paths

//~ Begin Lobby
public:

	UPROPERTY()
	FLobbySettings RelevantLobbySettings;
//~ End Lobby
};
