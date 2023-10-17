// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_MoveActor.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_MoveActor : public UAbilityTask
{
	GENERATED_BODY()

	UIDAbilityTask_MoveActor();
	
	UPROPERTY(BlueprintAssignable, meta = (DisplayName = "On Arrived"))
	FGenericGameplayTaskDelegate OnArrivedExec;
	
	UPROPERTY(BlueprintAssignable, meta = (DisplayName = "On Time Out"))
	FGenericGameplayTaskDelegate OnTimeOutExec;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_MoveActor* MoveActor(UGameplayAbility* InOwningAbility, AActor* InTargetActor, FVector InMoveLocation, float InMoveSpeed = 500.0f, float InArriveTolerance = 1.0f, float InTimeOut = -1.0f);
	
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_MoveActor* MoveActorWithSpeedPerAxis(UGameplayAbility* InOwningAbility, AActor* InTargetActor, FVector InMoveLocation, FVector InMoveSpeedPerAxis = FVector(400.0f), float InArriveTolerance = 1.0f, float InTimeOut = -1.0f);
	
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

	FVector MoveLocation;
	float MoveSpeed;
	FVector MoveSpeedPerAxis;
	bool bUsePerAxisSpeed;
	float ArriveTolerance;

	FTimerHandle TimeOutTimerHandle;
	float TimeOut;

	UPROPERTY()
	TObjectPtr<AActor> TargetActor;
};
