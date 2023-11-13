// Scientific Ways

#include "Gameplay/Characters/CameraSpringArmComponent.h"

#include "Gameplay/Characters/PlayerCharacter.h"

UCameraSpringArmComponent::UCameraSpringArmComponent()
{
	TargetArmLength = 0.0f;
	bDoCollisionTest = true;
	bUsePawnControlRotation = false;

	CurrentRelativeLocationBlendAlpha = 1.0f;

	ThirdPersonViewArmLength = 150.0f;
	ThirdPersonViewTargetCameraOffset = FVector(0.0f, 50.0f, 0.0f);
	ThirdPersonViewBlendTime = 0.25f;
}

//~ Begin Initialize
void UCameraSpringArmComponent::OnRegister() // UActorComponent
{
	OwnerPlayerCharacter = Cast<APlayerCharacter>(GetOwner());
	check(OwnerPlayerCharacter);
	Super::OnRegister();
}
//~ End Initialize

//~ Begin Update
void UCameraSpringArmComponent::TickComponent(float InDeltaSeconds, ELevelTick InTickType, FActorComponentTickFunction* InThisTickFunction) // UActorComponent
{
	Super::TickComponent(InDeltaSeconds, InTickType, InThisTickFunction);
	RelativeLocationBlendTick(InDeltaSeconds);
	ThirdPersonViewBlendTick(InDeltaSeconds);
}

FRotator UCameraSpringArmComponent::GetDesiredRotation() const
{
	return OwnerPlayerCharacter->GetCameraSpringArmRotation();
}

void UCameraSpringArmComponent::UpdateDesiredArmLocation(bool bDoTrace, bool bDoLocationLag, bool bDoRotationLag, float InDeltaSeconds) // USpringArmComponent
{
	Super::UpdateDesiredArmLocation(bDoTrace, bDoLocationLag, bDoRotationLag, InDeltaSeconds);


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
	RelativeLocationBlendTime = InBlendTime > 0.0f ? InBlendTime : 0.1f;
	RelativeLocationBlendEaseOutExp = InBlendEaseOutExp;
	CurrentRelativeLocationBlendAlpha = 0.0f;
}

void UCameraSpringArmComponent::RelativeLocationBlendTick(float InDeltaSeconds)
{
	if (CurrentRelativeLocationBlendAlpha < 1.0f)
	{
		CurrentRelativeLocationBlendAlpha = FMath::Min(CurrentRelativeLocationBlendAlpha + InDeltaSeconds / RelativeLocationBlendTime, 1.0f);

		SetRelativeLocation(FMath::InterpEaseOut(InitialRelativeLocation, TargetRelativeLocation, CurrentRelativeLocationBlendAlpha, RelativeLocationBlendEaseOutExp));
	}
}
//~ End Incap

//~ Begin ThirdPersonView
bool UCameraSpringArmComponent::TryEnableThirdPersonView(const bool bBlend)
{
	if (bThirdPersonViewActive)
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
	if (!bThirdPersonViewActive)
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

void UCameraSpringArmComponent::ThirdPersonViewBlendTick(float InDeltaSeconds)
{
	if (bThirdPersonViewActive && !IsThirdPersonViewFullyEnabled())
	{
		UpdateThirdPersonViewBlendAlpha(FMath::Min(CurrentThirdPersonViewBlendAlpha + InDeltaSeconds / ThirdPersonViewBlendTime, 1.0f));

		if (IsThirdPersonViewFullyEnabled())
		{
			OnThirdPersonViewFullyEnabledDelegate.Broadcast();
		}
	}
	else if (!bThirdPersonViewActive && !IsThirdPersonViewFullyDisabled())
	{
		UpdateThirdPersonViewBlendAlpha(FMath::Max(CurrentThirdPersonViewBlendAlpha - InDeltaSeconds / ThirdPersonViewBlendTime, 0.0f));
		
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
