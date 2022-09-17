// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_AttractForce.h"

UIDAbilityTask_AttractForce::UIDAbilityTask_AttractForce()
{
	bTickingTask = true;
	bSimulatedTask = true;
}

UIDAbilityTask_AttractForce* UIDAbilityTask_AttractForce::EnableAttractForce(UGameplayAbility* InOwningAbility, FVector InAttractLocation, float InForceScale)
{
	UIDAbilityTask_AttractForce* OutTaskObject = NewAbilityTask<UIDAbilityTask_AttractForce>(InOwningAbility);

	OutTaskObject->AttractLocation = InAttractLocation;

	OutTaskObject->ForceScale = InForceScale;

	return OutTaskObject;
}

void UIDAbilityTask_AttractForce::Activate()
{
	OwnerCharacter = Cast<ACharacter>(AbilitySystemComponent->GetAvatarActor());

	check(OwnerCharacter);

	OwnerMovementComponent = OwnerCharacter->GetCharacterMovement();

	Super::Activate();
}

void UIDAbilityTask_AttractForce::OnDestroy(bool bAbilityIsEnding)
{
	

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_AttractForce::TickTask(float InDeltaTime)
{
	FVector FinalAddForce = AttractLocation - OwnerCharacter->GetActorLocation();

	FinalAddForce.Normalize();

	FinalAddForce *= ForceScale;

	OwnerMovementComponent->AddForce(FinalAddForce);
}
