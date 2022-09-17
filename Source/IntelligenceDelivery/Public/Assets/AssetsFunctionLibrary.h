// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AssetsFunctionLibrary.generated.h"

/**
 *
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAssetsFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

//~ Begin Addons
	UFUNCTION(Category = Addons, BlueprintCallable)
	static void GetAddonInfoDataAssetsClass(TArray<TSubclassOf<class UAddonInfoDataAsset>>& OutArray, const bool bFilterByType, const EAddonType InFilterType);

	UFUNCTION(Category = Addons, BlueprintCallable)
	static void GetGameModeDataAssetsClass(TArray<TSubclassOf<class UGameModeDataAsset>>& OutArray);
	
	UFUNCTION(Category = Addons, BlueprintCallable, meta = (AutoCreateRefTerm = "InGameModeFilter"))
	static void GetMapDataAssetsClass(TArray<TSubclassOf<class UMapDataAsset>>& OutArray, const TSubclassOf<class UGameModeDataAsset>& InGameModeFilter);
	
	UFUNCTION(Category = Addons, BlueprintCallable, meta = (AutoCreateRefTerm = "InGameModeFilter"))
	static void GetConfigDataAssetsClass(TArray<TSubclassOf<class UConfigDataAsset>>& OutArray, const bool bFilterByType, const EConfigType InFilterType, const TSubclassOf<class UGameModeDataAsset>& InGameModeFilter);

	UFUNCTION(Category = Addons, BlueprintCallable)
	static void GetAddonInfoDataAssets(TArray<class UAddonInfoDataAsset*>& OutArray, const bool bFilterByType, const EAddonType InFilterType);

	UFUNCTION(Category = Addons, BlueprintCallable)
	static void GetGameModeDataAssets(TArray<class UGameModeDataAsset*>& OutArray);
	
	UFUNCTION(Category = Addons, BlueprintCallable)
	static void GetMapDataAssets(TArray<class UMapDataAsset*>& OutArray, class UGameModeDataAsset* InGameModeFilter);
	
	UFUNCTION(Category = Addons, BlueprintCallable)
	static void GetConfigDataAssets(TArray<class UConfigDataAsset*>& OutArray, const bool bFilterByType, const EConfigType InFilterType, class UGameModeDataAsset* InGameModeFilter);
//~ End Addons
};
