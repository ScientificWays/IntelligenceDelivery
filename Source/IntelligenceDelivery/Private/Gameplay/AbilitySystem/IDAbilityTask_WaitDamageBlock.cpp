// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitDamageBlock.h"

#include "Gameplay/AbilitySystem/IDASC_Base.h"

UIDAbilityTask_WaitDamageBlock* UIDAbilityTask_WaitDamageBlock::WaitDamageBlock(UGameplayAbility* InOwningAbility, UIDASC_Base* InTargetASC, TSubclassOf<UDamageType> InDamageTypeClass, const bool bOnce)
{
	UIDAbilityTask_WaitDamageBlock* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitDamageBlock>(InOwningAbility);

	OutTaskObject->TargetASC = InTargetASC;
	OutTaskObject->bOnce = bOnce;
	OutTaskObject->DamageTypeClass = InDamageTypeClass;

	return OutTaskObject;
}

void UIDAbilityTask_WaitDamageBlock::Activate()
{
	OnDamageBlockedScriptDelegate.BindUFunction(this, TEXT("OnDamageBlockedCallback"));

	TargetASC->OnDamageBlocked.Add(OnDamageBlockedScriptDelegate);

	Super::Activate();
}

void UIDAbilityTask_WaitDamageBlock::OnDestroy(bool bAbilityIsEnding)
{
	TargetASC->OnDamageBlocked.Remove(OnDamageBlockedScriptDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitDamageBlock::OnDamageBlockedCallback(float InDamage, TSubclassOf<UDamageType> InDamageTypeClass, AController* InInstigator, AActor* InSource)
{
	if (InDamageTypeClass->IsChildOf(DamageTypeClass))
	{
		OnDamageBlocked.Broadcast();

		if (bOnce)
		{
			EndTask();
		}
	}
}
