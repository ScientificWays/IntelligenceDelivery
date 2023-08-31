// Scientific Ways


#include "AI/BTServices/BTS_LookAtLocation.h"

UBTS_LookAtLocation::UBTS_LookAtLocation()
{
	NodeName = "Look at location";

	TargetLocationKey.AllowNoneAsValue(true);
}

void UBTS_LookAtLocation::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
			{
				FVector OwnerViewLocation = OwnerPawn->GetPawnViewLocation();

				FVector TargetLocation = OwnerBlackboardComponent->GetValueAsVector(TargetLocationKey.SelectedKeyName);

				FVector DirectionToTarget = TargetLocation - OwnerViewLocation;

				float DistanceToTarget = (TargetLocation - OwnerViewLocation).Size();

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
					double MaxRotationPerTick = RotationSpeed * InDeltaSeconds;

					DirectionToTarget = OwnerController->GetControlRotation().Add(RemainingAngleByPitch > MaxRotationPerTick ? MaxRotationPerTick * PitchRotationDirectionSign : RemainingAngleByPitch * PitchRotationDirectionSign, RemainingAngleByYaw > MaxRotationPerTick ? MaxRotationPerTick * YawRotationDirectionSign : RemainingAngleByYaw * YawRotationDirectionSign, 0).Vector(); // :D
				}
				if (bDrawDebugLine) DrawDebugLine(GetWorld(), OwnerViewLocation, DirectionToTarget * DistanceToTarget + OwnerViewLocation, FColor::Red, false, InDeltaSeconds, 0, 1.0f);

				OwnerController->K2_SetFocalPoint(DirectionToTarget * DistanceToTarget + OwnerViewLocation);
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
