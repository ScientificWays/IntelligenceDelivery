// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitInputPress_Move.h"

#include "Gameplay/Characters/PlayableCharacter.h"

UIDAbilityTask_WaitInputPress_Move* UIDAbilityTask_WaitInputPress_Move::WaitInputPress_Move(UGameplayAbility* InOwningAbility, APlayableCharacter* InOwnerPlayerCharacter, bool bTriggerOnForward, bool bTriggerOnBackward, bool bTriggerOnRight, bool bTriggerOnLeft, bool bOnce)
{
	UIDAbilityTask_WaitInputPress_Move* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitInputPress_Move>(InOwningAbility);

	OutTaskObject->OwnerPlayerCharacter = InOwnerPlayerCharacter;

	OutTaskObject->bTriggerOnForward = bTriggerOnForward;
	OutTaskObject->bTriggerOnBackward = bTriggerOnBackward;
	OutTaskObject->bTriggerOnRight = bTriggerOnRight;
	OutTaskObject->bTriggerOnLeft = bTriggerOnLeft;
	OutTaskObject->bOnce = bOnce;

	return OutTaskObject;
}

void UIDAbilityTask_WaitInputPress_Move::Activate() // UGameplayTask
{
	check(OwnerPlayerCharacter);

	TriggerInputDelegate.BindUFunction(this, TEXT("OnTriggerInputCallback"));

	if (bTriggerOnForward)
	{
		OwnerPlayerCharacter->OnForwardInputPressedDelegate.Add(TriggerInputDelegate);
	}
	if (bTriggerOnBackward)
	{
		OwnerPlayerCharacter->OnBackwardInputPressedDelegate.Add(TriggerInputDelegate);
	}
	if (bTriggerOnRight)
	{
		OwnerPlayerCharacter->OnRightInputPressedDelegate.Add(TriggerInputDelegate);
	}
	if (bTriggerOnLeft)
	{
		OwnerPlayerCharacter->OnLeftInputPressedDelegate.Add(TriggerInputDelegate);
	}
	Super::Activate();
}

void UIDAbilityTask_WaitInputPress_Move::OnDestroy(bool bAbilityIsEnding) // UGameplayTask
{
	check(OwnerPlayerCharacter);

	if (bTriggerOnForward)
	{
		OwnerPlayerCharacter->OnForwardInputPressedDelegate.Remove(TriggerInputDelegate);
	}
	if (bTriggerOnBackward)
	{
		OwnerPlayerCharacter->OnBackwardInputPressedDelegate.Remove(TriggerInputDelegate);
	}
	if (bTriggerOnRight)
	{
		OwnerPlayerCharacter->OnRightInputPressedDelegate.Remove(TriggerInputDelegate);
	}
	if (bTriggerOnLeft)
	{
		OwnerPlayerCharacter->OnLeftInputPressedDelegate.Remove(TriggerInputDelegate);
	}
	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitInputPress_Move::OnTriggerInputCallback()
{
	OnTriggerInput.Broadcast();

	if (bOnce)
	{
		EndTask();
	}
}
