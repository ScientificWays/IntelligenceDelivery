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

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitInput_Multi* WaitInput_Multi(UGameplayAbility* InOwningAbility, bool bTestAlreadyPressed = false, int32 InPressNum = 2, float InPressMaxDelay = 0.4f);

protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding); // UGameplayTask
	void OnPress();
	void PressReset();

	bool bTestAlreadyPressed;
	int32 CurrentPressNum;
	int32 TargetPressNum;
	float PressMaxDelay;
	FTimerHandle CurrentDelayTimerHandle;
	FDelegateHandle DelegateHandle;
};
