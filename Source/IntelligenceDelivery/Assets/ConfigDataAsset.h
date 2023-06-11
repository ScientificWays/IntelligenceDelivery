// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"

#include "Assets/IDDataAsset_Base.h"

#include "ConfigDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UConfigDataAsset : public UIDDataAsset_Base
{
	GENERATED_BODY()

public:

	UConfigDataAsset();
	
//~ Begin Info
public:
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	EConfigType Type;

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "Type == EConfigType::GameMode"))
	TSet<FString> SupportedGameModes;
//~ End Info

//~ Begin Config
public:

	UPROPERTY(Category = "Config", BlueprintReadOnly, EditDefaultsOnly)
	TMap<FName, FString> KeyValuesMap;
//~ End Config
};
