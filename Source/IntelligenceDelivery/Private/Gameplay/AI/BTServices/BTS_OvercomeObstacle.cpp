// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_OvercomeObstacle.h"

#include "Interfaces/CharacterInterface.h"

#include "Gameplay/AbilitySystem/IDASC_Character.h"

#include "NavigationPath.h"

UBTS_OvercomeObstacle::UBTS_OvercomeObstacle()
{
	NodeName = "Overcome Obstacle";
}

void UBTS_OvercomeObstacle::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	UWorld* World = GetWorld();

	UNavigationSystemV1* NavigationSystem = Cast<UNavigationSystemV1>(World->GetNavigationSystem());

	AAIController* OwnerController = OwnerComp.GetAIOwner();

	check(OwnerController);

	ACharacter* OwnerCharacter = Cast<ACharacter>(OwnerController->GetCharacter());

	check(OwnerCharacter);

	FVector OwnerLocation = OwnerCharacter->GetActorLocation();

	UBlackboardComponent* OwnerBlackboardComponent = OwnerComp.GetBlackboardComponent();

	check(OwnerBlackboardComponent);

	AActor* TargetActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(TargetActorKey.SelectedKeyName));

	FNavLocation OwnerLocationProjection;

	if (!NavigationSystem->ProjectPointToNavigation(OwnerLocation, OwnerLocationProjection))
	{
		OwnerLocationProjection.Location = OwnerLocation + FVector(0.f, 0.f, -70);
	}
	UCharacterMovementComponent* OwnerMovementComponent = OwnerCharacter->GetCharacterMovement();
	
	TScriptInterface<ICharacterInterface> OwnerCharacterInterface = OwnerCharacter;

	UIDASC_Character* ASC = OwnerCharacterInterface->GetASC();

	check(NavigationSystem);

	FVector OwnerDirection = OwnerCharacter->GetActorForwardVector();

	FVector OverObstacleLocation = OwnerDirection * FrontCheckDistance + OwnerLocationProjection + FVector(0.f, 0.f, MaxObstacleHeight + 50.f);

	FNavLocation OverObstacleLocationProjection;

	FHitResult HitResult;

	if (NavigationSystem->ProjectPointToNavigation(OverObstacleLocation, OverObstacleLocationProjection) || (World->LineTraceSingleByChannel(HitResult, OverObstacleLocation, OverObstacleLocation + FVector(0, 0, -1) * 10000.f, ECC_Visibility) && NavigationSystem->ProjectPointToNavigation(HitResult.ImpactPoint + FVector(0.f, 0.f, 100.f), OverObstacleLocationProjection)))
	{
		UNavigationPath* NavPath = UNavigationSystemV1::FindPathToLocationSynchronously(World, OwnerLocationProjection.Location, OverObstacleLocationProjection.Location, OwnerCharacter);

		if (NavPath != nullptr && NavPath->IsPartial())
		{
			float ZDifference = OverObstacleLocationProjection.Location.Z - OwnerLocationProjection.Location.Z;

			FVector Start = OwnerLocationProjection.Location;

			bool NeedForceAnymore = OwnerBlackboardComponent->GetValueAsBool(NeedForceAnymoreKey.SelectedKeyName);

			if (OwnerMovementComponent != nullptr && OwnerMovementComponent->IsMovingOnGround() && !NeedForceAnymore)
			{
				NeedForceAnymore = true;
			}

			if (ZDifference > -20 && MinObstacleHeight < ZDifference && ZDifference < MaxObstacleHeight && World->LineTraceSingleByChannel(HitResult, Start, OwnerDirection * FrontCheckDistance + Start, ECC_Visibility))
			{
				FVector DirectionTowardObstacle = -(HitResult.Normal);

				FVector OnObstaclePoint;

				if (ZDifference < 30.f)
				{
					FVector Down = -2 * HitResult.Normal + HitResult.ImpactPoint;

					if (World->LineTraceSingleByChannel(HitResult, Down + FVector(0.f, 0.f, MaxObstacleHeight + 50.f), Down, ECC_Visibility))
					{
						OnObstaclePoint = HitResult.ImpactPoint;

						ZDifference = OnObstaclePoint.Z - OwnerLocationProjection.Location.Z;
					}
				}
				if (ZDifference > -20 && MinObstacleHeight < ZDifference && ZDifference < MaxObstacleHeight)
				{
					FRotator CurrOwnerRotation = OwnerCharacter->GetActorRotation();

					OwnerController->K2_SetFocalPoint(DirectionTowardObstacle * 1000.f + OwnerCharacterInterface->GetViewLocation());

					//OwnerMovementComponent->StopMovementKeepPathing();

					if (OwnerMovementComponent != nullptr && OwnerMovementComponent->IsMovingOnGround())
					{
						OwnerMovementComponent->AddForce(FVector(0, 0, 1) * UpForceScale);

						OwnerMovementComponent->AddForce(OwnerCharacter->GetActorForwardVector() * ForwardForceScale);
					}
				}
			}
			else if (ZDifference < 0 && IfActorOnIt_MinObstacleHeight < FMath::Abs(ZDifference) && FMath::Abs(ZDifference) < IfActorOnIt_MaxObstacleHeight)
			{
				float HeightToTargetAfterLand = 0.f;

				if (TargetActor)
				{
					HeightToTargetAfterLand = TargetActor->GetActorLocation().Z - 70.f - OverObstacleLocationProjection.Location.Z;
				}
				if (HeightToTargetAfterLand < MaxObstacleHeight)
				{
					//OwnerMovementComponent->StopMovementKeepPathing();

					if (OwnerMovementComponent != nullptr && OwnerMovementComponent->IsMovingOnGround())
					{
						OwnerMovementComponent->AddForce(FVector(0, 0, 1) * IfActorOnIt_UpForceScale);

						OwnerMovementComponent->AddForce(OwnerCharacter->GetActorForwardVector() * IfActorOnIt_ForwardForceScale);
					}
				}
			}
		}
	}
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
}
