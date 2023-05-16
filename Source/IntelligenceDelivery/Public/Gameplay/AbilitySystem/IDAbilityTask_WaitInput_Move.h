// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitInput_Move.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitInput_Move : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(Category = "Callbacks", BlueprintAssignable)
	FGenericGameplayTaskDelegate OnTriggerInput;
	
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitInput_Move* WaitInput_Move(UGameplayAbility* InOwningAbility, class APlayableCharacter* InOwnerPlayerCharacter, bool bTriggerOnForward = true, bool bTriggerOnBackward = true, bool bTriggerOnRight = true, bool bTriggerOnLeft = true, bool bOnce = true);

//~ Begin Initialize
protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask
//~ End Initialize

//~ Begin Task
protected:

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
//~ End Task
};
