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
	static UIDAbilityTask_Capture* TryCapture(UGameplayAbility* InOwningAbility, class APlayableCharacter* InCapturingPlayerCharacter, class APlayableCharacter* InCapturedPlayerCharacter, const FName& InAttachmentSocket, TSubclassOf<UGameplayEffect> InCheckCaptureEffect, float InCapturePriority, bool bInNotIncappedOnly);

protected:

	//~ Begin UGameplayTask Interface
	virtual void Activate() override;
	virtual void OnDestroy(bool bAbilityIsEnding) override;
	//~ End UGameplayTask Interface

	class APlayableCharacter* CapturingPlayerCharacter;

	class APlayableCharacter* CapturedPlayerCharacter;

	FName AttachmentSocket;

	TSubclassOf<UGameplayEffect> CheckCaptureEffect;

	float CapturePriority;

	bool bNotIncappedOnly;

	FName CapturingOldCollisionProfileName;
};
