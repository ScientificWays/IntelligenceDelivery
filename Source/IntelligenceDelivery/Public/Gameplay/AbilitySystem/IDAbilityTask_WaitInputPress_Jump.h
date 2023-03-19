// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitInputPress_Jump.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitInputPress_Jump : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(Category = "Callbacks", BlueprintAssignable)
	FGenericGameplayTaskDelegate OnTriggerInput;
	
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitInputPress_Jump* WaitInputPress_Jump(UGameplayAbility* InOwningAbility, class APlayableCharacter* InOwnerPlayerCharacter, bool bOnce = true);

protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask

	UPROPERTY()
	TObjectPtr<class APlayableCharacter> OwnerPlayerCharacter;

	bool bOnce;

	UFUNCTION()
	void OnTriggerInputCallback();

	FScriptDelegate TriggerInputDelegate;
};
