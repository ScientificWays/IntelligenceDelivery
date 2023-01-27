// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_GetFocalPointByPattern.h"

UBTS_GetFocalPointByPattern::UBTS_GetFocalPointByPattern()
{
	NodeName = TEXT("Get focal point by pattern");

	FocalPointActorContext.AllowNoneAsValue(true);

	FocalPointLocationContext.AllowNoneAsValue(true);

	NegativeAddRotation.Pitch = FMath::Clamp(NegativeAddRotation.Pitch, -90, 0);

	PositiveAddRotation.Pitch = FMath::Clamp(NegativeAddRotation.Pitch, 0, 90);

	NegativeAddRotation.Yaw = FMath::Clamp(0.f, -180.f, 0.f);

	PositiveAddRotation.Yaw = FMath::Clamp(0.f, 180.f, 0.f);
}

void UBTS_GetFocalPointByPattern::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	if (AAIController* OwnerController = OwnerComp.GetAIOwner())
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (UBlackboardComponent* OwnerBlackboardComponent = OwnerComp.GetBlackboardComponent())
			{
				FVector OwnerViewLocation = OwnerPawn->GetPawnViewLocation();

				FVector InitialFocalPoint = OwnerController->GetFocalPoint();

				if (!FocalPointActorContext.IsNone())
				{
					APawn* TargetPawn = Cast<APawn>(OwnerBlackboardComponent->GetValueAsObject(FocalPointActorContext.SelectedKeyName));

					if (TargetPawn) InitialFocalPoint = TargetPawn->GetPawnViewLocation();
				}
				else if (!FocalPointLocationContext.IsNone())
				{
					InitialFocalPoint = OwnerBlackboardComponent->GetValueAsVector(FocalPointLocationContext.SelectedKeyName);
				}
				InitialFocalPoint.Z = OwnerViewLocation.Z;

				FRotator ResultRotation = (InitialFocalPoint - OwnerViewLocation).Rotation();

				if (FocalPointPattern == EFocalPointPattern::RandomByAddRotationRanges)
				{
					ResultRotation = ResultRotation.Add(FMath::RandRange(NegativeAddRotation.Pitch, PositiveAddRotation.Pitch), FMath::RandRange(NegativeAddRotation.Yaw, PositiveAddRotation.Yaw), 0.f);
				}
				else if (FocalPointPattern == EFocalPointPattern::YawExtremeRotationsAlternation)
				{
					if (bRotateToNegative)
					{
						ResultRotation = ResultRotation.Add(0.f, NegativeAddRotation.Yaw * (FocalPointLocationContext.IsSet() ? 1 : 2), 0.f);

						bRotateToNegative = false;
					}
					else
					{
						ResultRotation = ResultRotation.Add(0.f, PositiveAddRotation.Yaw * (FocalPointLocationContext.IsSet() ? 1 : 2), 0.f);

						bRotateToNegative = true;
					}
				}
				OwnerBlackboardComponent->SetValueAsVector(OutFocalPointKey.SelectedKeyName, ResultRotation.Vector() * 1000.f + OwnerViewLocation);
			}
		}
	}
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
}
