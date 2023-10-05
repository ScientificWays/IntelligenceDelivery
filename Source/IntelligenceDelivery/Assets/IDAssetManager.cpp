// Scientific Ways

#include "Assets/IDAssetManager.h"

#include "Assets/MapDataAsset.h"
#include "Assets/ConfigDataAsset.h"
#include "Assets/GameModeDataAsset.h"
#include "Assets/AddonInfoDataAsset.h"

#include "GAS/IDGameplayTags.h"

DEFINE_LOG_CATEGORY(LogIDAssetManager);

FPrimaryAssetType UIDAssetManager::AddonInfoDataAssetType = FPrimaryAssetType(TEXT("AddonInfoDataAsset"));
FPrimaryAssetType UIDAssetManager::GameModeDataAssetType = FPrimaryAssetType(TEXT("GameModeDataAsset"));
FPrimaryAssetType UIDAssetManager::MapDataAssetType = FPrimaryAssetType(TEXT("MapDataAsset"));
FPrimaryAssetType UIDAssetManager::ConfigDataAssetType = FPrimaryAssetType(TEXT("ConfigDataAsset"));

//#define STARTUP_JOB_WEIGHTED(JobFunc, JobWeight) StartupJobs.Add(FIDAssetManagerStartupJob(#JobFunc, [this](const FLyraAssetManagerStartupJob& StartupJob, TSharedPtr<FStreamableHandle>& LoadHandle){JobFunc;}, JobWeight))
//#define STARTUP_JOB(JobFunc) STARTUP_JOB_WEIGHTED(JobFunc, 1.f)

UIDAssetManager& UIDAssetManager::Get()
{
	UIDAssetManager* IDAssetManager = Cast<UIDAssetManager>(GEngine->AssetManager);
	check(IDAssetManager);

	return *IDAssetManager;
}

UIDAssetManager::UIDAssetManager()
{

}

void UIDAssetManager::StartInitialLoading() // UAssetManager
{
	//SCOPED_BOOT_TIMING("UIDAssetManager::StartInitialLoading");

	Super::StartInitialLoading();

	ScanAddonAssetTypesInPlugins();

	InitializeAbilitySystem();
	//InitializeGameplayCueManager();

	/*STARTUP_JOB(InitializeAbilitySystem());
	STARTUP_JOB(InitializeGameplayCueManager());
	{
		// Load base game data asset
		STARTUP_JOB_WEIGHTED(GetGameData(), 25.f);
	}

	// Run all the queued up startup jobs
	DoAllStartupJobs();*/
}

void UIDAssetManager::ScanPrimaryAssetTypesFromConfig()
{
	Super::ScanPrimaryAssetTypesFromConfig();

	
}

void UIDAssetManager::ScanAddonAssetTypesInPlugins()
{
	PushBulkScanning();

	TArray<TSharedRef<IPlugin>> EnabledContentPlugins = IPluginManager::Get().GetEnabledPluginsWithContent();

	UE_LOG(LogIDAssetManager, Log, TEXT("UIDAssetManager::ScanAddonAssetTypesInPlugins() EnabledContentPlugins.Num() == %i"), EnabledContentPlugins.Num());

	for (const TSharedRef<IPlugin>& SamplePlugin : EnabledContentPlugins)
	{
		if (SamplePlugin->GetType() == EPluginType::Engine || SamplePlugin->GetType() == EPluginType::Enterprise)
		{
			continue;
		}
		FString SamplePath = TEXT("/") + SamplePlugin->GetName();

		UE_LOG(LogIDAssetManager, Log, TEXT("UIDAssetManager::ScanAddonAssetTypesInPlugins() Scanning user plugin path %s"), *SamplePath);

		int32 AddonDataAssetNum = ScanPathForPrimaryAssets(AddonInfoDataAssetType, SamplePath, UAddonInfoDataAsset::StaticClass(), false, false, true);
		int32 GameModeDataAssetNum = ScanPathForPrimaryAssets(GameModeDataAssetType, SamplePath, UGameModeDataAsset::StaticClass(), false, false, true);
		int32 ConfigDataAssetNum = ScanPathForPrimaryAssets(ConfigDataAssetType, SamplePath, UConfigDataAsset::StaticClass(), false, false, true);
		int32 MapDataAssetNum = ScanPathForPrimaryAssets(MapDataAssetType, SamplePath, UMapDataAsset::StaticClass(), false, false, true);

		UE_LOG(LogIDAssetManager, Log, TEXT("UIDAssetManager::ScanAddonAssetTypesInPlugins() Found %i addon data assets, %i game mode data assets, %i config data assets, %i map data assets"), AddonDataAssetNum, GameModeDataAssetNum, ConfigDataAssetNum, MapDataAssetNum);
	}
	PopBulkScanning();
}

void UIDAssetManager::InitializeAbilitySystem()
{
	//SCOPED_BOOT_TIMING("UIDAssetManager::InitializeAbilitySystem");

	//FIDGameplayTags::InitializeNativeTags();

	UAbilitySystemGlobals::Get().InitGlobalData();
}
//~ End Initialize
