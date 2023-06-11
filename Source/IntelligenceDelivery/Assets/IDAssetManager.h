// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Engine/AssetManager.h"

#include "IDAssetManager.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogIDAssetManager, Log, All);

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
	
//~ Begin Initialize
protected:
	void StartInitialLoading() override; // UAssetManager
	void ScanPrimaryAssetTypesFromConfig() override; // UAssetManager

	void ScanAddonAssetTypesInPlugins();

	void InitializeAbilitySystem();
//~ End Initialize
};
