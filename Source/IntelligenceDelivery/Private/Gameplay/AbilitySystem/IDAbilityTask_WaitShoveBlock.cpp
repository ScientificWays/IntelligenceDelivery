// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitShoveBlock.h"

#include "Gameplay/AbilitySystem/IDASC_Base.h"

UIDAbilityTask_WaitShoveBlock* UIDAbilityTask_WaitShoveBlock::WaitShoveBlock(UGameplayAbility* InOwningAbility, UIDASC_Base* InTargetASC, const bool bOnce)
{
	UIDAbilityTask_WaitShoveBlock* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitShoveBlock>(InOwningAbility);

	OutTaskObject->TargetASC = InTargetASC;
	OutTaskObject->bOnce = bOnce;

	return OutTaskObject;
}

void UIDAbilityTask_WaitShoveBlock::Activate()
{
	OnShoveBlockedScriptDelegate.BindUFunction(this, TEXT("OnShoveBlockedCallback"));

	TargetASC->OnShoveBlocked.Add(OnShoveBlockedScriptDelegate);

	Super::Activate();
}

void UIDAbilityTask_WaitShoveBlock::OnDestroy(bool bAbilityIsEnding)
{
	TargetASC->OnShoveBlocked.Remove(OnShoveBlockedScriptDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitShoveBlock::OnShoveBlockedCallback(float InDuration, TSubclassOf<UGameplayEffect> InStumbleEffect, UIDASC_Character* InShovingASC)
{
	OnShoveBlocked.Broadcast();

	if (bOnce)
	{
		EndTask();
	}
}
