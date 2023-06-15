// Scientific Ways

#include "GAS/Tasks/IDAbilityTask_WaitDied.h"

#include "GAS/IDASC_Base.h"

//~ Begin Initialize
UIDAbilityTask_WaitDied* UIDAbilityTask_WaitDied::WaitDied(UGameplayAbility* InOwningAbility, UIDASC_Base* InTargetBaseASC)
{
	UIDAbilityTask_WaitDied* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitDied>(InOwningAbility);
	OutTaskObject->TargetBaseASC = InTargetBaseASC;
	return OutTaskObject;
}

void UIDAbilityTask_WaitDied::Activate()
{
	OnDiedScriptDelegate.BindUFunction(this, TEXT("OnDiedCallback"));
	TargetBaseASC->OnDiedDelegate.Add(OnDiedScriptDelegate);
	Super::Activate();
}

void UIDAbilityTask_WaitDied::OnDestroy(bool bAbilityIsEnding)
{
	TargetBaseASC->OnDiedDelegate.Remove(OnDiedScriptDelegate);
	Super::OnDestroy(bAbilityIsEnding);
}
//~ End Initialize

//~ Begin Death
void UIDAbilityTask_WaitDied::OnDiedCallback()
{
	OnDied.Broadcast();
	EndTask();
}
//~ End Death
