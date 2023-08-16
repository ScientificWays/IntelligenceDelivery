// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitVehicle.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitVehicle : public UAbilityTask
{
	GENERATED_BODY()
		
	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnTrigger;
	
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitVehicle* WaitVehicleEnter(UGameplayAbility* InOwningAbility, class AIDCharacter_Base* InCharacter, const bool bCheckOnActivate);
	
	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitVehicle* WaitVehicleLeave(UGameplayAbility* InOwningAbility, class AIDCharacter_Base* InCharacter, const bool bCheckOnActivate);
	
//~ Begin Initialize
protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask
//~ End Initialize

//~ Begin Task
protected:
	
	UFUNCTION()
	void OnVehicleChangedCallback();

	bool bWaitEnter;
	bool bCheckOnActivate;

	UPROPERTY()
	TObjectPtr<class AIDCharacter_Base> Character;
//~ End Task
};
