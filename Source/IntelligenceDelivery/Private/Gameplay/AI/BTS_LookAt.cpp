// Scientific Ways

#include "Gameplay/AI/BTS_LookAt.h"

UBTS_LookAt::UBTS_LookAt()
{
	NodeName = "Look At";

	TargetActorKey.AllowNoneAsValue(true);

	TargetLocationKey.AllowNoneAsValue(true);
}

void UBTS_LookAt::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	if (AAIController* OwnerController = OwnerComp.GetAIOwner())
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (UBlackboardComponent* OwnerBlackboardComponent = OwnerComp.GetBlackboardComponent())
			{
				FVector OwnerViewLocation = OwnerPawn->GetPawnViewLocation();

				APawn* TargetPawn = Cast<APawn>(OwnerBlackboardComponent->GetValueAsObject(TargetActorKey.SelectedKeyName));

				if (!TargetActorKey.IsNone() && !TargetPawn) goto TickEnd;

				FVector TargetPoint = OwnerBlackboardComponent->GetValueAsVector(TargetLocationKey.SelectedKeyName);

				if (TargetPawn) TargetPoint = bLookAtViewLocation ? TargetPawn->GetPawnViewLocation() : TargetPawn->GetActorLocation();

				FVector DirectionToTarget = FRotator(AddRotation.Pitch, AddRotation.Yaw, 0.f).RotateVector(TargetPoint - OwnerViewLocation);

				DirectionToTarget.Normalize();

				if (bMakeRotationSlower)
				{
					double RemainingAngleByPitch = abs(DirectionToTarget.Rotation().Pitch - OwnerController->GetControlRotation().Pitch);

					double PitchRotationDirectionSign = DirectionToTarget.Rotation().Pitch > OwnerController->GetControlRotation().Pitch ? 1 : -1;

					if (RemainingAngleByPitch > 180)
					{
						RemainingAngleByPitch = 360 - RemainingAngleByPitch;

						PitchRotationDirectionSign = DirectionToTarget.Rotation().Pitch > OwnerController->GetControlRotation().Pitch ? -1 : 1;
					}
					double RemainingAngleByYaw = abs(DirectionToTarget.Rotation().Yaw - OwnerController->GetControlRotation().Yaw);

					double YawRotationDirectionSign = DirectionToTarget.Rotation().Yaw > OwnerController->GetControlRotation().Yaw ? 1 : -1;

					if (RemainingAngleByYaw > 180)
					{
						RemainingAngleByYaw = 360 - RemainingAngleByYaw;

						YawRotationDirectionSign = DirectionToTarget.Rotation().Yaw > OwnerController->GetControlRotation().Yaw ? -1 : 1;
					}
					double MaxRotationPerTick = RotationSpeed * DeltaSeconds;

					DirectionToTarget = OwnerController->GetControlRotation().Add(RemainingAngleByPitch > MaxRotationPerTick ? MaxRotationPerTick * PitchRotationDirectionSign : RemainingAngleByPitch * PitchRotationDirectionSign, RemainingAngleByYaw > MaxRotationPerTick ? MaxRotationPerTick * YawRotationDirectionSign : RemainingAngleByYaw * YawRotationDirectionSign, 0).Vector(); // :D
				}
				if (bDrawDebugLine) DrawDebugLine(GetWorld(), OwnerViewLocation, DirectionToTarget * 100.f + OwnerViewLocation, FColor::Red, false, 1);

				OwnerController->K2_SetFocalPoint(DirectionToTarget * 500.f + OwnerViewLocation);
			}
		}
	}
	TickEnd: Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
}
