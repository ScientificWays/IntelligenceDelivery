// Scientific Ways

#include "Camera/IDPlayerCameraManager.h"

#include "Camera/IDCameraModifier_Aim.h"

AIDPlayerCameraManager::AIDPlayerCameraManager()
{
	DefaultModifiers.Add(UIDCameraModifier_Aim::StaticClass());

	ViewPitchMax = 85.0f;
}

void AIDPlayerCameraManager::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	CachedAimModifier = Cast<UIDCameraModifier_Aim>(FindCameraModifierByClass(UIDCameraModifier_Aim::StaticClass()));

	check(CachedAimModifier);

	DisableAimModifier();
}

void AIDPlayerCameraManager::EnableAimModifier(float InAlphaInTime, float InZoomMagnification, float InZoomRoll)
{
	check(CachedAimModifier);

	CachedAimModifier->SetAlphaInTime(InAlphaInTime);

	CachedAimModifier->SetAimZoomMagnification(InZoomMagnification);

	CachedAimModifier->SetAimZoomRoll(InZoomRoll);

	CachedAimModifier->EnableModifier();
}

void AIDPlayerCameraManager::DisableAimModifier(float InAlphaOutTime)
{
	check(CachedAimModifier);

	CachedAimModifier->SetAlphaOutTime(InAlphaOutTime);

	CachedAimModifier->DisableModifier();
}

void AIDPlayerCameraManager::LimitViewRotation(FRotator& InOutViewRotation)
{
	LimitViewPitch(InOutViewRotation, ViewPitchMin, ViewPitchMax);
	LimitViewYaw(InOutViewRotation, ViewYawMin, ViewYawMax);
	LimitViewRoll(InOutViewRotation, ViewRollMin, ViewRollMax);
}

//~ Begin Shake
bool AIDPlayerCameraManager::HasAnyActiveCameraShake() const
{
	TArray<FActiveCameraShakeInfo> ActiveCameraShakes;

	CachedCameraShakeMod->GetActiveCameraShakes(ActiveCameraShakes);

	return ActiveCameraShakes.Num() > 0;
}
//~ End Shake
