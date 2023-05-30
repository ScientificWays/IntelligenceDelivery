// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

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
	
//~ Begin Initialize
protected:
	void StartInitialLoading() override; // UAssetManager
	void ScanPrimaryAssetTypesFromConfig() override; // UAssetManager
	void InitializeAbilitySystem();
//~ End Initialize
};
