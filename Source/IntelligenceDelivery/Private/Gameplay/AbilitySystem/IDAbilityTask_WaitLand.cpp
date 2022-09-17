// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitLand.h"

UIDAbilityTask_WaitLand* UIDAbilityTask_WaitLand::WaitLand(UGameplayAbility* InOwningAbility)
{
	UIDAbilityTask_WaitLand* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitLand>(InOwningAbility);

	return OutTaskObject;
}

void UIDAbilityTask_WaitLand::Activate()
{
	ACharacter* Character = Cast<ACharacter>(AbilitySystemComponent->GetAvatarActor());

	check(Character);

	LandedDelegate.BindUFunction(this, TEXT("OnPlayerLandedCallback"));

	Character->LandedDelegate.Add(LandedDelegate);

	Super::Activate();
}

void UIDAbilityTask_WaitLand::OnDestroy(bool bAbilityIsEnding)
{
	ACharacter* Character = Cast<ACharacter>(AbilitySystemComponent->GetAvatarActor());

	check(Character);

	Character->LandedDelegate.Remove(LandedDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitLand::OnPlayerLandedCallback(const FHitResult& InHit)
{
	OnPlayerLanded.Broadcast();

	EndTask();
}
