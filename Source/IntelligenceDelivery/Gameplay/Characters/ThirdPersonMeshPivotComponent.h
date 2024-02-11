// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

#include "ThirdPersonMeshPivotComponent.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UThirdPersonMeshPivotComponent : public USceneComponent
{
	GENERATED_BODY()

public:

	UThirdPersonMeshPivotComponent();
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
protected:
	virtual void OnRegister() override; // UActorComponent
	virtual void BeginPlay() override; // UActorComponent
//~ End Initialize

//~ Begin Update
protected:
	virtual void TickComponent(float InDeltaSeconds, ELevelTick InTickType, FActorComponentTickFunction* InThisTickFunction) override; // UActorComponent
	virtual void TryDisableComponentTick();

	virtual void OnOwnerTransformChanged(USceneComponent* InUpdatedComponent, EUpdateTransformFlags InUpdateTransformFlags, ETeleportType InTeleportType);

	uint8 FramesUntilDisableTick;
	FDelegateHandle OwnerTransformUpdatedHandle;
//~ End Update

//~ Begin Target
public:
	
	UFUNCTION(Category = "Target", BlueprintCallable)
	void SetTargetMeshComponent(USkeletalMeshComponent* InComponent);
	
	UFUNCTION(Category = "Target", BlueprintCallable)
	void SetTargetCMC(UCharacterMovementComponent* InComponent);

protected:

	UPROPERTY(Category = "Target", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> TargetMeshComponent;
	
	UPROPERTY(Category = "Target", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UCharacterMovementComponent> TargetCMC;
//~ End Target

//~ Begin Rotation
public:
	UFUNCTION(Category = "Rotation", BlueprintCallable)
	bool IsUsingDelayedRotation() const { return bDelayedRotation; }

	void SetUsingDelayedRotation(const bool bNewValue);

	UFUNCTION(Category = "Rotation", BlueprintCallable)
	float GetRotationDeltaYaw() const { return RotationDeltaYaw; }
	
	UFUNCTION(Category = "Rotation", BlueprintCallable)
	void IncrementForceUpdateRotationDeltaYawCounter() { ++ForceUpdateRotationDeltaYawCounter; }
	
	UFUNCTION(Category = "Rotation", BlueprintCallable)
	void DecrementForceUpdateRotationDeltaYawCounter() { --ForceUpdateRotationDeltaYawCounter; }
	
	UFUNCTION(Category = "Rotation", BlueprintCallable)
	void IncrementForceDisableRotationCounter() { ++ForceDisableRotationCounter; }
	
	UFUNCTION(Category = "Rotation", BlueprintCallable)
	void DecrementForceDisableRotationCounter() { --ForceDisableRotationCounter; }

protected:
	virtual void RotationTick(float InDeltaSeconds);
	
	UPROPERTY(Category = "Rotation", BlueprintReadOnly, EditDefaultsOnly)
	bool bDelayedRotation;

	UPROPERTY(Category = "Rotation", BlueprintReadOnly, EditDefaultsOnly)
	float DelayedRotationStartAngle;
	
	UPROPERTY(Category = "Rotation", BlueprintReadOnly, EditDefaultsOnly)
	float DelayedRotationStopAngle;
	
	UPROPERTY(Category = "Rotation", BlueprintReadOnly, EditDefaultsOnly)
	float DelayedRotationStartVelocitySquared;

	UPROPERTY(Category = "Rotation", BlueprintReadOnly, EditDefaultsOnly)
	float DelayedRotationSpeed;

	float RotationDeltaYaw;
	bool bRotateToView;
	uint8 ForceUpdateRotationDeltaYawCounter;
	uint8 ForceDisableRotationCounter;
//~ End Rotation
};
