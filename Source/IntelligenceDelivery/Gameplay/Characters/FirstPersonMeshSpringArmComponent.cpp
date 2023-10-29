// Scientific Ways

#include "Gameplay/Characters/FirstPersonMeshSpringArmComponent.h"

UFirstPersonMeshSpringArmComponent::UFirstPersonMeshSpringArmComponent()
{
	TargetArmLength = 0.0f;
	bDoCollisionTest = false;
	bEnableCameraLag = true;
	bEnableCameraRotationLag = true;
	bUseCameraLagSubstepping = false;
	AimLagSpeed = 70.0f;
	AimRotationLagSpeed = 50.0f;
	AimLagMaxDistance = 0.2f;
	CameraLagSpeed = 50.0f;
	CameraRotationLagSpeed = 30.0f;
	CameraLagMaxDistance = 1.0f;
}

//~ Begin Initialize
void UFirstPersonMeshSpringArmComponent::OnRegister() // UActorComponent
{
	Super::OnRegister();

	CachedCameraLagSpeed = CameraLagSpeed;
	CachedCameraRotationLagSpeed = CameraRotationLagSpeed;
	CachedCameraLagMaxDistance = CameraLagMaxDistance;
}
//~ End Initialize

//~ Begin Update
void UFirstPersonMeshSpringArmComponent::UpdateDesiredArmLocation(bool bDoTrace, bool bDoLocationLag, bool bDoRotationLag, float InDeltaSeconds) // USpringArmComponent
{
	Super::UpdateDesiredArmLocation(bDoTrace, bDoLocationLag, bDoRotationLag, InDeltaSeconds);


}
//~ End Update

//~ Begin Lag
void UFirstPersonMeshSpringArmComponent::OnAimingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	if (InNewCount > 0)
	{
		CameraLagSpeed = AimLagSpeed;
		CameraRotationLagSpeed = AimRotationLagSpeed;
		CameraLagMaxDistance = AimLagMaxDistance;
	}
	else
	{
		CameraLagSpeed = CachedCameraLagSpeed;
		CameraRotationLagSpeed = CachedCameraRotationLagSpeed;
		CameraLagMaxDistance = CachedCameraLagMaxDistance;
	}
}
//~ End Lag
