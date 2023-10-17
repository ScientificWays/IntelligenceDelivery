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
	
	UPROPERTY(BlueprintAssignable, meta = (DisplayName = "On Arrived"))
	FGenericGameplayTaskDelegate OnArrivedExec;

	UPROPERTY(BlueprintAssignable, meta = (DisplayName = "On Time Out"))
	FGenericGameplayTaskDelegate OnTimeOutExec;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_AttractForce* CharacterAttractForce(UGameplayAbility* InOwningAbility, class AIDCharacter_Base* InTargetCharacter, FVector InAttractLocation, float InForceScale = 100000.0f, const bool bIgnoreMass = false, const bool bArriveCheck = false, float InArriveTolerance = 1.0f, float InTimeOut = -1.0f);
	
//~ Begin Initialize
protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask
//~ End Initialize

//~ Begin Tick
protected:
	virtual void TickTask(float InDeltaSeconds) override; // UGameplayTask
//~ End Tick

//~ Begin TimeOut
protected:
	void OnTimeOut();
//~ End TimeOut

	FVector AttractLocation;
	float ForceScale;
	bool bIgnoreMass;

	bool bArriveCheck;
	float ArriveTolerance;

	FTimerHandle TimeOutTimerHandle;
	float TimeOut;

	UPROPERTY()
	TObjectPtr<class AIDCharacter_Base> TargetCharacter;
};
