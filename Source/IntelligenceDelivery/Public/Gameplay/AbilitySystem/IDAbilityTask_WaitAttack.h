// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitAttack.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FIDWaitAttackSignature, AActor*, InAttackerActor);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitAttack : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable)
	FIDWaitAttackSignature OnAttacked;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitAttack* WaitAttack(UGameplayAbility* InOwningAbility, class UIDASC_Character* InCharacterASC, const bool bWaitDamage = true, const bool bWaitStumble = true, const bool bOnce = true);

protected:

	//~ Begin UGameplayTask Interface
	virtual void Activate() override;
	virtual void OnDestroy(bool bAbilityIsEnding) override;
	//~ End UGameplayTask Interface

	UFUNCTION()
	void OnAttackedCallback();

	FScriptDelegate OnAttackedScriptDelegate;

	class UIDASC_Character* CharacterASC;
	bool bWaitDamage;
	bool bWaitStumble;
	bool bOnce;
};
