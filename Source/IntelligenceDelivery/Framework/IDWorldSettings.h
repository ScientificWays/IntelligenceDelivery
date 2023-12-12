// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDWorldSettings.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDWorldSettings : public AWorldSettings
{
	GENERATED_BODY()

public:

	AIDWorldSettings();
		
//~ Begin Initialize
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	void PostInitializeComponents() override; // AActor
//~ End Initialize

//~ Begin DataAssets
public:

	// Default variable used in editor preview mode
	UPROPERTY(Category = DataAssets, Replicated, EditAnywhere, BlueprintReadOnly)
	TObjectPtr<const class UMapDataAsset> MapDataAsset;
//~ End DataAssets
};
