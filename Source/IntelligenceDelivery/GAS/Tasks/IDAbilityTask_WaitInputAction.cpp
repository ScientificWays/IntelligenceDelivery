// Scientific Ways

#include "GAS/Tasks/IDAbilityTask_WaitInputAction.h"

UIDAbilityTask_WaitInputAction* UIDAbilityTask_WaitInputAction::IDWaitInputAction(UGameplayAbility* InOwningAbility, AIDCharacter_Base* InCharacter, UInputAction* InAction)
{
	UIDAbilityTask_WaitInputAction* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitInputAction>(InOwningAbility);

	//OutTaskObject->CheckComponent = InCheckComponent;

	//OutTaskObject->HitClassFilter = InHitClassFilter;

	return OutTaskObject;
}

void UIDAbilityTask_WaitInputAction::Activate()
{
	//ACharacter* Character = Cast<ACharacter>(AbilitySystemComponent->GetAvatarActor());

	//check(Character);

	//HitDelegate.BindUFunction(this, TEXT("OnHitCallback"));

	//Character->GetCapsuleComponent()->OnComponentHit.Add(HitDelegate);

	Super::Activate();
}

void UIDAbilityTask_WaitInputAction::OnDestroy(bool bAbilityIsEnding)
{
	//CheckComponent->OnComponentHit.Remove(HitDelegate);

	Super::OnDestroy(bAbilityIsEnding);
}

/*void UIDAbilityTask_WaitInputAction::OnHitCallback(UPrimitiveComponent* InHitComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, FVector InNormalImpulse, const FHitResult& InHit)
{
	if (HitClassFilter == nullptr || InOtherActor->IsA(HitClassFilter))
	{
		OnHit.Broadcast(InOtherActor);

		EndTask();
	}
}*/
