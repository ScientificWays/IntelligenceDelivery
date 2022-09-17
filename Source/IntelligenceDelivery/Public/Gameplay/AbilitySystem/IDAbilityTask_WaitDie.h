// Scientific Ways

#pragma once

#include "Intelligencedelivery.h"

#include "IDAbilityTask_WaitDie.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitDie : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnDie;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitDie* WaitDie(UGameplayAbility* InOwningAbility, class APlayableCharacter* InPlayerCharacter);

protected:

	//~ Begin UGameplayTask Interface
	virtual void Activate() override;
	virtual void OnDestroy(bool bAbilityIsEnding) override;
	//~ End UGameplayTask Interface

	UFUNCTION()
	void OnDieCallback();

	FScriptDelegate OnDieScriptDelegate;

	class APlayableCharacter* PlayerCharacter;
};
