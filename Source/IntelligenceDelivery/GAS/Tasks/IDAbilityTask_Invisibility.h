// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_Invisibility.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_Invisibility : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnExpire;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_Invisibility* ActivateInvisibility(UGameplayAbility* InOwningAbility, float InDuration);

protected:

	//~ Begin UGameplayTask Interface
	virtual void Activate() override;
	virtual void OnDestroy(bool bAbilityIsEnding) override;
	//~ End UGameplayTask Interface

	UFUNCTION()
	void OnExpireCallback();

	FTimerHandle ExpireHandle;

	float Duration;
};
