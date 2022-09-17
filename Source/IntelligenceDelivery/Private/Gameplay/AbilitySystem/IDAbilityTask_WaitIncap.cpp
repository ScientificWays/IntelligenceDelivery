// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitIncap.h"

#include "Gameplay/Characters/PlayableCharacter.h"

UIDAbilityTask_WaitIncap* UIDAbilityTask_WaitIncap::WaitIncap(UGameplayAbility* InOwningAbility, APlayableCharacter* InPlayerCharacter)
{
	UIDAbilityTask_WaitIncap* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitIncap>(InOwningAbility);

	OutTaskObject->PlayerCharacter = InPlayerCharacter;

	return OutTaskObject;
}

void UIDAbilityTask_WaitIncap::Activate()
{
	OnIncapScriptDelegate.BindUFunction(this, TEXT("OnIncapCallback"));

	PlayerCharacter->OnIncappedDelegate.Add(OnIncapScriptDelegate);

	Super::Activate();
}

void UIDAbilityTask_WaitIncap::OnDestroy(bool bAbilityIsEnding)
{
	PlayerCharacter->OnIncappedDelegate.Remove(OnIncapScriptDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitIncap::OnIncapCallback()
{
	OnIncap.Broadcast();

	EndTask();
}
