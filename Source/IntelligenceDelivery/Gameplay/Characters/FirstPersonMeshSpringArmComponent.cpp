// Scientific Ways

#include "Gameplay/Characters/FirstPersonMeshSpringArmComponent.h"

UFirstPersonMeshSpringArmComponent::UFirstPersonMeshSpringArmComponent()
{
	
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
