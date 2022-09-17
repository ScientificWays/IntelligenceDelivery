// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_AttractForce.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_AttractForce : public UAbilityTask
{
	GENERATED_BODY()

	UIDAbilityTask_AttractForce();

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_AttractForce* EnableAttractForce(UGameplayAbility* InOwningAbility, FVector InAttractLocation, float InForceScale);

protected:

	//~ Begin UGameplayTask Interface
	virtual void Activate() override;
	virtual void OnDestroy(bool bAbilityIsEnding) override;
	virtual void TickTask(float InDeltaTime) override;
	//~ End UGameplayTask Interface

	FVector AttractLocation;

	float ForceScale;

	ACharacter* OwnerCharacter;

	UCharacterMovementComponent* OwnerMovementComponent;
};
