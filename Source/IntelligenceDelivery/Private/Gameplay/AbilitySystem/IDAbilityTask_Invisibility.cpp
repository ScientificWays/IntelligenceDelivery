// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_Invisibility.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

UIDAbilityTask_Invisibility* UIDAbilityTask_Invisibility::ActivateInvisibility(UGameplayAbility* InOwningAbility, float InDuration)
{
	UIDAbilityTask_Invisibility* OutTaskObject = NewAbilityTask<UIDAbilityTask_Invisibility>(InOwningAbility);

	OutTaskObject->Duration = InDuration;

	return OutTaskObject;
}

void UIDAbilityTask_Invisibility::Activate()
{
	UWorld* World = GetWorld();

	World->GetTimerManager().SetTimer(ExpireHandle, this, &UIDAbilityTask_Invisibility::OnExpireCallback, Duration);

	AIDCharacter_Base* Character = Cast<AIDCharacter_Base>(AbilitySystemComponent->GetAvatarActor());

	check(Character);

	USkeletalMeshComponent* CharacterMesh = Character->GetMesh();

	CharacterMesh->SetVisibility(false, true);
	
	Super::Activate();
}

void UIDAbilityTask_Invisibility::OnDestroy(bool bAbilityIsEnding)
{
	UWorld* World = GetWorld();

	World->GetTimerManager().ClearTimer(ExpireHandle);

	AIDCharacter_Base* Character = Cast<AIDCharacter_Base>(AbilitySystemComponent->GetAvatarActor());

	check(Character);

	USkeletalMeshComponent* CharacterMesh = Character->GetMesh();

	CharacterMesh->SetVisibility(true, true);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_Invisibility::OnExpireCallback()
{
	OnExpire.Broadcast();

	EndTask();
}
