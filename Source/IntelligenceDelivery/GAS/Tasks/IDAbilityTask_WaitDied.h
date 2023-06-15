// Scientific Ways

#pragma once

#include "Intelligencedelivery.h"

#include "IDAbilityTask_WaitDied.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitDied : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnDied;
	
//~ Begin Initialize
public:

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitDied* WaitDied(UGameplayAbility* InOwningAbility, class UIDASC_Base* InTargetBaseASC);

protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask
//~ End Initialize

//~ Begin Death
protected:

	UFUNCTION()
	void OnDiedCallback();

	UPROPERTY()
	TObjectPtr<class UIDASC_Base> TargetBaseASC;

	FScriptDelegate OnDiedScriptDelegate;
//~ End Death
};
