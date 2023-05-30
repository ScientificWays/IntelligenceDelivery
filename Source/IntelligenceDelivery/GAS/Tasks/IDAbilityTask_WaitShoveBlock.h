// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitShoveBlock.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitShoveBlock : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnShoveBlocked;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitShoveBlock* WaitShoveBlock(UGameplayAbility* InOwningAbility, class UIDASC_Base* InTargetASC, const bool bOnce = true);

//~ Begin Common
protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask
//~ End Common

	UFUNCTION()
	void OnShoveBlockedCallback(float InDuration, TSubclassOf<UGameplayEffect> InStumbleEffect, class UIDASC_Character* InShovingASC);

	FScriptDelegate OnShoveBlockedScriptDelegate;

	UPROPERTY()
	TObjectPtr<class UIDASC_Base> TargetASC;
	bool bOnce;
};
