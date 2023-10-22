// Scientific Ways

#include "Camera/IDPlayerCameraManager.h"

#include "Camera/IDCameraModifier_Aim.h"

#include "Gameplay/Characters/PlayerCharacter.h"
#include "Gameplay/Characters/ThirdPersonMeshPivotComponent.h"

const FName AIDPlayerCameraManager::NAME_Default = FName(TEXT("Default"));
const FName AIDPlayerCameraManager::NAME_SpectatingFree = FName(TEXT("SpectatingFree"));
const FName AIDPlayerCameraManager::NAME_SpectatingThirdPerson = FName(TEXT("SpectatingThirdPerson"));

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

void AIDPlayerCameraManager::UpdateViewTarget(FTViewTarget& InOutVT, float InDeltaSeconds) // APlayerCameraManager
{
	// Don't update outgoing viewtarget during an interpolation 
	if ((PendingViewTarget.Target != NULL) && BlendParams.bLockOutgoing && InOutVT.Equal(ViewTarget))
	{
		return;
	}

	// Store previous POV, in case we need it later
	FMinimalViewInfo OrigPOV = InOutVT.POV;

	// Reset the view target POV fully
	static const FMinimalViewInfo DefaultViewInfo;
	InOutVT.POV = DefaultViewInfo;
	InOutVT.POV.FOV = DefaultFOV;
	InOutVT.POV.OrthoWidth = DefaultOrthoWidth;
	InOutVT.POV.AspectRatio = DefaultAspectRatio;
	InOutVT.POV.bConstrainAspectRatio = bDefaultConstrainAspectRatio;
	InOutVT.POV.ProjectionMode = bIsOrthographic ? ECameraProjectionMode::Orthographic : ECameraProjectionMode::Perspective;
	InOutVT.POV.PostProcessBlendWeight = 1.0f;

	bool bDoNotApplyModifiers = false;

	/*if (ACameraActor* CameraActor = Cast<ACameraActor>(InOutVT.Target)) // Viewing through a camera actor
	{
		CameraActor->GetCameraComponent()->GetCameraView(InDeltaSeconds, InOutVT.POV);
	}
	else*/
	{
		if (CameraStyle == NAME_Default)
		{
			UpdateViewTargetInternal(InOutVT, InDeltaSeconds);
		}
		else if (CameraStyle == NAME_SpectatingThirdPerson)
		{
			FVector TargetLocation = InOutVT.Target->GetActorLocation();
			FRotator TargetRotation = PCOwner->GetControlRotation();

			FVector OffsetLocation = TargetLocation + ViewTargetOffset + FRotationMatrix(TargetRotation).TransformVector(FreeCamOffset) - TargetRotation.Vector() * FreeCamDistance;
			FCollisionQueryParams BoxParams(SCENE_QUERY_STAT(FreeCam), false, this);
			BoxParams.AddIgnoredActor(InOutVT.Target);
			FHitResult Result;

			GetWorld()->SweepSingleByChannel(Result, TargetLocation, OffsetLocation, FQuat::Identity, ECC_Camera, FCollisionShape::MakeBox(FVector(12.f)), BoxParams);
			InOutVT.POV.Location = Result.bBlockingHit ? Result.Location : OffsetLocation;
			InOutVT.POV.Rotation = TargetRotation;
		}
		else if (CameraStyle == NAME_SpectatingFree)
		{
			InOutVT.POV.Location = PCOwner->GetFocalLocation();
			InOutVT.POV.Rotation = PCOwner->GetControlRotation();
		}
		else
		{
			UpdateViewTargetInternal(InOutVT, InDeltaSeconds);
		}
	}
	if (!bDoNotApplyModifiers || bAlwaysApplyModifiers)
	{
		ApplyCameraModifiers(InDeltaSeconds, InOutVT.POV); // Apply camera modifiers at the end (view shakes for example)
	}
	SetActorLocationAndRotation(InOutVT.POV.Location, InOutVT.POV.Rotation, false);
	UpdateCameraLensEffects(InOutVT);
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
