// Scientific Ways

#include "Gameplay/Characters/CameraSpringArmComponent.h"

UCameraSpringArmComponent::UCameraSpringArmComponent()
{
	TargetArmLength = 0.0f;
	bDoCollisionTest = true;
	bUsePawnControlRotation = true;

	CurrentRelativeLocationBlendAlpha = 1.0f;

	ThirdPersonViewArmLength = 150.0f;
	ThirdPersonViewTargetCameraOffset = FVector(0.0f, 50.0f, 0.0f);
	ThirdPersonViewBlendTime = 0.25f;
}

//~ Begin Initialize
void UCameraSpringArmComponent::OnRegister() // UActorComponent
{
	Super::OnRegister();

	
}
//~ End Initialize

//~ Begin Update
void UCameraSpringArmComponent::TickComponent(float InDeltaTime, ELevelTick InTickType, FActorComponentTickFunction* InThisTickFunction) // UActorComponent
{
	Super::TickComponent(InDeltaTime, InTickType, InThisTickFunction);
	RelativeLocationBlendTick(InDeltaTime);
	ThirdPersonViewBlendTick(InDeltaTime);
}

void UCameraSpringArmComponent::UpdateDesiredArmLocation(bool bDoTrace, bool bDoLocationLag, bool bDoRotationLag, float InDeltaTime) // USpringArmComponent
{
	Super::UpdateDesiredArmLocation(bDoTrace, bDoLocationLag, bDoRotationLag, InDeltaTime);


}
//~ End Update

//~ Begin Camera
void UCameraSpringArmComponent::SetTargetCameraComponent(UCameraComponent* InComponent)
{
	TargetCameraComponent = InComponent;
}
//~ End Camera

//~ Begin Incap
void UCameraSpringArmComponent::BlendToRelativeLocation(FVector InLocation, const float InBlendTime, const float InBlendEaseOutExp)
{
	InitialRelativeLocation = GetRelativeLocation();
	TargetRelativeLocation = InLocation;
	RelativeLocationBlendTime = InBlendTime;
	RelativeLocationBlendEaseOutExp = InBlendEaseOutExp;
	CurrentRelativeLocationBlendAlpha = 0.0f;
}

void UCameraSpringArmComponent::RelativeLocationBlendTick(float InDeltaTime)
{
	if (CurrentRelativeLocationBlendAlpha < 1.0f)
	{
		CurrentRelativeLocationBlendAlpha = FMath::Min(CurrentRelativeLocationBlendAlpha + InDeltaTime / RelativeLocationBlendTime, 1.0f);

		SetRelativeLocation(FMath::InterpEaseOut(InitialRelativeLocation, TargetRelativeLocation, CurrentRelativeLocationBlendAlpha, RelativeLocationBlendEaseOutExp));
	}
}
//~ End Incap

//~ Begin ThirdPersonView
bool UCameraSpringArmComponent::TryEnableThirdPersonView(const bool bBlend)
{
	if (IsThirdPersonViewActive())
	{
		return false;
	}
	bThirdPersonViewActive = true;

	if (!bBlend)
	{
		UpdateThirdPersonViewBlendAlpha(1.0f);
		OnThirdPersonViewFullyEnabledDelegate.Broadcast();
	}
	return true;
}

bool UCameraSpringArmComponent::TryDisableThirdPersonView(const bool bBlend)
{
	if (!IsThirdPersonViewActive())
	{
		return false;
	}
	bThirdPersonViewActive = false;

	if (!bBlend)
	{
		UpdateThirdPersonViewBlendAlpha(0.0f);
		OnThirdPersonViewFullyDisabledDelegate.Broadcast();
	}
	return true;
}

void UCameraSpringArmComponent::ThirdPersonViewBlendTick(float InDeltaTime)
{
	if (IsThirdPersonViewActive() && !IsThirdPersonViewFullyEnabled())
	{
		UpdateThirdPersonViewBlendAlpha(FMath::Min(CurrentThirdPersonViewBlendAlpha + InDeltaTime / ThirdPersonViewBlendTime, 1.0f));

		if (IsThirdPersonViewFullyEnabled())
		{
			OnThirdPersonViewFullyEnabledDelegate.Broadcast();
		}
	}
	else if (!IsThirdPersonViewActive() && !IsThirdPersonViewFullyDisabled())
	{
		UpdateThirdPersonViewBlendAlpha(FMath::Max(CurrentThirdPersonViewBlendAlpha - InDeltaTime / ThirdPersonViewBlendTime, 0.0f));
		
		if (IsThirdPersonViewFullyDisabled())
		{
			OnThirdPersonViewFullyDisabledDelegate.Broadcast();
		}
	}
}

void UCameraSpringArmComponent::UpdateThirdPersonViewBlendAlpha(float InAlpha)
{
	CurrentThirdPersonViewBlendAlpha = InAlpha;

	TargetArmLength = ThirdPersonViewArmLength * CurrentThirdPersonViewBlendAlpha;
	TargetCameraComponent->SetRelativeLocation(ThirdPersonViewTargetCameraOffset * CurrentThirdPersonViewBlendAlpha);
}
//~ End ThirdPersonView
