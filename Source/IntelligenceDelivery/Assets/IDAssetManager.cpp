// Scientific Ways

#include "Assets/IDAssetManager.h"

#include "Assets/MapDataAsset.h"
#include "Assets/ConfigDataAsset.h"
#include "Assets/GameModeDataAsset.h"
#include "Assets/AddonInfoDataAsset.h"

#include "GAS/IDGameplayTags.h"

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

	// This does all of the scanning, need to do this now even if loads are deferred
	Super::StartInitialLoading();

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

void UIDAssetManager::InitializeAbilitySystem()
{
	//SCOPED_BOOT_TIMING("UIDAssetManager::InitializeAbilitySystem");

	FIDGameplayTags::InitializeNativeTags();

	UAbilitySystemGlobals::Get().InitGlobalData();
}
//~ End Initialize
