// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDDataAsset_Base.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDDataAsset_Base : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UIDDataAsset_Base();
	
//~ Begin Info
public:
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FText DisplayName = FText();
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FString UniqueName = FString();
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly, meta = (AssetBundles = "Menu"))
	TSoftObjectPtr<UTexture2D> Image = nullptr;
//~ End Info

//~ Begin Lists
public:

	UPROPERTY(Category = "Lists", BlueprintReadOnly, EditDefaultsOnly)
	bool bHideInGameLists = false;
//~ End Lists
};
