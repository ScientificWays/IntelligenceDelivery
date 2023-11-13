// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

#include "CameraSpringArmComponent.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UCameraSpringArmComponent : public USpringArmComponent
{
	GENERATED_BODY()

public:

	UCameraSpringArmComponent();
	
//~ Begin Initialize
protected:
	virtual void OnRegister() override; // UActorComponent
//~ End Initialize

//~ Begin Update
protected:
	virtual void TickComponent(float InDeltaSeconds, ELevelTick InTickType, FActorComponentTickFunction* InThisTickFunction) override; // UActorComponent
	virtual FRotator GetDesiredRotation() const override; // USpringArmComponent
	virtual void UpdateDesiredArmLocation(bool bDoTrace, bool bDoLocationLag, bool bDoRotationLag, float InDeltaSeconds) override; // USpringArmComponent
//~ End Update

//~ Begin Camera
public:

	UFUNCTION(Category = "Target", BlueprintCallable)
	void SetTargetCameraComponent(UCameraComponent* InComponent);

protected:

	UPROPERTY()
	TObjectPtr<UCameraComponent> TargetCameraComponent;
//~ End Camera

//~ Begin Incap
public:

	UFUNCTION(Category = "View", BlueprintCallable)
	void BlendToRelativeLocation(FVector InLocation, const float InBlendTime, const float InBlendEaseOutExp = 1.0f);

protected:
	virtual void RelativeLocationBlendTick(float InDeltaSeconds);

	FVector InitialRelativeLocation;
	FVector TargetRelativeLocation;
	float RelativeLocationBlendTime;
	float RelativeLocationBlendEaseOutExp;
	float CurrentRelativeLocationBlendAlpha;
//~ End Incap

//~ Begin ThirdPersonView
public:
	bool TryEnableThirdPersonView(const bool bBlend);
	bool TryDisableThirdPersonView(const bool bBlend);
	
	UFUNCTION(Category = "ThirdPersonView", BlueprintCallable)
	bool IsThirdPersonViewActive() const { return bThirdPersonViewActive; }
	
	UFUNCTION(Category = "ThirdPersonView", BlueprintCallable)
	bool IsThirdPersonViewFullyEnabled() const { return CurrentThirdPersonViewBlendAlpha == 1.0f; }
	
	UFUNCTION(Category = "ThirdPersonView", BlueprintCallable)
	bool IsThirdPersonViewFullyDisabled() const { return CurrentThirdPersonViewBlendAlpha == 0.0f; }

	UPROPERTY(Category = "ThirdPersonView", EditAnywhere, BlueprintReadWrite)
	float ThirdPersonViewArmLength;
	
	UPROPERTY(Category = "ThirdPersonView", EditAnywhere, BlueprintReadWrite)
	FVector ThirdPersonViewTargetCameraOffset;

	UPROPERTY(Category = "ThirdPersonView", EditAnywhere, BlueprintReadWrite)
	float ThirdPersonViewBlendTime;
	
	UPROPERTY(Category = "ThirdPersonView", BlueprintAssignable)
	FDefaultEventSignature OnThirdPersonViewFullyEnabledDelegate;
	
	UPROPERTY(Category = "ThirdPersonView", BlueprintAssignable)
	FDefaultEventSignature OnThirdPersonViewFullyDisabledDelegate;
	
protected:
	virtual void ThirdPersonViewBlendTick(float InDeltaSeconds);
	virtual void UpdateThirdPersonViewBlendAlpha(float InAlpha);
	
	bool bThirdPersonViewActive;
	float CurrentThirdPersonViewBlendAlpha;
//~ End ThirdPersonView

//~ Begin Cached
protected:

	UPROPERTY()
	TObjectPtr<class APlayerCharacter> OwnerPlayerCharacter;
//~ End Cached
};
