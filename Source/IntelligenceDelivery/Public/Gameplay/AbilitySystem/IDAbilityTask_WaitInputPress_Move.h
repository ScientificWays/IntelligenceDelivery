// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitInputPress_Move.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitInputPress_Move : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(Category = "Callbacks", BlueprintAssignable)
	FGenericGameplayTaskDelegate OnTriggerInput;
	
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitInputPress_Move* WaitInputPress_Move(UGameplayAbility* InOwningAbility, class APlayableCharacter* InOwnerPlayerCharacter, bool bTriggerOnForward = true, bool bTriggerOnBackward = true, bool bTriggerOnRight = true, bool bTriggerOnLeft = true, bool bOnce = true);

protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask

	UPROPERTY()
	TObjectPtr<class APlayableCharacter> OwnerPlayerCharacter;

	bool bTriggerOnForward;
	bool bTriggerOnBackward;
	bool bTriggerOnRight;
	bool bTriggerOnLeft;
	bool bOnce;

	UFUNCTION()
	void OnTriggerInputCallback();

	FScriptDelegate TriggerInputDelegate;
};
