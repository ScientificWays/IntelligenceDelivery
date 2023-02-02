// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDPlayerCameraManager.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDPlayerCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()
	
public:

	AIDPlayerCameraManager();

//~ Begin Initialize
protected:
	void PostInitializeComponents() override; // AActor
//~ End Initialize

//~ Begin Aim
public:

	UFUNCTION(Category = "Aim", BlueprintCallable)
	void EnableAimModifier(float InAlphaInTime = 1.0f, float InZoomMagnification = 0.0f, float InZoomRoll = 0.0f);
	
	UFUNCTION(Category = "Aim", BlueprintCallable)
	void DisableAimModifier(float InAlphaOutTime = 1.0f);

protected:

	UPROPERTY(transient)
	TObjectPtr<class UIDCameraModifier_Aim> CachedAimModifier;
//~ End Aim

//~ Begin Rotation
public:
	void LimitViewRotation(FRotator& InOutViewRotation);
//~ End Rotation

//~ Begin Shake
public:

	UFUNCTION(Category = "Shake", BlueprintCallable)
	class UCameraModifier_CameraShake* GetCameraShakeModifier() const { return CachedCameraShakeMod; }

	UFUNCTION(Category = "Shake", BlueprintCallable)
	bool HasAnyActiveCameraShake() const;
//~ End Shake
};
