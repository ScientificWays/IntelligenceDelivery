// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitInput_Multi.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitInput_Multi : public UAbilityTask
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnMultiPress;
	
	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnExpired;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitInput_Multi* WaitInput_Multi(UGameplayAbility* InOwningAbility, bool bTestAlreadyPressed = false, int32 InPressNum = 2, float InPressMaxDelay = 0.4f, float InExpireTime = -1.0f);

protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding); // UGameplayTask
	void PressCallback();
	void PressReset();
	void ExpireCallback();

	bool bTestAlreadyPressed;

	int32 CurrentPressNum;
	int32 TargetPressNum;

	float PressMaxDelay;
	float ExpireTime;

	FTimerHandle CurrentDelayTimerHandle;
	FTimerHandle ExpireTimerHandle;
	FDelegateHandle DelegateHandle;
};
