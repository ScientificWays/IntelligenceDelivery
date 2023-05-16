// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_WaitAction.h"

UIDAbilityTask_WaitAction* UIDAbilityTask_WaitAction::IDWaitAction(UGameplayAbility* InOwningAbility, AIDCharacter_Base* InCharacter, UInputAction* InAction)
{
	UIDAbilityTask_WaitAction* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitAction>(InOwningAbility);

	//OutTaskObject->CheckComponent = InCheckComponent;

	//OutTaskObject->HitClassFilter = InHitClassFilter;

	return OutTaskObject;
}

void UIDAbilityTask_WaitAction::Activate()
{
	//ACharacter* Character = Cast<ACharacter>(AbilitySystemComponent->GetAvatarActor());

	//check(Character);

	//HitDelegate.BindUFunction(this, TEXT("OnHitCallback"));

	//Character->GetCapsuleComponent()->OnComponentHit.Add(HitDelegate);

	Super::Activate();
}

void UIDAbilityTask_WaitAction::OnDestroy(bool bAbilityIsEnding)
{
	//CheckComponent->OnComponentHit.Remove(HitDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

/*void UIDAbilityTask_WaitAction::OnHitCallback(UPrimitiveComponent* InHitComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, FVector InNormalImpulse, const FHitResult& InHit)
{
	if (HitClassFilter == nullptr || InOtherActor->IsA(HitClassFilter))
	{
		OnHit.Broadcast(InOtherActor);

		EndTask();
	}
}*/
