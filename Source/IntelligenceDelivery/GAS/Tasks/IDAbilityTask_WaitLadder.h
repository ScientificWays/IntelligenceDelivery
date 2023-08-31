// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitLadder.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitLadder : public UAbilityTask
{
	GENERATED_BODY()
		
	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnTrigger;
	
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitLadder* WaitLadderEnter(UGameplayAbility* InOwningAbility, class AIDCharacter_Base* InCharacter, const bool bCheckOnActivate);
	
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitLadder* WaitLadderLeave(UGameplayAbility* InOwningAbility, class AIDCharacter_Base* InCharacter, const bool bCheckOnActivate);
	
//~ Begin Initialize
protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask
//~ End Initialize

//~ Begin Task
protected:
	
	UFUNCTION()
	void OnLadderChangedCallback();

	bool bWaitEnter;
	bool bCheckOnActivate;

	UPROPERTY()
	TObjectPtr<class AIDCharacter_Base> Character;
//~ End Task
};
