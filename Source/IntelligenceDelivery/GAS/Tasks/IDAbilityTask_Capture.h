// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilityTask_Capture.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_Capture : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnSuccess;

	UPROPERTY(BlueprintAssignable)
	FGenericGameplayTaskDelegate OnFail;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_Capture* TryCapture(UGameplayAbility* InOwningAbility, class APlayerCharacter* InCapturingPlayerCharacter, TSubclassOf<UGameplayEffect> InCapturingEffectClass, class APlayerCharacter* InCapturedPlayerCharacter, TSubclassOf<UGameplayEffect> InCapturedEffectClass, const FName& InAttachmentSocket, float InCapturePriority, bool bInNotIncappedOnly);

protected:

	//~ Begin UGameplayTask Interface
	virtual void Activate() override;
	virtual void OnDestroy(bool bAbilityIsEnding) override;
	//~ End UGameplayTask Interface

	UPROPERTY()
	TObjectPtr<class APlayerCharacter> CapturingPlayerCharacter;

	UPROPERTY()
	TSubclassOf<UGameplayEffect> CapturingEffectClass;

	UPROPERTY()
	TObjectPtr<class APlayerCharacter> CapturedPlayerCharacter;

	UPROPERTY()
	TSubclassOf<UGameplayEffect> CapturedEffectClass;

	FName AttachmentSocket;
	float CapturePriority;
	bool bNotIncappedOnly;
	FName CapturingOldCollisionProfileName;

	FActiveGameplayEffectHandle CapturingEffectHandle;
	FActiveGameplayEffectHandle CapturedEffectHandle;
};
