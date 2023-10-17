// Scientific Ways

#include "Camera/IDCameraModifier_Aim.h"

UIDCameraModifier_Aim::UIDCameraModifier_Aim()
{
	AlphaInTime = 0.2f;

	AlphaOutTime = 0.2f;
}

//~ Begin Modify
void UIDCameraModifier_Aim::ModifyCamera(float InDeltaSeconds, FVector InViewLocation, FRotator InViewRotation, float InFOV, FVector& OutViewLocation, FRotator& OutViewRotation, float& OutFOV)
{
	InViewRotation.Roll += AimZoomRoll * Alpha;

	OutViewRotation = InViewRotation;

	OutFOV = InFOV - (InFOV / 90.0f) * AimZoomMagnification * Alpha;
}

void UIDCameraModifier_Aim::ModifyPostProcess(float InDeltaSeconds, float& OutPostProcessBlendWeight, FPostProcessSettings& InOutPostProcessSettings)
{
	OutPostProcessBlendWeight = Alpha;

	InOutPostProcessSettings.bOverride_VignetteIntensity = true;

	InOutPostProcessSettings.VignetteIntensity = AimZoomMagnification / 30.0f;
}
//~ End Modify
