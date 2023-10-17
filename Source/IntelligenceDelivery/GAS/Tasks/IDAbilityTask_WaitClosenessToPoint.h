// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitClosenessToPoint.generated.h"

UENUM()
enum class ECheckedDistanceType
{
	None,
	ByDistance,
	ByWorldAxises,
	ByRelativeAxises
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitClosenessToPoint : public UAbilityTask
{
	GENERATED_BODY()

public:

	UIDAbilityTask_WaitClosenessToPoint();

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitClosenessToPoint* WaitClosenessToPointByDistance(UGameplayAbility* InOwningAbility, FVector InPoint, float InMaxDistanceToStopWait);

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitClosenessToPoint* WaitClosenessToPointByWorldAxises(UGameplayAbility* InOwningAbility, FVector InPoint, float InMaxDeltaX, float InMaxDeltaY, float InMaxDeltaZ);

	// @param bUseRelativeAxises when true, function uses CapsuleComponentForwardVector for DeltaX, RightVector for DeltaY, UpVector for DeltaZ
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitClosenessToPoint* WaitClosenessToPointByRelativeAxises(UGameplayAbility* InOwningAbility, FVector InPoint, float InMaxDeltaX, float InMaxDeltaY, float InMaxDeltaZ);
	
	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnPointQuiteClose;

protected:

	//~ Begin UGameplayTask Interface
	virtual void Activate() override;
	virtual void OnDestroy(bool bAbilityIsEnding) override;
	virtual void TickTask(float InDeltaSeconds) override;
	//~ End UGameplayTask Interface

	UFUNCTION()
	void OnPointQuiteCloseCallback();

	UPROPERTY()
	ECheckedDistanceType CheckedDistanceType;

	UPROPERTY()
	ACharacter* OwnerCharacter;

	UPROPERTY()
	FVector PointLocation;

	UPROPERTY()
	float MaxDistanceToStopWait;

	UPROPERTY()
	bool bUseRelativeAxises;

	UPROPERTY()
	float MaxDeltaX;

	UPROPERTY()
	float MaxDeltaY; 

	UPROPERTY()
	float MaxDeltaZ;
};
