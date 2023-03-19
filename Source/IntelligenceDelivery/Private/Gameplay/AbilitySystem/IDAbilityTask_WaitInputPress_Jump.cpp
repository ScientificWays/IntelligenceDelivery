// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitInputPress_Jump.h"

#include "Gameplay/Characters/PlayableCharacter.h"

UIDAbilityTask_WaitInputPress_Jump* UIDAbilityTask_WaitInputPress_Jump::WaitInputPress_Jump(UGameplayAbility* InOwningAbility, APlayableCharacter* InOwnerPlayerCharacter, bool bOnce)
{
	UIDAbilityTask_WaitInputPress_Jump* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitInputPress_Jump>(InOwningAbility);

	OutTaskObject->OwnerPlayerCharacter = InOwnerPlayerCharacter;

	OutTaskObject->bOnce = bOnce;

	return OutTaskObject;
}

void UIDAbilityTask_WaitInputPress_Jump::Activate() // UGameplayTask
{
	check(OwnerPlayerCharacter);

	TriggerInputDelegate.BindUFunction(this, TEXT("OnTriggerInputCallback"));

	OwnerPlayerCharacter->OnJumpInputPressedDelegate.Add(TriggerInputDelegate);
	
	Super::Activate();
}

void UIDAbilityTask_WaitInputPress_Jump::OnDestroy(bool bAbilityIsEnding) // UGameplayTask
{
	check(OwnerPlayerCharacter);

	OwnerPlayerCharacter->OnJumpInputPressedDelegate.Remove(TriggerInputDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitInputPress_Jump::OnTriggerInputCallback()
{
	OnTriggerInput.Broadcast();

	if (bOnce)
	{
		EndTask();
	}
}
