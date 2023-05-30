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

	UFUNCTION(BlueprintCallable)
	const TMap<FName, FString>& GetSettings() const
	{
		return Settings;
	}

protected:

	//~ Begin AActor Interface
	void PostInitializeComponents() override;
	//~ End AActor Interface

	UPROPERTY(EditInstanceOnly, Category = "Properties")
	TMap<FName, FString> Settings;
};
