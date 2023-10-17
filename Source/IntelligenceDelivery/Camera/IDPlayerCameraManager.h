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

//~ Begin ViewTarget
public:
	virtual void AssignViewTarget(AActor* InNewTarget, FTViewTarget& InVT, struct FViewTargetTransitionParams InTransitionParams = FViewTargetTransitionParams()) override; // APlayerCameraManager
//~ End ViewTarget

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
	void UpdateViewRotationMode();
	void LimitViewRotation(FRotator& InOutViewRotation);
protected:
	virtual void ProcessViewRotation(float InDeltaSeconds, FRotator& InOutViewRotation, FRotator& InOutDeltaRotation) override; // APlayerCameraManager
	
	UPROPERTY(Category = "Rotation", BlueprintReadWrite, EditAnywhere)
	float IncappedViewPitchMin;

	bool bIncappedView;
	float IncappedViewCachedYaw;

	float CachedViewPitchMin;
	float CachedViewPitchMax;
//~ End Rotation

//~ Begin Shake
public:

	UFUNCTION(Category = "Shake", BlueprintCallable)
	class UCameraModifier_CameraShake* GetCameraShakeModifier() const { return CachedCameraShakeMod; }

	UFUNCTION(Category = "Shake", BlueprintCallable)
	bool HasAnyActiveCameraShake() const;
//~ End Shake
};
