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
	
	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnArrived;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_AttractForce* CharacterAttractForce(UGameplayAbility* InOwningAbility, class AIDCharacter_Base* InTargetCharacter, FVector InAttractLocation, float InForceScale = 100000.0f, const bool bIgnoreMass = false, const bool bArriveCheck = false, float InArriveTolerance = 1.0f);
	
//~ Begin Initialize
protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask
//~ End Initialize

//~ Begin Tick
	virtual void TickTask(float InDeltaTime) override; // UGameplayTask
//~ End Tick

	FVector AttractLocation;
	float ForceScale;
	bool bIgnoreMass;

	bool bArriveCheck;
	float ArriveTolerance;

	UPROPERTY()
	TObjectPtr<class AIDCharacter_Base> TargetCharacter;
};
