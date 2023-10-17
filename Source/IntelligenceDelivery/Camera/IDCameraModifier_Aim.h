// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDCameraModifier_Aim.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDCameraModifier_Aim : public UCameraModifier
{
	GENERATED_BODY()

public:

	UIDCameraModifier_Aim();

//~ Begin Alpha
public:

	UFUNCTION(Category = Alpha, BlueprintCallable)
	void SetAlphaInTime(float InValue) { AlphaInTime = InValue; }
	
	UFUNCTION(Category = Alpha, BlueprintCallable)
	void SetAlphaOutTime(float InValue) { AlphaOutTime = InValue; }
//~ End Alpha

//~ Begin Modify
protected:
	void ModifyCamera(float InDeltaSeconds, FVector InViewLocation, FRotator InViewRotation, float InFOV, FVector& OutViewLocation, FRotator& OutViewRotation, float& OutFOV) override;
	void ModifyPostProcess(float InDeltaSeconds, float& OutPostProcessBlendWeight, FPostProcessSettings& InOutPostProcessSettings) override;
//~ End Modify

//~ Begin Aim
public:

	UFUNCTION(Category = "Aim", BlueprintCallable)
	void SetAimZoomMagnification(float InDistance) { AimZoomMagnification = InDistance; }

	UFUNCTION(Category = "Aim", BlueprintCallable)
	void SetAimZoomRoll(float InRoll) { AimZoomRoll = InRoll; }

protected:

	UPROPERTY(Category = "Aim", BlueprintReadOnly)
	float AimZoomMagnification;

	UPROPERTY(Category = "Aim", BlueprintReadOnly)
	float AimZoomRoll;

	float CachedAimFOV;
//~ End Aim
};
