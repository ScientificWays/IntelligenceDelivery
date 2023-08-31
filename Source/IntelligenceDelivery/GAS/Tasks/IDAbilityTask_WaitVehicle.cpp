// Scientific Ways

#include "GAS/Tasks/IDAbilityTask_WaitVehicle.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

UIDAbilityTask_WaitVehicle* UIDAbilityTask_WaitVehicle::WaitVehicleEnter(UGameplayAbility* InOwningAbility, AIDCharacter_Base* InCharacter, const bool bCheckOnActivate)
{
	UIDAbilityTask_WaitVehicle* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitVehicle>(InOwningAbility);

	OutTaskObject->bWaitEnter = true;
	OutTaskObject->bCheckOnActivate = bCheckOnActivate;
	OutTaskObject->Character = InCharacter;

	return OutTaskObject;
}

UIDAbilityTask_WaitVehicle* UIDAbilityTask_WaitVehicle::WaitVehicleLeave(UGameplayAbility* InOwningAbility, AIDCharacter_Base* InCharacter, const bool bCheckOnActivate)
{
	UIDAbilityTask_WaitVehicle* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitVehicle>(InOwningAbility);

	OutTaskObject->bWaitEnter = false;
	OutTaskObject->bCheckOnActivate = bCheckOnActivate;
	OutTaskObject->Character = InCharacter;

	return OutTaskObject;
}

//~ Begin Initialize
void UIDAbilityTask_WaitVehicle::Activate() // UGameplayTask
{
	if (Character)
	{
		Character->OnActiveVehicleChangedDelegate.AddDynamic(this, &UIDAbilityTask_WaitVehicle::OnVehicleChangedCallback);
		Super::Activate();

		if (bCheckOnActivate)
		{
			OnVehicleChangedCallback();
		}
	}
	else
	{
		EndTask();
	}
}

void UIDAbilityTask_WaitVehicle::OnDestroy(bool bAbilityIsEnding) // UGameplayTask
{
	if (Character)
	{
		Character->OnActiveVehicleChangedDelegate.RemoveDynamic(this, &UIDAbilityTask_WaitVehicle::OnVehicleChangedCallback);
	}
	Super::OnDestroy(bAbilityIsEnding);
}
//~ End Initialize

void UIDAbilityTask_WaitVehicle::OnVehicleChangedCallback()
{
	if (Character == nullptr)
	{
		EndTask();
		return;
	}
	if (bWaitEnter == (bool)Character->GetActiveVehicle())
	{
		OnTrigger.Broadcast();

		EndTask();
		return;
	}
}
