// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_MoveActor.h"

UIDAbilityTask_MoveActor::UIDAbilityTask_MoveActor()
{
	bTickingTask = true;
	bSimulatedTask = true;
}

UIDAbilityTask_MoveActor* UIDAbilityTask_MoveActor::MoveActor(UGameplayAbility* InOwningAbility, AActor* InTargetActor, FVector InMoveLocation, float InMoveSpeed, float InArriveTolerance)
{
	UIDAbilityTask_MoveActor* OutTaskObject = NewAbilityTask<UIDAbilityTask_MoveActor>(InOwningAbility);

	OutTaskObject->TargetActor = InTargetActor;

	OutTaskObject->MoveLocation = InMoveLocation;
	OutTaskObject->MoveSpeed = InMoveSpeed;
	OutTaskObject->ArriveTolerance = InArriveTolerance;

	return OutTaskObject;
}

void UIDAbilityTask_MoveActor::Activate() // UGameplayTask
{
	Super::Activate();


}

void UIDAbilityTask_MoveActor::OnDestroy(bool bAbilityIsEnding) // UGameplayTask
{
	Super::OnDestroy(bAbilityIsEnding);
}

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
		OnArrived.Broadcast();

		EndTask();
	}
}
