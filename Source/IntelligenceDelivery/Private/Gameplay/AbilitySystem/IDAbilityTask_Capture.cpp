// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_Capture.h"

#include "Gameplay/Characters/PlayableCharacter.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

UIDAbilityTask_Capture* UIDAbilityTask_Capture::TryCapture(UGameplayAbility* InOwningAbility, APlayableCharacter* InCapturingPlayerCharacter, APlayableCharacter* InCapturedPlayerCharacter, const FName& InAttachmentSocket, TSubclassOf<UGameplayEffect> InCheckCaptureEffect, float InCapturePriority, bool bInNotIncappedOnly)
{
	UIDAbilityTask_Capture* OutTaskObject = NewAbilityTask<UIDAbilityTask_Capture>(InOwningAbility);

	OutTaskObject->CapturingPlayerCharacter = InCapturingPlayerCharacter;

	OutTaskObject->CapturedPlayerCharacter = InCapturedPlayerCharacter;

	OutTaskObject->AttachmentSocket = InAttachmentSocket;

	OutTaskObject->CheckCaptureEffect = InCheckCaptureEffect; 

	OutTaskObject->CapturePriority = InCapturePriority;

	OutTaskObject->bNotIncappedOnly = bInNotIncappedOnly;

	return OutTaskObject;
}

void UIDAbilityTask_Capture::Activate()
{
	check(CapturedPlayerCharacter && CapturingPlayerCharacter);

	FGameplayEffectQuery CaptureEffectQuery;

	CaptureEffectQuery.EffectDefinition = CheckCaptureEffect;

	TArray<FActiveGameplayEffectHandle> CaptureEffects = CapturedPlayerCharacter->GetCharacterASC()->GetActiveEffects(CaptureEffectQuery);

	if (CaptureEffects.Num() > 0)
	{
		check(CaptureEffects.Num() == 1);

		float AppliedCapturePriority = CapturedPlayerCharacter->GetCharacterASC()->GetActiveGameplayEffect(CaptureEffects[0])->Spec.GetLevel();

		if (CapturePriority <= AppliedCapturePriority)
		{
			OnFail.Broadcast();

			EndTask();

			return;
		}
	}
	if (bNotIncappedOnly && CapturedPlayerCharacter->IsIncapped())
	{
		OnFail.Broadcast();

		EndTask();

		return;
	}
	CapturingPlayerCharacter->GetCharacterASC()->SetLooseGameplayTagCount(FGameplayTag::RequestGameplayTag(FName("State.Capturing")), 1);

	CapturingPlayerCharacter->AttachToActor(CapturedPlayerCharacter, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), AttachmentSocket);

	OnSuccess.Broadcast();

	Super::Activate();
}

void UIDAbilityTask_Capture::OnDestroy(bool bAbilityIsEnding)
{
	CapturingPlayerCharacter->DetachFromActor(FDetachmentTransformRules(EDetachmentRule::KeepWorld, true));

	CapturingPlayerCharacter->GetCharacterASC()->SetLooseGameplayTagCount(FGameplayTag::RequestGameplayTag(FName("State.Capturing")), 0);

	Super::OnDestroy(bAbilityIsEnding);
}
