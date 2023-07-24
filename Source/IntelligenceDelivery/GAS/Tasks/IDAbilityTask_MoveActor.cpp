// Scientific Ways

#include "GAS/Tasks/IDAbilityTask_MoveActor.h"

UIDAbilityTask_MoveActor::UIDAbilityTask_MoveActor()
{
	bTickingTask = true;
	bSimulatedTask = true;
}

UIDAbilityTask_MoveActor* UIDAbilityTask_MoveActor::MoveActor(UGameplayAbility* InOwningAbility, AActor* InTargetActor, FVector InMoveLocation, float InMoveSpeed, float InArriveTolerance, float InTimeOut)
{
	UIDAbilityTask_MoveActor* OutTaskObject = NewAbilityTask<UIDAbilityTask_MoveActor>(InOwningAbility);

	OutTaskObject->TargetActor = InTargetActor;

	OutTaskObject->MoveLocation = InMoveLocation;
	OutTaskObject->MoveSpeed = InMoveSpeed;

	OutTaskObject->ArriveTolerance = InArriveTolerance;
	OutTaskObject->TimeOut = InTimeOut;

	return OutTaskObject;
}

//~ Begin Initialize
void UIDAbilityTask_MoveActor::Activate() // UGameplayTask
{
	if (TimeOut > 0.0f)
	{
		GetWorld()->GetTimerManager().SetTimer(TimeOutTimerHandle, this, &UIDAbilityTask_MoveActor::OnTimeOut, TimeOut, false);
	}
	Super::Activate();
}

void UIDAbilityTask_MoveActor::OnDestroy(bool bAbilityIsEnding) // UGameplayTask
{
	GetWorld()->GetTimerManager().ClearTimer(TimeOutTimerHandle);
	Super::OnDestroy(bAbilityIsEnding);
}
//~ End Initialize

//~ Begin Tick
void UIDAbilityTask_MoveActor::TickTask(float InDeltaTime) // UGameplayTask
{
	float MoveDistance = MoveSpeed * InDeltaTime;

	FVector CurrentLocation = TargetActor->GetActorLocation();
	FVector DistanceVector = MoveLocation - CurrentLocation;

	FVector MoveDirection = DistanceVector;
	MoveDirection.Normalize();

	float DistanceLeft = DistanceVector.Size();
	FVector NewLocation = CurrentLocation + MoveDirection * FMath::Min(MoveDistance, DistanceLeft);

	TargetActor->SetActorLocation(NewLocation);

	if (NewLocation.Equals(MoveLocation, ArriveTolerance))
	{
		OnArrivedExec.Broadcast();
		EndTask();
	}
}
//~ End Tick

//~ Begin TimeOut
void UIDAbilityTask_MoveActor::OnTimeOut()
{
	OnTimeOutExec.Broadcast();
	EndTask();
}
//~ End TimeOut
