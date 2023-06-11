// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitInput.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitInput : public UAbilityTask
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnTrigger;
	
	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnExpire;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitInput* WaitInputPressByInputID(UGameplayAbility* InOwningAbility, EIDAbilityInputID InInputID, float InExpireTime = -1.0f, const bool bCheckAlreadyPressed = false);
	
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitInput* WaitInputPressByInputID_Multi(UGameplayAbility* InOwningAbility, EIDAbilityInputID InInputID, int32 InPressNum = 1, float InPressMaxDelay = 0.4f, float InExpireTime = -1.0f, const bool bCheckAlreadyPressed = false);
	
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitInput* WaitInputReleaseByInputID(UGameplayAbility* InOwningAbility, EIDAbilityInputID InInputID, float InExpireTime = -1.0f, bool bCheckAlreadyReleased = false);
	
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitInput* WaitInputReleaseByInputID_Multi(UGameplayAbility* InOwningAbility, EIDAbilityInputID InInputID, int32 InReleaseNum = 1, float InReleaseMaxDelay = 0.4f, float InExpireTime = -1.0f, const bool bCheckAlreadyReleased = false);
	
//~ Begin Initialize
protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding); // UGameplayTask
//~ End Initialize
	
//~ Begin Task
protected:

	UFUNCTION()
	void OnInputTriggerCallback(int32 InInputID);

	void PressReset();
	void ExpireCallback();

	bool bWaitMulti;
	bool bWaitRelease;

	int32 InputID;

	int32 CurrentPressNum;
	int32 TargetPressNum;
	float PressMaxDelay;

	float ExpireTime;
	bool bCheckOnActivate;
	bool bReplicateInputDirectly;

	UPROPERTY()
	TObjectPtr<class UIDASC_Base> BaseASC;

	FTimerHandle CallbackAddTimerHandle;
	FTimerHandle CurrentDelayTimerHandle;
	FTimerHandle ExpireTimerHandle;

	FScriptDelegate OnInputTriggerDelegate;
//~ End Task
};
