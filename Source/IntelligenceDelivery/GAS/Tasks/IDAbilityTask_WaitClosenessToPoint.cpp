// Scientific Ways

#include "GAS/Tasks/IDAbilityTask_WaitClosenessToPoint.h"

#include "Kismet/KismetMathLibrary.h"

UIDAbilityTask_WaitClosenessToPoint::UIDAbilityTask_WaitClosenessToPoint()
{
	bTickingTask = true;

	CheckedDistanceType = ECheckedDistanceType::None;
}

UIDAbilityTask_WaitClosenessToPoint* UIDAbilityTask_WaitClosenessToPoint::WaitClosenessToPointByDistance(UGameplayAbility* InOwningAbility, FVector InPoint, float InMaxDistanceToStopWait)
{
	UIDAbilityTask_WaitClosenessToPoint* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitClosenessToPoint>(InOwningAbility);

	OutTaskObject->CheckedDistanceType = ECheckedDistanceType::ByDistance;

	OutTaskObject->PointLocation = InPoint;

	OutTaskObject->MaxDistanceToStopWait = InMaxDistanceToStopWait;

	return OutTaskObject;
}

UIDAbilityTask_WaitClosenessToPoint* UIDAbilityTask_WaitClosenessToPoint::WaitClosenessToPointByWorldAxises(UGameplayAbility* InOwningAbility, FVector InPoint, float InMaxDeltaX, float InMaxDeltaY, float InMaxDeltaZ)
{
	UIDAbilityTask_WaitClosenessToPoint* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitClosenessToPoint>(InOwningAbility);

	OutTaskObject->CheckedDistanceType = ECheckedDistanceType::ByWorldAxises;

	OutTaskObject->PointLocation = InPoint;

	OutTaskObject->MaxDeltaX = InMaxDeltaX;

	OutTaskObject->MaxDeltaY = InMaxDeltaY;

	OutTaskObject->MaxDeltaZ = InMaxDeltaZ;

	return OutTaskObject;
}

UIDAbilityTask_WaitClosenessToPoint* UIDAbilityTask_WaitClosenessToPoint::WaitClosenessToPointByRelativeAxises(UGameplayAbility* InOwningAbility, FVector InPoint, float InMaxDeltaX, float InMaxDeltaY, float InMaxDeltaZ)
{
	UIDAbilityTask_WaitClosenessToPoint* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitClosenessToPoint>(InOwningAbility);

	OutTaskObject->CheckedDistanceType = ECheckedDistanceType::ByRelativeAxises;

	OutTaskObject->PointLocation = InPoint;

	OutTaskObject->MaxDeltaX = InMaxDeltaX;

	OutTaskObject->MaxDeltaY = InMaxDeltaY;

	OutTaskObject->MaxDeltaZ = InMaxDeltaZ;

	return OutTaskObject;
}

//~ Begin UGameplayTask Interface
void UIDAbilityTask_WaitClosenessToPoint::Activate()
{
	OwnerCharacter = Cast<ACharacter>(AbilitySystemComponent->GetAvatarActor());

	check(OwnerCharacter);

	Super::Activate();
}

void UIDAbilityTask_WaitClosenessToPoint::OnDestroy(bool bAbilityIsEnding)
{


	Super::OnDestroy(bAbilityIsEnding);
}

void UIDAbilityTask_WaitClosenessToPoint::TickTask(float InDeltaSeconds)
{
	Super::TickTask(InDeltaSeconds);

	switch (CheckedDistanceType)
	{
		case ECheckedDistanceType::ByDistance:
		{
			if (OwnerCharacter)
			{
				if ((OwnerCharacter->GetActorLocation() - PointLocation).SizeSquared() < MaxDistanceToStopWait * MaxDistanceToStopWait)
				{
					OnPointQuiteCloseCallback();
				}
			}
			else EndTask();
		}
		break;

		case ECheckedDistanceType::ByWorldAxises:
		{
			if (OwnerCharacter)
			{
				FVector OwnerLocation = OwnerCharacter->GetActorLocation();

				if ((abs(OwnerLocation.X - PointLocation.X) <= MaxDeltaX) && (abs(OwnerLocation.Y - PointLocation.Y) <= MaxDeltaY) && (abs(OwnerLocation.Z - PointLocation.Z) <= MaxDeltaZ))
				{
					OnPointQuiteCloseCallback();
				}
			}
			else EndTask();
		}
		break;

		case ECheckedDistanceType::ByRelativeAxises:
		{
			if (OwnerCharacter)
			{
				FVector PointLocationRelativeToCapsule = UKismetMathLibrary::InverseTransformLocation(OwnerCharacter->GetActorTransform(), PointLocation);

				DrawDebugBox(GetWorld(), PointLocation, FVector(5, 5, 5), FColor::Red, false, InDeltaSeconds, 0, 5.f);
				DrawDebugBox(GetWorld(), OwnerCharacter->GetActorLocation(), FVector(5, 5, 5), FColor::Red, false, InDeltaSeconds, 0, 5.f);

				GEngine->AddOnScreenDebugMessage(1, InDeltaSeconds, FColor::Red, FString::Printf(TEXT("X = %f"), PointLocationRelativeToCapsule.X));
				GEngine->AddOnScreenDebugMessage(2, InDeltaSeconds, FColor::Red, FString::Printf(TEXT("Y = %f"), PointLocationRelativeToCapsule.Y));
				GEngine->AddOnScreenDebugMessage(3, InDeltaSeconds, FColor::Red, FString::Printf(TEXT("Z = %f"), PointLocationRelativeToCapsule.Z));

				if (abs(PointLocationRelativeToCapsule.X) <= MaxDeltaX && abs(PointLocationRelativeToCapsule.Y) <= MaxDeltaY && abs(PointLocationRelativeToCapsule.Z) <= MaxDeltaZ)
				{
					OnPointQuiteCloseCallback();
				}
			}
			else EndTask();
		}
		break;

		default: break;
	}
}
//~ End UGameplayTask Interface

void UIDAbilityTask_WaitClosenessToPoint::OnPointQuiteCloseCallback()
{
	OnPointQuiteClose.Broadcast();

	EndTask();
}
