// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"

#include "ConfigDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UConfigDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UConfigDataAsset();
	
//~ Begin Info
public:
	
	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	EConfigType Type;
	
	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;
	
	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	FString UniqueName;
	
	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly, meta = (AssetBundles = "Menu"))
	TSoftObjectPtr<UTexture2D> Icon;

	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "Type == EConfigType::GameMode"))
	TSet<FString> SupportedGameModes;
//~ End Info

//~ Begin Config
public:

	UPROPERTY(Category = Config, EditDefaultsOnly, BlueprintReadOnly)
	TMap<FString, FString> ConfigKeyValues;
//~ End Config
};
