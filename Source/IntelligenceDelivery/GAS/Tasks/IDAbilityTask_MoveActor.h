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
	
	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnArrived;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_MoveActor* MoveActor(UGameplayAbility* InOwningAbility, AActor* InTargetActor, FVector InMoveLocation, float InMoveSpeed = 500.0f, float InArriveTolerance = 1.0f);

protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask
	virtual void TickTask(float InDeltaTime) override; // UGameplayTask

	UPROPERTY()
	TObjectPtr<AActor> TargetActor;

	FVector MoveLocation;
	float MoveSpeed;
	float ArriveTolerance;
};
