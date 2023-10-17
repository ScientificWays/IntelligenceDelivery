// Scientific Ways

#include "Camera/IDPlayerCameraManager.h"

#include "Camera/IDCameraModifier_Aim.h"

#include "Gameplay/Characters/PlayerCharacter.h"
#include "Gameplay/Characters/ThirdPersonMeshPivotComponent.h"

AIDPlayerCameraManager::AIDPlayerCameraManager()
{
	DefaultModifiers.Add(UIDCameraModifier_Aim::StaticClass());

	ViewPitchMax = 85.0f;
	IncappedViewPitchMin = -15.0f;
}

//~ Begin Initialize
void AIDPlayerCameraManager::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	CachedViewPitchMin = ViewPitchMin;
	CachedViewPitchMax = ViewPitchMax;

	CachedAimModifier = Cast<UIDCameraModifier_Aim>(FindCameraModifierByClass(UIDCameraModifier_Aim::StaticClass()));
	check(CachedAimModifier);

	DisableAimModifier();
}
//~ End Initialize

//~ Begin ViewTarget
void AIDPlayerCameraManager::AssignViewTarget(AActor* InNewTarget, FTViewTarget& InVT, struct FViewTargetTransitionParams InTransitionParams) // APlayerCameraManager
{
	Super::AssignViewTarget(InNewTarget, InVT, InTransitionParams);

	UpdateViewRotationMode();
}
//~ End ViewTarget

//~ Begin Aim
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

void AIDPlayerCameraManager::UpdateViewRotationMode()
{
	FRotator ControlRotation = PCOwner->GetControlRotation();
	ControlRotation.Roll = 0.0f;

	PCOwner->SetControlRotation(ControlRotation);

	if (APlayerCharacter* TargetPlayerCharacter = Cast<APlayerCharacter>(GetViewTarget()))
	{
		bIncappedView = TargetPlayerCharacter->IsIncapped();

		if (bIncappedView)
		{
			ViewPitchMin = IncappedViewPitchMin;
			IncappedViewCachedYaw = TargetPlayerCharacter->GetThirdPersonMeshPivot()->GetComponentRotation().Yaw;
		}
		else
		{
			ViewPitchMin = CachedViewPitchMin;
		}
	}
	else
	{
		ViewPitchMin = CachedViewPitchMin;
		bIncappedView = false;
	}
}
//~ End Aim

//~ Begin Rotation
void AIDPlayerCameraManager::LimitViewRotation(FRotator& InOutViewRotation)
{
	LimitViewPitch(InOutViewRotation, ViewPitchMin, ViewPitchMax);
	LimitViewYaw(InOutViewRotation, ViewYawMin, ViewYawMax);
	LimitViewRoll(InOutViewRotation, ViewRollMin, ViewRollMax);
}

void AIDPlayerCameraManager::ProcessViewRotation(float InDeltaSeconds, FRotator& InOutViewRotation, FRotator& InOutDeltaRotation)
{
	Super::ProcessViewRotation(InDeltaSeconds, InOutViewRotation, InOutDeltaRotation);

	if (bIncappedView)
	{
		InOutViewRotation.Roll = InOutViewRotation.Yaw - IncappedViewCachedYaw;
	}
}
//~ End Rotation

//~ Begin Shake
bool AIDPlayerCameraManager::HasAnyActiveCameraShake() const
{
	TArray<FActiveCameraShakeInfo> ActiveCameraShakes;
	CachedCameraShakeMod->GetActiveCameraShakes(ActiveCameraShakes);
	return ActiveCameraShakes.Num() > 0;
}
//~ End Shake
