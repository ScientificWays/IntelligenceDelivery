// Scientific Ways

#include "Assets/AssetsFunctionLibrary.h"

#include "Assets/MapDataAsset.h"
#include "Assets/IDAssetManager.h"
#include "Assets/ConfigDataAsset.h"
#include "Assets/GameModeDataAsset.h"
#include "Assets/AddonInfoDataAsset.h"

//~ Begin Addons
void UAssetsFunctionLibrary::GetAddonInfoDataAssetsClass(TArray<TSubclassOf<UAddonInfoDataAsset>>& OutArray, const bool bFilterByType, const EAddonType InFilterType)
{
	UIDAssetManager& IDAssetManager = UIDAssetManager::Get();

	OutArray.Empty();

	TArray<FPrimaryAssetId> SampleAssetIdArray;

	IDAssetManager.GetPrimaryAssetIdList(UIDAssetManager::AddonInfoDataAssetType, SampleAssetIdArray);

	for (const FPrimaryAssetId& SampleAssetId : SampleAssetIdArray)
	{
		TSubclassOf<UAddonInfoDataAsset> SampleDataAsset = Cast<UClass>(IDAssetManager.GetPrimaryAssetObject(SampleAssetId));

		if (bFilterByType && SampleDataAsset->GetDefaultObject<UAddonInfoDataAsset>()->Type != InFilterType)
		{
			continue;
		}
		OutArray.Add(SampleDataAsset);
	}
}

void UAssetsFunctionLibrary::GetGameModeDataAssetsClass(TArray<TSubclassOf<UGameModeDataAsset>>& OutArray)
{
	UIDAssetManager& IDAssetManager = UIDAssetManager::Get();

	OutArray.Empty();

	TArray<FPrimaryAssetId> SampleAssetIdArray;

	IDAssetManager.GetPrimaryAssetIdList(UIDAssetManager::GameModeDataAssetType, SampleAssetIdArray);

	for (const FPrimaryAssetId& SampleAssetId : SampleAssetIdArray)
	{
		if (TSubclassOf<UGameModeDataAsset> SampleDataAsset = IDAssetManager.GetPrimaryAssetObjectClass<UGameModeDataAsset>(SampleAssetId))
		{
			OutArray.Add(SampleDataAsset);
		}
	}
}

void UAssetsFunctionLibrary::GetMapDataAssetsClass(TArray<TSubclassOf<UMapDataAsset>>& OutArray, const TSubclassOf<UGameModeDataAsset>& InGameModeFilter)
{
	FString GameModeFilter = InGameModeFilter ? InGameModeFilter->GetDefaultObject<UGameModeDataAsset>()->UniqueName : FString();
	
	UIDAssetManager& IDAssetManager = UIDAssetManager::Get();

	OutArray.Empty();

	TArray<FPrimaryAssetId> SampleAssetIdArray;

	IDAssetManager.GetPrimaryAssetIdList(UIDAssetManager::MapDataAssetType, SampleAssetIdArray);

	for (const FPrimaryAssetId& SampleAssetId : SampleAssetIdArray)
	{
		if (TSubclassOf<UMapDataAsset> SampleDataAsset = IDAssetManager.GetPrimaryAssetObjectClass<UMapDataAsset>(SampleAssetId))
		{
			if (!GameModeFilter.IsEmpty() && !SampleDataAsset->GetDefaultObject<UMapDataAsset>()->SupportedGameModes.Contains(GameModeFilter))
			{
				continue;
			}
			OutArray.Add(SampleDataAsset);
		}
	}
}

void UAssetsFunctionLibrary::GetConfigDataAssetsClass(TArray<TSubclassOf<UConfigDataAsset>>& OutArray, const bool bFilterByType, const EConfigType InFilterType, const TSubclassOf<UGameModeDataAsset>& InGameModeFilter)
{
	FString GameModeFilter = InGameModeFilter ? InGameModeFilter->GetDefaultObject<UGameModeDataAsset>()->UniqueName : FString();

	UIDAssetManager& IDAssetManager = UIDAssetManager::Get();

	OutArray.Empty();

	TArray<FPrimaryAssetId> SampleAssetIdArray;

	IDAssetManager.GetPrimaryAssetIdList(UIDAssetManager::ConfigDataAssetType, SampleAssetIdArray);

	for (const FPrimaryAssetId& SampleAssetId : SampleAssetIdArray)
	{
		if (TSubclassOf<UConfigDataAsset> SampleDataAsset = IDAssetManager.GetPrimaryAssetObjectClass<UConfigDataAsset>(SampleAssetId))
		{
			if (bFilterByType && SampleDataAsset->GetDefaultObject<UConfigDataAsset>()->Type != InFilterType)
			{
				continue;
			}
			if (!GameModeFilter.IsEmpty() && !SampleDataAsset->GetDefaultObject<UConfigDataAsset>()->SupportedGameModes.Contains(GameModeFilter))
			{
				continue;
			}
			OutArray.Add(SampleDataAsset);
		}
	}
}

void UAssetsFunctionLibrary::GetAddonInfoDataAssets(TArray<UAddonInfoDataAsset*>& OutArray, const bool bFilterByType, const EAddonType InFilterType)
{
	UIDAssetManager& IDAssetManager = UIDAssetManager::Get();

	OutArray.Empty();

	TArray<FPrimaryAssetId> SampleAssetIdArray;

	IDAssetManager.GetPrimaryAssetIdList(UIDAssetManager::AddonInfoDataAssetType, SampleAssetIdArray);

	for (const FPrimaryAssetId& SampleAssetId : SampleAssetIdArray)
	{
		if (UAddonInfoDataAsset* SampleDataAsset = IDAssetManager.GetPrimaryAssetObject<UAddonInfoDataAsset>(SampleAssetId))
		{
			if (bFilterByType && SampleDataAsset->Type != InFilterType)
			{
				continue;
			}
			OutArray.Add(SampleDataAsset);
		}
	}
}

void UAssetsFunctionLibrary::GetGameModeDataAssets(TArray<UGameModeDataAsset*>& OutArray)
{
	UIDAssetManager& IDAssetManager = UIDAssetManager::Get();

	OutArray.Empty();

	TArray<FPrimaryAssetId> SampleAssetIdArray;

	IDAssetManager.GetPrimaryAssetIdList(UIDAssetManager::GameModeDataAssetType, SampleAssetIdArray);

	for (const FPrimaryAssetId& SampleAssetId : SampleAssetIdArray)
	{
		if (UGameModeDataAsset* SampleDataAsset = IDAssetManager.GetPrimaryAssetObject<UGameModeDataAsset>(SampleAssetId))
		{
			if (SampleDataAsset->bHideInGameLists)
			{
				continue;
			}
			OutArray.Add(SampleDataAsset);
		}
	}
}

void UAssetsFunctionLibrary::GetMapDataAssets(TArray<UMapDataAsset*>& OutArray, UGameModeDataAsset* InGameModeFilter)
{
	FString GameModeFilter = InGameModeFilter ? InGameModeFilter->UniqueName : FString();

	UIDAssetManager& IDAssetManager = UIDAssetManager::Get();

	OutArray.Empty();

	TArray<FPrimaryAssetId> SampleAssetIdArray;

	IDAssetManager.GetPrimaryAssetIdList(UIDAssetManager::MapDataAssetType, SampleAssetIdArray);

	for (const FPrimaryAssetId& SampleAssetId : SampleAssetIdArray)
	{
		if (UMapDataAsset* SampleDataAsset = IDAssetManager.GetPrimaryAssetObject<UMapDataAsset>(SampleAssetId))
		{
			if (SampleDataAsset->bHideInGameLists)
			{
				continue;
			}
			if (!GameModeFilter.IsEmpty() && !SampleDataAsset->SupportedGameModes.Contains(GameModeFilter))
			{
				continue;
			}
			OutArray.Add(SampleDataAsset);
		}
	}
}

void UAssetsFunctionLibrary::GetConfigDataAssets(TArray<UConfigDataAsset*>& OutArray, const bool bFilterByType, const EConfigType InConfigType, UGameModeDataAsset* InGameModeFilter)
{
	FString GameModeFilter = InGameModeFilter ? InGameModeFilter->UniqueName : FString();

	UIDAssetManager& IDAssetManager = UIDAssetManager::Get();

	OutArray.Empty();

	TArray<FPrimaryAssetId> SampleAssetIdArray;

	IDAssetManager.GetPrimaryAssetIdList(UIDAssetManager::ConfigDataAssetType, SampleAssetIdArray);

	for (const FPrimaryAssetId& SampleAssetId : SampleAssetIdArray)
	{
		if (UConfigDataAsset* SampleDataAsset = IDAssetManager.GetPrimaryAssetObject<UConfigDataAsset>(SampleAssetId))
		{
			if (SampleDataAsset->bHideInGameLists)
			{
				continue;
			}
			if (bFilterByType && SampleDataAsset->Type != InConfigType)
			{
				continue;
			}
			if (!GameModeFilter.IsEmpty() && !SampleDataAsset->SupportedGameModes.Contains(GameModeFilter))
			{
				continue;
			}
			OutArray.Add(SampleDataAsset);
		}
	}
}
//~ End Addons
