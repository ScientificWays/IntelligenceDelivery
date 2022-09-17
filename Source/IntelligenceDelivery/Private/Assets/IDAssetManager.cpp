// Scientific Ways

#include "Assets/IDAssetManager.h"

#include "Assets/MapDataAsset.h"
#include "Assets/ConfigDataAsset.h"
#include "Assets/GameModeDataAsset.h"
#include "Assets/AddonInfoDataAsset.h"

FPrimaryAssetType UIDAssetManager::AddonInfoDataAssetType = FPrimaryAssetType(TEXT("AddonInfoDataAsset"));
FPrimaryAssetType UIDAssetManager::GameModeDataAssetType = FPrimaryAssetType(TEXT("GameModeDataAsset"));
FPrimaryAssetType UIDAssetManager::MapDataAssetType = FPrimaryAssetType(TEXT("MapDataAsset"));
FPrimaryAssetType UIDAssetManager::ConfigDataAssetType = FPrimaryAssetType(TEXT("ConfigDataAsset"));

UIDAssetManager& UIDAssetManager::Get()
{
	UIDAssetManager* IDAssetManager = Cast<UIDAssetManager>(GEngine->AssetManager);

	check(IDAssetManager);

	return *IDAssetManager;
}

UIDAssetManager::UIDAssetManager()
{

}

//~ Begin Paths
void UIDAssetManager::ScanPrimaryAssetTypesFromConfig()
{
	PushBulkScanning();

	Super::ScanPrimaryAssetTypesFromConfig();

	TArray<TSharedRef<IPlugin>> EnabledContentPlugins = IPluginManager::Get().GetEnabledPluginsWithContent();
	
	for (const TSharedRef<IPlugin>& SamplePlugin : EnabledContentPlugins)
	{
		if (SamplePlugin->GetType() == EPluginType::Engine || SamplePlugin->GetType() == EPluginType::Enterprise)
		{
			continue;
		}
		ScanPathForPrimaryAssets(GameModeDataAssetType, TEXT("/") + SamplePlugin->GetName(), UGameModeDataAsset::StaticClass(), false, false, false);

		ScanPathForPrimaryAssets(AddonInfoDataAssetType, TEXT("/") + SamplePlugin->GetName(), UAddonInfoDataAsset::StaticClass(), false, false, false);

		ScanPathForPrimaryAssets(MapDataAssetType, TEXT("/") + SamplePlugin->GetName(), UMapDataAsset::StaticClass(), false, false, false);

		ScanPathForPrimaryAssets(ConfigDataAssetType, TEXT("/") + SamplePlugin->GetName(), UConfigDataAsset::StaticClass(), false, false, false);
	}
	PopBulkScanning();
}
//~ End Paths
