// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitHit.h"

UIDAbilityTask_WaitHit* UIDAbilityTask_WaitHit::IDWaitHit(UGameplayAbility* InOwningAbility, UPrimitiveComponent* InCheckComponent, UClass* InHitClassFilter)
{
	UIDAbilityTask_WaitHit* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitHit>(InOwningAbility);

	OutTaskObject->CheckComponent = InCheckComponent;

	OutTaskObject->HitClassFilter = InHitClassFilter;

	return OutTaskObject;
}

void UIDAbilityTask_WaitHit::Activate()
{
	ACharacter* Character = Cast<ACharacter>(AbilitySystemComponent->GetAvatarActor());

	check(Character);

	HitDelegate.BindUFunction(this, TEXT("OnHitCallback"));

	Character->GetCapsuleComponent()->OnComponentHit.Add(HitDelegate);

	Super::Activate();
}

void UIDAbilityTask_WaitHit::OnDestroy(bool bAbilityIsEnding)
{
	CheckComponent->OnComponentHit.Remove(HitDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitHit::OnHitCallback(UPrimitiveComponent* InHitComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, FVector InNormalImpulse, const FHitResult& InHit)
{
	if (HitClassFilter == nullptr || InOtherActor->IsA(HitClassFilter))
	{
		OnHit.Broadcast(InOtherActor);

		EndTask();
	}
}
