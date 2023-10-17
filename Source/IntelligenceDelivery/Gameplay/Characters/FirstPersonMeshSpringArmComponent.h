// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "FirstPersonMeshSpringArmComponent.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UFirstPersonMeshSpringArmComponent : public USpringArmComponent
{
	GENERATED_BODY()

public:

	UFirstPersonMeshSpringArmComponent();
	
//~ Begin Initialize
protected:
	virtual void OnRegister() override; // UActorComponent
//~ End Initialize

//~ Begin Update
protected:
	virtual void UpdateDesiredArmLocation(bool bDoTrace, bool bDoLocationLag, bool bDoRotationLag, float InDeltaSeconds) override; // USpringArmComponent
//~ End Update

//~ Begin Lag
public:
	virtual void OnAimingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	
	UPROPERTY(Category = "Lag", EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "bEnableCameraLag", ClampMin = "0.0", ClampMax = "1000.0", UIMin = "0.0", UIMax = "1000.0"))
	float AimLagSpeed;

	UPROPERTY(Category = "Lag", EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "bEnableCameraRotationLag", ClampMin = "0.0", ClampMax = "1000.0", UIMin = "0.0", UIMax = "1000.0"))
	float AimRotationLagSpeed;
	
	UPROPERTY(Category = "Lag", EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "bEnableCameraLag", ClampMin = "0.0", UIMin = "0.0"))
	float AimLagMaxDistance;
	
protected:
	float CachedCameraLagSpeed;
	float CachedCameraRotationLagSpeed;
	float CachedCameraLagMaxDistance;
//~ End Lag
};
