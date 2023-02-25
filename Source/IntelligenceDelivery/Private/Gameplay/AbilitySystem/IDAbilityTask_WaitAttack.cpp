// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitAttack.h"

#include "Gameplay/AbilitySystem/IDASC_Character.h"

UIDAbilityTask_WaitAttack* UIDAbilityTask_WaitAttack::WaitAttack(UGameplayAbility* InOwningAbility, UIDASC_Character* InCharacterASC, const bool bWaitDamage, const bool bWaitStumble, const bool bOnce)
{
	UIDAbilityTask_WaitAttack* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitAttack>(InOwningAbility);

	OutTaskObject->CharacterASC = InCharacterASC;
	OutTaskObject->bWaitDamage = bWaitDamage;
	OutTaskObject->bWaitStumble = bWaitStumble;
	OutTaskObject->bOnce = bOnce;

	return OutTaskObject;
}

void UIDAbilityTask_WaitAttack::Activate()
{
	OnAttackedScriptDelegate.BindUFunction(this, TEXT("OnAttackedCallback"));

	CharacterASC->OnShootDelegate.Add(OnAttackedScriptDelegate);

	Super::Activate();
}

void UIDAbilityTask_WaitAttack::OnDestroy(bool bAbilityIsEnding)
{
	CharacterASC->OnShootDelegate.Remove(OnAttackedScriptDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitAttack::OnAttackedCallback()
{
	OnAttacked.Broadcast(nullptr);

	if (bOnce)
	{
		EndTask();
	}
}
