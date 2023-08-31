// Scientific Ways

#include "GAS/Tasks/IDAbilityTask_WaitLadder.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

UIDAbilityTask_WaitLadder* UIDAbilityTask_WaitLadder::WaitLadderEnter(UGameplayAbility* InOwningAbility, AIDCharacter_Base* InCharacter, const bool bCheckOnActivate)
{
	UIDAbilityTask_WaitLadder* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitLadder>(InOwningAbility);

	OutTaskObject->bWaitEnter = true;
	OutTaskObject->bCheckOnActivate = bCheckOnActivate;
	OutTaskObject->Character = InCharacter;

	return OutTaskObject;
}

UIDAbilityTask_WaitLadder* UIDAbilityTask_WaitLadder::WaitLadderLeave(UGameplayAbility* InOwningAbility, AIDCharacter_Base* InCharacter, const bool bCheckOnActivate)
{
	UIDAbilityTask_WaitLadder* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitLadder>(InOwningAbility);

	OutTaskObject->bWaitEnter = false;
	OutTaskObject->bCheckOnActivate = bCheckOnActivate;
	OutTaskObject->Character = InCharacter;

	return OutTaskObject;
}

//~ Begin Initialize
void UIDAbilityTask_WaitLadder::Activate() // UGameplayTask
{
	if (Character)
	{
		Character->OnActiveLadderChangedDelegate.AddDynamic(this, &UIDAbilityTask_WaitLadder::OnLadderChangedCallback);
		Super::Activate();

		if (bCheckOnActivate)
		{
			OnLadderChangedCallback();
		}
	}
	else
	{
		EndTask();
	}
}

void UIDAbilityTask_WaitLadder::OnDestroy(bool bAbilityIsEnding) // UGameplayTask
{
	if (Character)
	{
		Character->OnActiveLadderChangedDelegate.RemoveDynamic(this, &UIDAbilityTask_WaitLadder::OnLadderChangedCallback);
	}
	Super::OnDestroy(bAbilityIsEnding);
}
//~ End Initialize

void UIDAbilityTask_WaitLadder::OnLadderChangedCallback()
{
	if (Character == nullptr)
	{
		EndTask();
		return;
	}
	if (bWaitEnter == (bool)Character->GetActiveLadder())
	{
		OnTrigger.Broadcast();

		EndTask();
		return;
	}
}
