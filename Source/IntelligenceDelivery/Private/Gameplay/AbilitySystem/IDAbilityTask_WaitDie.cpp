// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitDie.h"

#include "Gameplay/Characters/PlayableCharacter.h"

UIDAbilityTask_WaitDie* UIDAbilityTask_WaitDie::WaitDie(UGameplayAbility* InOwningAbility, APlayableCharacter* InPlayerCharacter)
{
	UIDAbilityTask_WaitDie* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitDie>(InOwningAbility);

	OutTaskObject->PlayerCharacter = InPlayerCharacter;

	return OutTaskObject;
}

void UIDAbilityTask_WaitDie::Activate()
{
	OnDieScriptDelegate.BindUFunction(this, TEXT("OnDieCallback"));

	PlayerCharacter->OnDieDelegate.Add(OnDieScriptDelegate);

	Super::Activate();
}

void UIDAbilityTask_WaitDie::OnDestroy(bool bAbilityIsEnding)
{
	PlayerCharacter->OnDieDelegate.Remove(OnDieScriptDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitDie::OnDieCallback()
{
	OnDie.Broadcast();

	EndTask();
}
