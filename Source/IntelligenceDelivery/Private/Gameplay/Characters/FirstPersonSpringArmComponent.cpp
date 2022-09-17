// Scientific Ways

#include "Gameplay/Characters/FirstPersonSpringArmComponent.h"

UFirstPersonSpringArmComponent::UFirstPersonSpringArmComponent()
{
	
}

//~ Begin Initialize
void UFirstPersonSpringArmComponent::OnRegister() // UActorComponent
{
	Super::OnRegister();

	CachedCameraLagSpeed = CameraLagSpeed;

	CachedCameraRotationLagSpeed = CameraRotationLagSpeed;

	CachedCameraLagMaxDistance = CameraLagMaxDistance;
}
//~ End Initialize

//~ Begin Update
void UFirstPersonSpringArmComponent::UpdateDesiredArmLocation(bool bDoTrace, bool bDoLocationLag, bool bDoRotationLag, float InDeltaTime) // USpringArmComponent
{
	Super::UpdateDesiredArmLocation(bDoTrace, bDoLocationLag, bDoRotationLag, InDeltaTime);


}
//~ End Update

//~ Begin Lag
void UFirstPersonSpringArmComponent::OnAimingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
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
