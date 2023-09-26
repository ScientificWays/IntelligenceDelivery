// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_WaitInputAction.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FIDWaitInputActionSignature, AActor*, InHitActor);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_WaitInputAction : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable)
	FIDWaitInputActionSignature OnHit;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_WaitInputAction* IDWaitInputAction(UGameplayAbility* InOwningAbility, class AIDCharacter_Base* InCharacter, UInputAction* InAction);

protected:

	//~ Begin UGameplayTask Interface
	virtual void Activate() override;
	virtual void OnDestroy(bool bAbilityIsEnding) override;
	//~ End UGameplayTask Interface

	//UFUNCTION()
	//void OnHitCallback(UPrimitiveComponent* InHitComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, FVector InNormalImpulse, const FHitResult& InHit);
	
	UPROPERTY()
	TObjectPtr<AIDCharacter_Base> Character;

	UPROPERTY()
	TObjectPtr<UInputAction> InputAction;
};
