// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitInput_Multi.h"

UIDAbilityTask_WaitInput_Multi* UIDAbilityTask_WaitInput_Multi::WaitInput_Multi(UGameplayAbility* InOwningAbility, bool bTestAlreadyPressed, int32 InPressNum, float InPressMaxDelay)
{
	UIDAbilityTask_WaitInput_Multi* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitInput_Multi>(InOwningAbility);

	OutTaskObject->bTestAlreadyPressed = bTestAlreadyPressed;

	OutTaskObject->CurrentPressNum = 0;

	OutTaskObject->TargetPressNum = InPressNum;

	OutTaskObject->PressMaxDelay = InPressMaxDelay;

	return OutTaskObject;
}

void UIDAbilityTask_WaitInput_Multi::Activate() // UGameplayTask
{
	FGameplayAbilitySpec* Spec = Ability->GetCurrentAbilitySpec();

	if (bTestAlreadyPressed)
	{
		if (Spec && Spec->InputPressed)
		{
			OnPress();

			if (TaskState == EGameplayTaskState::Finished)
			{
				return;
			}
		}
	}
	DelegateHandle = AbilitySystemComponent->AbilityReplicatedEventDelegate(EAbilityGenericReplicatedEvent::InputPressed, GetAbilitySpecHandle(), GetActivationPredictionKey()).AddUObject(this, &UIDAbilityTask_WaitInput_Multi::OnPress);

	if (IsForRemoteClient())
	{
		if (!AbilitySystemComponent->CallReplicatedEventDelegateIfSet(EAbilityGenericReplicatedEvent::InputPressed, GetAbilitySpecHandle(), GetActivationPredictionKey()))
		{
			SetWaitingOnRemotePlayerData();
		}
	}
}

void UIDAbilityTask_WaitInput_Multi::OnDestroy(bool bAbilityIsEnding) // UGameplayTask
{
	GetWorld()->GetTimerManager().ClearTimer(CurrentDelayTimerHandle);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitInput_Multi::OnPress()
{
	check(TaskState != EGameplayTaskState::Finished);

	GetWorld()->GetTimerManager().ClearTimer(CurrentDelayTimerHandle);

	++CurrentPressNum;

	check(CurrentPressNum <= TargetPressNum);

	if (CurrentPressNum == TargetPressNum)
	{
		OnMultiPress.Broadcast();

		EndTask();
	}
	else
	{
		GetWorld()->GetTimerManager().SetTimer(CurrentDelayTimerHandle, this, &UIDAbilityTask_WaitInput_Multi::PressReset, PressMaxDelay, false);
	}
}

void UIDAbilityTask_WaitInput_Multi::PressReset()
{
	CurrentPressNum = 0;
}
