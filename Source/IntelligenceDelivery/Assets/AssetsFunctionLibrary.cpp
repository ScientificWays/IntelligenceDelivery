// Scientific Ways

#include "Assets/AssetsFunctionLibrary.h"

#include "Assets/IDAssetManager.h"
#include "Assets/Addons/MapDataAsset.h"
#include "Assets/Addons/GameModeDataAsset.h"
#include "Assets/Addons/AddonInfoDataAsset.h"

#include "TextureCompiler.h"
#include "UObject/UnrealTypePrivate.h"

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
			if (!GameModeFilter.IsEmpty() && !SampleDataAsset->GetDefaultObject<UMapDataAsset>()->CanSupportGameMode(GameModeFilter))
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

void UAssetsFunctionLibrary::GetMapDataAssets(TArray<UMapDataAsset*>& OutArray, const UGameModeDataAsset* InGameModeFilter)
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
			if (!GameModeFilter.IsEmpty() && !SampleDataAsset->CanSupportGameMode(GameModeFilter))
			{
				continue;
			}
			OutArray.Add(SampleDataAsset);
		}
	}
}
//~ End Addons

//~ Begin Textures
void UAssetsFunctionLibrary::FinishTexturesCompilation(const TArray<UTexture*>& InTextureArray)
{
#if WITH_EDITOR
	FTextureCompilingManager::Get().FinishCompilation(InTextureArray);
#endif // WITH_EDITOR
}
//~ End Textures
