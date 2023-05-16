// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitInput_Move.h"

#include "Gameplay/Characters/PlayableCharacter.h"

UIDAbilityTask_WaitInput_Move* UIDAbilityTask_WaitInput_Move::WaitInput_Move(UGameplayAbility* InOwningAbility, APlayableCharacter* InOwnerPlayerCharacter, bool bTriggerOnForward, bool bTriggerOnBackward, bool bTriggerOnRight, bool bTriggerOnLeft, bool bOnce)
{
	ThisClass* OutTaskObject = NewAbilityTask<ThisClass>(InOwningAbility);

	OutTaskObject->OwnerPlayerCharacter = InOwnerPlayerCharacter;

	OutTaskObject->bTriggerOnForward = bTriggerOnForward;
	OutTaskObject->bTriggerOnBackward = bTriggerOnBackward;
	OutTaskObject->bTriggerOnRight = bTriggerOnRight;
	OutTaskObject->bTriggerOnLeft = bTriggerOnLeft;

	OutTaskObject->bOnce = bOnce;

	return OutTaskObject;
}

//~ Begin Initialize
void UIDAbilityTask_WaitInput_Move::Activate() // UGameplayTask
{
	check(OwnerPlayerCharacter);

	TriggerInputDelegate.BindUFunction(this, TEXT("OnTriggerInputCallback"));

	if (bTriggerOnForward)
	{
		OwnerPlayerCharacter->OnForwardInputActiveDelegate.Add(TriggerInputDelegate);
	}
	if (bTriggerOnBackward)
	{
		OwnerPlayerCharacter->OnBackwardInputActiveDelegate.Add(TriggerInputDelegate);
	}
	if (bTriggerOnRight)
	{
		OwnerPlayerCharacter->OnRightInputActiveDelegate.Add(TriggerInputDelegate);
	}
	if (bTriggerOnLeft)
	{
		OwnerPlayerCharacter->OnLeftInputActiveDelegate.Add(TriggerInputDelegate);
	}
	Super::Activate();
}

void UIDAbilityTask_WaitInput_Move::OnDestroy(bool bAbilityIsEnding) // UGameplayTask
{
	check(OwnerPlayerCharacter);

	if (bTriggerOnForward)
	{
		OwnerPlayerCharacter->OnForwardInputActiveDelegate.Remove(TriggerInputDelegate);
	}
	if (bTriggerOnBackward)
	{
		OwnerPlayerCharacter->OnBackwardInputActiveDelegate.Remove(TriggerInputDelegate);
	}
	if (bTriggerOnRight)
	{
		OwnerPlayerCharacter->OnRightInputActiveDelegate.Remove(TriggerInputDelegate);
	}
	if (bTriggerOnLeft)
	{
		OwnerPlayerCharacter->OnLeftInputActiveDelegate.Remove(TriggerInputDelegate);
	}
	Super::OnDestroy(bAbilityIsEnding);
}
//~ End Initialize

//~ Begin Task
void UIDAbilityTask_WaitInput_Move::OnTriggerInputCallback()
{
	OnTriggerInput.Broadcast();

	if (bOnce)
	{
		EndTask();
	}
}
//~ End Task
