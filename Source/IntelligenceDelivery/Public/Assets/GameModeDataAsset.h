// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "GameModeDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UGameModeDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UGameModeDataAsset();
	
//~ Begin Info
public:

	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;
	
	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly, meta = (AssetBundles = "Menu"))
	TSoftObjectPtr<UTexture2D> Icon;

	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	FString UniqueName;
//~ End Info
	
//~ Begin Teams
public:
	UPROPERTY(Category = "Teams", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FLobbyTeamData> TeamDataArray;
//~ End Teams
	
//~ Begin Classes
public:

	UPROPERTY(Category = Classes, EditDefaultsOnly, BlueprintReadOnly, meta = (AssetBundles = "Game"))
	TSoftClassPtr<class AIDGameMode> GameModeAsset;
//~ End Classes
};
