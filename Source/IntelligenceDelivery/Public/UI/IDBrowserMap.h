// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDBrowserMap.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDBrowserMap : public AActor
{
	GENERATED_BODY()

public:

	AIDBrowserMap();
		
//~ Begin Editor
protected:
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Components
protected:

	UPROPERTY(Category = Components, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneCaptureComponent2D> SceneCaptureComponent;

	UPROPERTY(Category = Components, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> MapMeshComponent;
//~ End Components

//~ Begin Update
public:

	UFUNCTION(Category = Update, BlueprintCallable, BlueprintCosmetic)
	void ApplyMouseMove(const FVector2D& InValue, const bool bAsDelta);

	UFUNCTION(Category = Update, BlueprintCallable, BlueprintCosmetic)
	void ApplyScale(float InValue, const bool bAsDelta);

protected:
	
	UFUNCTION(Category = Update, BlueprintCallable, BlueprintCosmetic)
	void UpdateCoordinates();

	UFUNCTION(Category = Update, BlueprintCallable, BlueprintCosmetic)
	void UpdateScale();

	UPROPERTY(Category = Update, EditDefaultsOnly, BlueprintReadOnly)
	FVector2D CurrentCoordinates;
	
	UPROPERTY(Category = Update, EditDefaultsOnly, BlueprintReadOnly)
	float CurrentScale;
//~ End Update

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	APlayerController* LocalPlayerController;
//~ End Cached
};
