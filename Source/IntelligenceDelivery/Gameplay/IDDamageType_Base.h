// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDDamageType_Base.generated.h"

/**
 * 
 */
UCLASS()
class UIDDamageType_Base : public UDamageType
{
	GENERATED_BODY()

public:

	UIDDamageType_Base();
	
//~ Begin Info
public:
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FText DisplayName = FText();
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly, meta = (AssetBundles = "Game"))
	TSoftObjectPtr<UTexture2D> Image = nullptr;
//~ End Info
};
