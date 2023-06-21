// Scientific Ways

#include "GAS/Tasks/IDAbilityTask_WaitHit.h"

//~ Begin Initialize
UIDAbilityTask_WaitHit* UIDAbilityTask_WaitHit::IDWaitHit(UGameplayAbility* InOwningAbility, UPrimitiveComponent* InCheckComponent, UClass* InHitClassFilter)
{
	UIDAbilityTask_WaitHit* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitHit>(InOwningAbility);

	OutTaskObject->CheckComponent = InCheckComponent;
	OutTaskObject->HitClassFilter = InHitClassFilter;

	OutTaskObject->bIgnoreMovementBase = false;
	OutTaskObject->CharacterMovementComponent = nullptr;

	return OutTaskObject;
}

UIDAbilityTask_WaitHit* UIDAbilityTask_WaitHit::IDWaitHit_IgnoreGround(UGameplayAbility* InOwningAbility, UPrimitiveComponent* InCheckComponent, UClass* InHitClassFilter, UCharacterMovementComponent* InCharacterMovementComponent)
{
	UIDAbilityTask_WaitHit* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitHit>(InOwningAbility);

	OutTaskObject->CheckComponent = InCheckComponent;
	OutTaskObject->HitClassFilter = InHitClassFilter;

	OutTaskObject->bIgnoreMovementBase = true;
	OutTaskObject->CharacterMovementComponent = InCharacterMovementComponent;

	return OutTaskObject;
}

void UIDAbilityTask_WaitHit::Activate()
{
	if (CheckComponent == nullptr)
	{
		UE_LOG(LogGameplay, Error, TEXT("%s UIDAbilityTask_WaitHit::Activate() CheckComponent == nullptr! Ending task."), *GetName());
		EndTask();
	}
	else if (bIgnoreMovementBase && CharacterMovementComponent == nullptr)
	{
		UE_LOG(LogGameplay, Error, TEXT("%s UIDAbilityTask_WaitHit::Activate() bIgnoreMovementBase == true but CharacterMovementComponent == nullptr! Ending task."), *GetName());
		EndTask();
	}
	else
	{
		HitDelegate.BindUFunction(this, TEXT("OnHitCallback"));
		CheckComponent->OnComponentHit.Add(HitDelegate);
		Super::Activate();
	}
}

void UIDAbilityTask_WaitHit::OnDestroy(bool bAbilityIsEnding)
{
	CheckComponent->OnComponentHit.Remove(HitDelegate);
	Super::OnDestroy(bAbilityIsEnding);
}
//~ End Initialize

//~ Begin Hit
void UIDAbilityTask_WaitHit::OnHitCallback(UPrimitiveComponent* InHitComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, FVector InNormalImpulse, const FHitResult& InHit)
{
	check(!bIgnoreMovementBase || CharacterMovementComponent);

	if (bIgnoreMovementBase && InOtherComponent == CharacterMovementComponent->GetMovementBase())
	{
		return;
	}
	if (HitClassFilter && !InOtherActor->IsA(HitClassFilter))
	{
		return;
	}
	OnHit.Broadcast(InOtherActor);
	EndTask();
}
//~ End Hit
