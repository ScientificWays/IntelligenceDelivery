// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitShoot.h"

#include "Gameplay/AbilitySystem/IDASC_Character.h"

UIDAbilityTask_WaitShoot* UIDAbilityTask_WaitShoot::WaitShoot(UGameplayAbility* InOwningAbility, UIDASC_Character* InCharacterASC)
{
	UIDAbilityTask_WaitShoot* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitShoot>(InOwningAbility);

	OutTaskObject->CharacterASC = InCharacterASC;

	return OutTaskObject;
}

void UIDAbilityTask_WaitShoot::Activate()
{
	OnShootScriptDelegate.BindUFunction(this, TEXT("OnShootCallback"));

	CharacterASC->OnShootDelegate.Add(OnShootScriptDelegate);

	Super::Activate();
}

void UIDAbilityTask_WaitShoot::OnDestroy(bool bAbilityIsEnding)
{
	CharacterASC->OnShootDelegate.Remove(OnShootScriptDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitShoot::OnShootCallback()
{
	OnShoot.Broadcast();

	EndTask();
}
