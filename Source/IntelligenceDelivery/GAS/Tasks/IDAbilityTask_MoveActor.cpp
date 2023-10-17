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
	OutTaskObject->bUsePerAxisSpeed = false;

	OutTaskObject->ArriveTolerance = InArriveTolerance;
	OutTaskObject->TimeOut = InTimeOut;

	return OutTaskObject;
}

UIDAbilityTask_MoveActor* UIDAbilityTask_MoveActor::MoveActorWithSpeedPerAxis(UGameplayAbility* InOwningAbility, AActor* InTargetActor, FVector InMoveLocation, FVector InMoveSpeedPerAxis, float InArriveTolerance, float InTimeOut)
{
	UIDAbilityTask_MoveActor* OutTaskObject = NewAbilityTask<UIDAbilityTask_MoveActor>(InOwningAbility);

	OutTaskObject->TargetActor = InTargetActor;

	OutTaskObject->MoveLocation = InMoveLocation;
	OutTaskObject->MoveSpeedPerAxis = InMoveSpeedPerAxis;
	OutTaskObject->bUsePerAxisSpeed = true;

	OutTaskObject->ArriveTolerance = InArriveTolerance;
	OutTaskObject->TimeOut = InTimeOut;

	return OutTaskObject;
}

//~ Begin Initialize
void UIDAbilityTask_MoveActor::Activate() // UGameplayTask
{
	if (TargetActor == nullptr)
	{
		EndTask();
		return;
	}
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

//UE_DISABLE_OPTIMIZATION

//~ Begin Tick
void UIDAbilityTask_MoveActor::TickTask(float InDeltaSeconds) // UGameplayTask
{
	if (!IsValid(TargetActor))
	{
		EndTask();
		return;
	}
	FVector CurrentLocation = TargetActor->GetActorLocation();
	FVector DistanceVector = MoveLocation - CurrentLocation;
	FVector NewLocation = CurrentLocation;

	if (bUsePerAxisSpeed)
	{
		FVector MoveDistancePerAxis = MoveSpeedPerAxis * InDeltaSeconds;
		MoveDistancePerAxis.X = DistanceVector.X < 0.0f ? -FMath::Max(MoveDistancePerAxis.X, DistanceVector.X) : FMath::Min(MoveDistancePerAxis.X, DistanceVector.X);
		MoveDistancePerAxis.Y = DistanceVector.Y < 0.0f ? -FMath::Max(MoveDistancePerAxis.Y, DistanceVector.Y) : FMath::Min(MoveDistancePerAxis.Y, DistanceVector.Y);
		MoveDistancePerAxis.Z = DistanceVector.Z < 0.0f ? -FMath::Max(MoveDistancePerAxis.Z, DistanceVector.Z) : FMath::Min(MoveDistancePerAxis.Z, DistanceVector.Z);
		NewLocation += MoveDistancePerAxis;
	}
	else
	{
		float MoveDistance = MoveSpeed * InDeltaSeconds;
		float DistanceLeft = DistanceVector.Size();

		FVector MoveDirection = DistanceVector;
		MoveDirection.Normalize();
		NewLocation += MoveDirection * FMath::Min(MoveDistance, DistanceLeft);
	}
	TargetActor->SetActorLocation(NewLocation);

	if (NewLocation.Equals(MoveLocation, ArriveTolerance))
	{
		OnArrivedExec.Broadcast();
		EndTask();
	}
}
//~ End Tick

//UE_ENABLE_OPTIMIZATION

//~ Begin TimeOut
void UIDAbilityTask_MoveActor::OnTimeOut()
{
	OnTimeOutExec.Broadcast();
	EndTask();
}
//~ End TimeOut
