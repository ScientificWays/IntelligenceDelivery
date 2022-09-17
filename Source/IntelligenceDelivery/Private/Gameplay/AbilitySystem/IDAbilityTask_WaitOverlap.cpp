// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitOverlap.h"

UIDAbilityTask_WaitOverlap* UIDAbilityTask_WaitOverlap::IDWaitOverlap(UGameplayAbility* InOwningAbility, UPrimitiveComponent* InCheckComponent, UClass* InOverlapClassFilter)
{
	UIDAbilityTask_WaitOverlap* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitOverlap>(InOwningAbility);

	OutTaskObject->CheckComponent = InCheckComponent;

	OutTaskObject->OverlapClassFilter = InOverlapClassFilter;

	return OutTaskObject;
}

void UIDAbilityTask_WaitOverlap::Activate()
{
	ACharacter* Character = Cast<ACharacter>(AbilitySystemComponent->GetAvatarActor());

	check(Character);

	OverlapDelegate.BindUFunction(this, TEXT("OnOverlapCallback"));

	Character->GetCapsuleComponent()->OnComponentBeginOverlap.Add(OverlapDelegate);

	Super::Activate();
}

void UIDAbilityTask_WaitOverlap::OnDestroy(bool bAbilityIsEnding)
{
	CheckComponent->OnComponentBeginOverlap.Remove(OverlapDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitOverlap::OnOverlapCallback(UPrimitiveComponent* InOverlappedComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, int32 InOtherBodyIndex, bool bFromSweep, const FHitResult& InSweepResult)
{
	if (InOtherActor->IsA(OverlapClassFilter))
	{
		OnOverlap.Broadcast(InOtherActor);

		EndTask();
	}
}
