// Scientific Ways


#include "Gameplay/AI/BTServices/BTS_KamikazeAttack.h"

#include "Gameplay/Characters/IDCharacter_Base.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

UBTS_KamikazeAttack::UBTS_KamikazeAttack()
{
	NodeName = "Attack";
}

void UBTS_KamikazeAttack::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	if (AAIController* OwnerController = OwnerComp.GetAIOwner())
	{
		if (AIDCharacter_Base* OwnerCharacter = OwnerController->GetPawn<AIDCharacter_Base>())
		{
			UCharacterMovementComponent* OwnerMovementComponent = OwnerCharacter->GetCharacterMovement();

			check(OwnerMovementComponent);

			const UBlackboardComponent* OwnerBlackboardComponent = OwnerComp.GetBlackboardComponent();

			check(OwnerBlackboardComponent);

			AActor* Target = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(TargetKey.SelectedKeyName));

			if (AIDCharacter_Base* TargetCharacter = Cast<AIDCharacter_Base>(Target))
			{
				UCharacterMovementComponent* TargetMovementComponent = TargetCharacter->GetCharacterMovement();

				check(TargetMovementComponent);

				FRotator CurrentRotation = OwnerController->GetControlRotation();

				FVector TargetVelocity = TargetMovementComponent->GetLastUpdateVelocity();

				TargetVelocity.Normalize();

				float IfTargetMovesPitchCompensation = IfTargetMovesPitchCompensationMultiplier * (TargetVelocity.Size() != 0 ? ((TargetVelocity + CurrentRotation.Vector()).Size() > 1 ? 1 : -1) : 0);

				float DistanceToFloor = OwnerCharacter->GetActorLocation().Z - OwnerMovementComponent->GetWalkableFloorZ();

				float DistanceToEnemy = OwnerCharacter->GetDistanceTo(Target);

				UIDASC_Character* CharacterASC = OwnerCharacter->GetCharacterASC();

				// Dash to up
				if ((DistanceToEnemy > RadiusToExplode) && ((DistanceToEnemy > 4000.0f) || (DistanceToFloor < MinFlightAltitude)))
				{
					CurrentRotation.Pitch += FMath::RandRange(OnGroundMinAngle, OnGroundMaxAngle);

					OwnerController->SetControlRotation(CurrentRotation);

					CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

					CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));
				}

				// Is already flying
				else if ((DistanceToEnemy > RadiusToExplode) && (DistanceToFloor > MinFlightAltitude))
				{
					if ((DistanceToEnemy > 3000.0f))
					{
						CurrentRotation.Pitch += (InCloseFlightAngle + IfTargetMovesPitchCompensation);
					}
					else
					{
						CurrentRotation.Pitch += (InFarFlightAngle + IfTargetMovesPitchCompensation);
					}

					OwnerController->SetControlRotation(CurrentRotation);

					CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

					CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));
				}

				// Is able to explode
				else if (DistanceToEnemy < RadiusToExplode)
				{
					CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UseSecondary));

					CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UseSecondary));

					if (OwnerCharacter->GetAbilitySystemComponent()->HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag(FName("State.Kamikaze.Dash"))))
					{
						CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Reload));

						CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Reload));
					}
					else
					{
						CurrentRotation.Yaw += FMath::RandRange(90.f, 270.f);

						CurrentRotation.Pitch += FMath::RandRange(30.f, 90.f);

						OwnerController->SetControlRotation(CurrentRotation);

						CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

						CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));
					}
				}
			}
		}
	}
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
}

