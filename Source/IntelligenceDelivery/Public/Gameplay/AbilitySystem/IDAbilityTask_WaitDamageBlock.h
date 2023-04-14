// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitDamageBlock.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitDamageBlock : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnDamageBlocked;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitDamageBlock* WaitDamageBlock(UGameplayAbility* InOwningAbility, class UIDASC_Base* InTargetASC, TSubclassOf<UDamageType> InDamageTypeClass, const bool bOnce = true);
	
//~ Begin Common
protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask
//~ End Common

	UFUNCTION()
	void OnDamageBlockedCallback(float InDamage, TSubclassOf<UDamageType> InDamageTypeClass, AController* InInstigator, AActor* InSource);

	FScriptDelegate OnDamageBlockedScriptDelegate;

	UPROPERTY()
	TObjectPtr<class UIDASC_Base> TargetASC;
	bool bOnce;
	TSubclassOf<UDamageType> DamageTypeClass;
};
