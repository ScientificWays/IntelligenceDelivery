// Scientific Ways

#include "Gameplay/Characters/IDCMC_Base.h"

#include "Gameplay/GameplayTypes.h"

#include "PhysicsEngine/BodyInstance.h"

UIDCMC_Base::UIDCMC_Base()
{
	//FMovementProperties& MovementProperties = GetNavAgentPropertiesRef();
	NavAgentProps.bCanCrouch = true;

	SetWalkableFloorAngle(50.0f);

	RepulsionCharacterScale = 0.1f;
}

//~ Begin Tick
void UIDCMC_Base::TickComponent(float InDeltaTime, ELevelTick InTickType, FActorComponentTickFunction* InTickFunction) // UActorComponent
{
	Super::TickComponent(InDeltaTime, InTickType, InTickFunction);

	//RepelTick(InDeltaTime);
}
//~ End Tick

//~ Begin Repulsion
void UIDCMC_Base::ApplyRepulsionForce(float InDeltaTime) // UCharacterMovementComponent
{
	if (UpdatedPrimitive && RepulsionForce > 0.0f && CharacterOwner != nullptr)
	{
		const TArray<FOverlapInfo>& Overlaps = UpdatedPrimitive->GetOverlapInfos();

		if (Overlaps.Num() > 0)
		{
			FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(CMC_ApplyRepulsionForce));
			QueryParams.bReturnFaceIndex = false;
			QueryParams.bReturnPhysicalMaterial = false;

			float CapsuleRadius = 0.f;
			float CapsuleHalfHeight = 0.f;
			CharacterOwner->GetCapsuleComponent()->GetScaledCapsuleSize(CapsuleRadius, CapsuleHalfHeight);
			const float RepulsionForceRadius = CapsuleRadius * 1.2f;
			const float StopBodyDistance = 2.5f;
			const FVector OwnerLocation = UpdatedPrimitive->GetComponentLocation();

			for (int32 i = 0; i < Overlaps.Num(); i++)
			{
				const FOverlapInfo& Overlap = Overlaps[i];

				UPrimitiveComponent* OverlapComponent = Overlap.OverlapInfo.Component.Get();

				if (!OverlapComponent || OverlapComponent->Mobility < EComponentMobility::Movable)
				{
					continue;
				}
				if (ACharacter* OverlapCharacter = Overlap.OverlapInfo.HitObjectHandle.FetchActor<ACharacter>())
				{
					FVector AdditiveVelocity = OverlapCharacter->GetActorLocation() - OwnerLocation;

					if (AdditiveVelocity.IsNearlyZero(1.0f))
					{
						AdditiveVelocity = { FMath::RandRange(-1.0f, 1.0f), FMath::RandRange(-1.0f, 1.0f), 0.0f };
					}
					AdditiveVelocity.Normalize();

					AdditiveVelocity *= RepulsionCharacterScale;

					UCharacterMovementComponent* OverlapMovementComponent = OverlapCharacter->GetCharacterMovement();

					OverlapMovementComponent->AddInputVector(AdditiveVelocity);

					continue;
				}
				// Use the body instead of the component for cases where we have multi-body overlaps enabled
				FBodyInstance* OverlapBody = nullptr;

				const int32 OverlapBodyIndex = Overlap.GetBodyIndex();

				const USkeletalMeshComponent* SkeletalMeshForBody = (OverlapBodyIndex != INDEX_NONE) ? Cast<USkeletalMeshComponent>(OverlapComponent) : nullptr;
	
				if (SkeletalMeshForBody != nullptr)
				{
					OverlapBody = SkeletalMeshForBody->Bodies.IsValidIndex(OverlapBodyIndex) ? SkeletalMeshForBody->Bodies[OverlapBodyIndex] : nullptr;
				}
				else
				{
					OverlapBody = OverlapComponent->GetBodyInstance();
				}
				if (!OverlapBody)
				{
					//UE_LOG(LogCharacterMovement, Warning, TEXT("%s could not find overlap body for body index %d"), *GetName(), OverlapBodyIndex);

					continue;
				}
				if (!OverlapBody->IsInstanceSimulatingPhysics())
				{
					continue;
				}
				FTransform BodyTransform = OverlapBody->GetUnrealWorldTransform();
				FVector BodyVelocity = OverlapBody->GetUnrealWorldVelocity();
				FVector BodyLocation = BodyTransform.GetLocation();

				// Trace to get the hit location on the capsule
				FHitResult HitResult;
				bool bHasHit = UpdatedPrimitive->LineTraceComponent(HitResult, BodyLocation,
					FVector(OwnerLocation.X, OwnerLocation.Y, BodyLocation.Z),
					QueryParams);

				FVector HitLoc = HitResult.ImpactPoint;
				bool bIsPenetrating = HitResult.bStartPenetrating || HitResult.PenetrationDepth > StopBodyDistance;

				// If we didn't hit the capsule, we're inside the capsule
				if (!bHasHit)
				{
					HitLoc = BodyLocation;
					bIsPenetrating = true;
				}
				const float DistanceNow = (HitLoc - BodyLocation).SizeSquared2D();
				const float DistanceLater = (HitLoc - (BodyLocation + BodyVelocity * InDeltaTime)).SizeSquared2D();

				if (bHasHit && DistanceNow < StopBodyDistance && !bIsPenetrating)
				{
					OverlapBody->SetLinearVelocity(FVector(0.0f, 0.0f, 0.0f), false);
				}
				else if (DistanceLater <= DistanceNow || bIsPenetrating)
				{
					FVector ForceCenter = OwnerLocation;

					if (bHasHit)
					{
						ForceCenter.Z = HitLoc.Z;
					}
					else
					{
						ForceCenter.Z = FMath::Clamp(BodyLocation.Z, OwnerLocation.Z - CapsuleHalfHeight, OwnerLocation.Z + CapsuleHalfHeight);
					}
					OverlapBody->AddRadialForceToBody(ForceCenter, RepulsionForceRadius, RepulsionForce * Mass, ERadialImpulseFalloff::RIF_Constant);
				}
			}
		}
	}
}
//~ End Repulsion

bool UIDCMC_Base::IsActiveCustomMovementMode(uint8 InIDCustomMovementMode)
{
	return MovementMode == EMovementMode::MOVE_Custom && CustomMovementMode == InIDCustomMovementMode;
}

bool UIDCMC_Base::CanAttemptJump() const
{
	if (MovementMode == MOVE_Custom)
	{
		if (CustomMovementMode == static_cast<uint8>(EIDCustomMovementMode::Clinged))
		{
			return true;
		}
		else if (CustomMovementMode == static_cast<uint8>(EIDCustomMovementMode::OnLadder))
		{
			return true;
		}
	}
	else
	{
		return Super::CanAttemptJump();
	}
	return false;
}

void UIDCMC_Base::OnMovementModeChanged(EMovementMode InPreviousMovementMode, uint8 InPreviousCustomMode)
{
	Super::OnMovementModeChanged(InPreviousMovementMode, InPreviousCustomMode);

	UCapsuleComponent* OwnerCapsuleComponent = GetCharacterOwner()->GetCapsuleComponent();

	if (IsActiveCustomMovementMode(CustomMovementMode))
	{
		if (CustomMovementMode == static_cast<uint8>(EIDCustomMovementMode::Clinged))
		{
			//GetCharacterOwner()->bUseControllerRotationYaw = false;

			//OwnerCapsuleComponent->SetEnableGravity(false);

			//CurrentCustomFriction = 0.0f;

			//CurrentCustomBrakingDeceleration = 0.0f;
		}
		else if (CustomMovementMode == static_cast<uint8>(EIDCustomMovementMode::OnLadder))
		{
			//OwnerCapsuleComponent->SetEnableGravity(false);

			//CurrentCustomFriction = 0.0f;

			//CurrentCustomBrakingDeceleration = 0.0f;
		}
	}
	else if (MovementMode != MOVE_Walking)  
	{
		//OwnerCapsuleComponent->SetEnableGravity(true);
	}
}

void UIDCMC_Base::ApplyVelocityBraking(float DeltaTime, float Friction, float BrakingDeceleration)
{
	Super::ApplyVelocityBraking(DeltaTime, Friction, BrakingDeceleration);

	/*if (MovementMode == MOVE_Custom)
	{
		Super::ApplyVelocityBraking(DeltaTime, CurrentCustomFriction, CurrentCustomBrakingDeceleration);
	}
	else
	{
		Super::ApplyVelocityBraking(DeltaTime, Friction, BrakingDeceleration);
	}*/
}