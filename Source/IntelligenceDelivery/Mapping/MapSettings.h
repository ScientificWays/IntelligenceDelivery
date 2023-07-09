// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "MapSettings.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMapSettings : public AMappingActor_Base
{
	GENERATED_BODY()

public:

	AMapSettings(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
//~ End Initialize
	
//~ Begin Settings
public:

	UFUNCTION(Category = "Properties | Settings", BlueprintCallable)
	const TMap<FName, FString>& GetSettings() const { return Settings; }

protected:

	UPROPERTY(Category = "Properties | Settings", EditAnywhere)
	TMap<FName, FString> Settings;
//~ End Settings
};
