// Scientific Ways

#include "GAS/Tasks/IDAbilityTask_Capture.h"

#include "Gameplay/Characters/PlayerCharacter.h"

#include "GAS/IDASC_Character.h"
#include "GAS/IDGameplayTags.h"

UIDAbilityTask_Capture* UIDAbilityTask_Capture::TryCapture(UGameplayAbility* InOwningAbility, APlayerCharacter* InCapturingPlayerCharacter, TSubclassOf<UGameplayEffect> InCapturingEffectClass, APlayerCharacter* InCapturedPlayerCharacter, TSubclassOf<UGameplayEffect> InCapturedEffectClass, const FName& InAttachmentSocket, float InCapturePriority, bool bCanCaptureIncapped)
{
	UIDAbilityTask_Capture* OutTaskObject = NewAbilityTask<UIDAbilityTask_Capture>(InOwningAbility);
	OutTaskObject->CapturingPlayerCharacter = InCapturingPlayerCharacter;
	OutTaskObject->CapturingEffectClass = InCapturingEffectClass;
	OutTaskObject->CapturedPlayerCharacter = InCapturedPlayerCharacter;
	OutTaskObject->CapturedEffectClass = InCapturedEffectClass;
	OutTaskObject->AttachmentSocket = InAttachmentSocket;
	OutTaskObject->CapturePriority = InCapturePriority;
	OutTaskObject->bCanCaptureIncapped = bCanCaptureIncapped;
	return OutTaskObject;
}

//~ Begin Initialize
void UIDAbilityTask_Capture::Activate() // UGameplayTask
{
	check(CapturedPlayerCharacter && CapturingEffectClass && CapturingPlayerCharacter && CapturedEffectClass);

	FGameplayEffectQuery CapturedEffectQuery;
	CapturedEffectQuery.EffectDefinition = CapturedEffectClass;
	TArray<FActiveGameplayEffectHandle> CapturedEffects = CapturedPlayerCharacter->GetCharacterASC()->GetActiveEffects(CapturedEffectQuery);

	if (CapturedEffects.Num() > 0)
	{
		check(CapturedEffects.Num() == 1);
		float AppliedCapturePriority = CapturedPlayerCharacter->GetCharacterASC()->GetActiveGameplayEffect(CapturedEffects[0])->Spec.GetLevel();

		if (CapturePriority <= AppliedCapturePriority)
		{
			OnFail.Broadcast();
			EndTask();
			return;
		}
	}
	if (!bCanCaptureIncapped && CapturedPlayerCharacter->IsIncapped())
	{
		OnFail.Broadcast();
		EndTask();
		return;
	}
	check(!CapturingEffectHandle.IsValid() && !CapturedEffectHandle.IsValid());
	CapturingEffectHandle = CapturingPlayerCharacter->GetCharacterASC()->TryApplyGameplayEffectByClass(CapturingEffectClass);
	CapturedEffectHandle = CapturedPlayerCharacter->GetCharacterASC()->TryApplyGameplayEffectByClass(CapturedEffectClass);
	CapturingPlayerCharacter->AttachToActor(CapturedPlayerCharacter, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), AttachmentSocket);

	OnSuccess.Broadcast();
	Super::Activate();
}

void UIDAbilityTask_Capture::OnDestroy(bool bAbilityIsEnding) // UGameplayTask
{
	if (CapturingEffectHandle.IsValid())
	{
		CapturingPlayerCharacter->GetCharacterASC()->RemoveActiveGameplayEffect(CapturingEffectHandle);
	}
	if (CapturedEffectHandle.IsValid())
	{
		CapturedPlayerCharacter->GetCharacterASC()->RemoveActiveGameplayEffect(CapturedEffectHandle);
	}
	CapturingPlayerCharacter->DetachFromActor(FDetachmentTransformRules(EDetachmentRule::KeepWorld, true));

	Super::OnDestroy(bAbilityIsEnding);
}
//~ End Initialize
