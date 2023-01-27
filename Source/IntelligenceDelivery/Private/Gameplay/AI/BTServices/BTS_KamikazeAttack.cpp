// Scientific Ways


#include "Gameplay/AI/BTServices/BTS_KamikazeAttack.h"

#include "Gameplay/Characters/PlayableCharacter.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"
#include "Gameplay/Characters/InterceptorCharacter.h"


UBTS_KamikazeAttack::UBTS_KamikazeAttack()
{
	NodeName = "Attack";
}

void UBTS_KamikazeAttack::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	if (AAIController* OwnerController = OwnerComp.GetAIOwner())
	{
		APlayableCharacter* OwnerCharacter = Cast<APlayableCharacter>(OwnerController->GetPawn());

		if (TScriptInterface<ICharacterInterface> OwnerCharacterInterface = OwnerCharacter)
		{
			UCharacterMovementComponent* OwnerMovementComponent = OwnerCharacter->GetCharacterMovement();

			check(OwnerMovementComponent);

			const UBlackboardComponent* OwnerBlackboardComponent = OwnerComp.GetBlackboardComponent();

			check(OwnerBlackboardComponent);

			AActor* Target = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(TargetKey.SelectedKeyName));

			if (APlayableCharacter* TargetCharacter = Cast<APlayableCharacter>(Target))
			{
				UCharacterMovementComponent* TargetMovementComponent = TargetCharacter->GetCharacterMovement();

				check(TargetMovementComponent);

				FRotator CurrentRotation = OwnerController->GetControlRotation();

				FVector TargetVelocity = TargetMovementComponent->GetLastUpdateVelocity();

				TargetVelocity.Normalize();

				float IfTargetMovesPitchCompensation = IfTargetMovesPitchCompensationMultiplier * (TargetVelocity.Size() != 0 ? ((TargetVelocity + CurrentRotation.Vector()).Size() > 1 ? 1 : -1) : 0);

				float DistanceToFloor = OwnerCharacter->GetActorLocation().Z - OwnerMovementComponent->GetWalkableFloorZ();

				float DistanceToEnemy = OwnerCharacter->GetDistanceTo(Target);

				UIDASC_Character* ASC = OwnerCharacterInterface->GetASC();

				// Dash to up
				if ((DistanceToEnemy > RadiusToExplode) && ((DistanceToEnemy > 4000.0f) || (DistanceToFloor < MinFlightAltitude)))
				{
					CurrentRotation.Pitch += FMath::RandRange(OnGroundMinAngle, OnGroundMaxAngle);

					OwnerController->SetControlRotation(CurrentRotation);

					ASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

					ASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));
				}

				// Is already fly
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

					ASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

					ASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));
				}

				// Is can to explode
				else if (DistanceToEnemy < RadiusToExplode)
				{
					ASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UseSecondary));

					ASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UseSecondary));

					if (OwnerCharacter->GetAbilitySystemComponent()->HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag(FName("State.Kamikaze.Dash"))))
					{
						ASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Reload));

						ASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Reload));
					}
					else
					{
						CurrentRotation.Yaw += FMath::RandRange(90.f, 270.f);

						CurrentRotation.Pitch += FMath::RandRange(30.f, 90.f);

						OwnerController->SetControlRotation(CurrentRotation);

						ASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

						ASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));
					}
				}
			}
		}
	}
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
}

