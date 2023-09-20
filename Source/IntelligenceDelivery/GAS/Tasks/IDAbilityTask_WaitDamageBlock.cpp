// Scientific Ways

#include "GAS/Tasks/IDAbilityTask_WaitDamageBlock.h"

#include "GAS/IDASC_Base.h"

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
	TargetASC->OnDamageBlocked.AddDynamic(this, &UIDAbilityTask_WaitDamageBlock::OnDamageBlockedCallback);

	Super::Activate();
}

void UIDAbilityTask_WaitDamageBlock::OnDestroy(bool bAbilityIsEnding)
{
	TargetASC->OnDamageBlocked.RemoveDynamic(this, &UIDAbilityTask_WaitDamageBlock::OnDamageBlockedCallback);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitDamageBlock::OnDamageBlockedCallback(float InDamage, const FReceiveDamageData& InData)
{
	check(InData.DamageTypeClass);

	if (InData.DamageTypeClass->IsChildOf(DamageTypeClass))
	{
		OnDamageBlocked.Broadcast();

		if (bOnce)
		{
			EndTask();
		}
	}
}
