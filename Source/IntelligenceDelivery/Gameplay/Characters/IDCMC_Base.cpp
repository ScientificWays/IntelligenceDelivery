// Scientific Ways

#include "Gameplay/Characters/IDCMC_Base.h"

#include "Framework/IDGameState.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

#include "GAS/IDGameplayTags.h"
#include "GAS/IDASC_Character.h"

#include "Mapping/Ladder_Spline.h"

DECLARE_CYCLE_STAT(TEXT("Char PhysLadder"), STAT_CharPhysLadder, STATGROUP_Character);

UIDCMC_Base::UIDCMC_Base()
{
	NavAgentProps.bCanCrouch = true;
	SetWalkableFloorAngle(50.0f);

	NetworkSmoothingMode = ENetworkSmoothingMode::Linear;
	
//~ Begin Character Movement: Physics Interaction
	MinLaunchVelocity = 50.0f;
	IncappedMinLaunchVelocity = 150.0f;
	RepulsionForce = 2000.0f;
	RepulsionCharacterScale = 0.1f;
//~ End Character Movement: Physics Interaction
	
//~ Begin Impact
	ImpactFXVelocityThreshold = 200.0f;
//~ End Impact

//~ Begin Ladder
	MaxLadderMovementSpeed = 200.0f;
	BrakingDecelerationLadder = 4000.0f;
	LadderCooldown = 0.25f;
	bLadderMovementForwardForAI = true;
	bLadderOnCooldown = false;
//~ End Ladder

//~ Begin Cling
	ClingedMovementHorizontalSpeed = 300.0f;
	ClingJumpOffVelocity = 200.0f;
//~ End Cling
}

//~ Begin Initialize
void UIDCMC_Base::OnRegister() // UObject
{
	Super::OnRegister();

	if (GetWorld() && GetWorld()->IsGameWorld())
	{
		IDCharacterOwner = Cast<AIDCharacter_Base>(CharacterOwner);
		check(IDCharacterOwner);
	}
}

void UIDCMC_Base::BeginPlay() // UActorComponent
{
	Super::BeginPlay();

	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);
}

void UIDCMC_Base::EndPlay(const EEndPlayReason::Type InReason) // UActorComponent
{
	GetWorld()->GetTimerManager().ClearTimer(LadderCooldownHandle);
	Super::EndPlay(InReason);
}
//~ End Initialize
	
//~ Begin Tick
void UIDCMC_Base::TickComponent(float InDeltaSeconds, ELevelTick InTickType, FActorComponentTickFunction* InTickFunction) // UActorComponent
{
	Super::TickComponent(InDeltaSeconds, InTickType, InTickFunction);

	
}
//~ End Tick

//~ Begin Character Movement: Physics Interaction
void UIDCMC_Base::Launch(const FVector& InVelocity) // UCharacterMovementComponent
{
	const bool bIncapped = IDCharacterOwner->GetCharacterASC()->HasMatchingGameplayTag(FIDGameplayTags::State_Incapped);
	float MinLaunchVelocitySquared = FMath::Square(bIncapped ? IncappedMinLaunchVelocity : MinLaunchVelocity);
	if (InVelocity.SizeSquared() < MinLaunchVelocitySquared)
	{
		return;
	}
	Super::Launch(InVelocity);
}

void UIDCMC_Base::ApplyRepulsionForce(float InDeltaSeconds) // UCharacterMovementComponent
{
	if (UpdatedPrimitive && RepulsionForce > 0.0f && IDCharacterOwner != nullptr)
	{
		const TArray<FOverlapInfo>& Overlaps = UpdatedPrimitive->GetOverlapInfos();

		if (Overlaps.Num() > 0)
		{
			FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(CMC_ApplyRepulsionForce));
			QueryParams.bReturnFaceIndex = false;
			QueryParams.bReturnPhysicalMaterial = false;

			float CapsuleRadius = 0.f;
			float CapsuleHalfHeight = 0.f;
			IDCharacterOwner->GetCapsuleComponent()->GetScaledCapsuleSize(CapsuleRadius, CapsuleHalfHeight);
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
				const float DistanceLater = (HitLoc - (BodyLocation + BodyVelocity * InDeltaSeconds)).SizeSquared2D();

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
//~ End Character Movement: Physics Interaction

//~ Begin Character Movement: Movement Modes
FVector UIDCMC_Base::GetCurrentCustomMovementModeVelocityForAI(float InDeltaSeconds) const
{
	if (MovementMode == MOVE_Custom)
	{
		switch (static_cast<EIDCustomMovementMode>(CustomMovementMode))
		{
			case EIDCustomMovementMode::Ladder:
				return GetCurrentLadderMovementVelocityForAI(InDeltaSeconds);
			case EIDCustomMovementMode::Cling:
				return FVector::ZeroVector;
			default:
				return FVector::ZeroVector;
		}
	}
	else
	{
		return FVector::ZeroVector;
	}
}

float UIDCMC_Base::GetMaxSpeed() const // UMovementComponent
{
	if (MovementMode == MOVE_Custom)
	{
		switch (static_cast<EIDCustomMovementMode>(CustomMovementMode))
		{
			case EIDCustomMovementMode::Ladder:
				return MaxLadderMovementSpeed;
			case EIDCustomMovementMode::Cling:
				return 0.0f;
			default:
				return 0.0f;
		}
	}
	else
	{
		return Super::GetMaxSpeed();
	}
}

float UIDCMC_Base::GetMaxBrakingDeceleration() const // UCharacterMovementComponent
{
	if (MovementMode == MOVE_Custom)
	{
		switch (static_cast<EIDCustomMovementMode>(CustomMovementMode))
		{
			case EIDCustomMovementMode::Ladder:
				return BrakingDecelerationLadder;
			case EIDCustomMovementMode::Cling:
				return 0.0f;
			default:
				return 0.0f;
		}
	}
	else
	{
		return Super::GetMaxBrakingDeceleration();
	}
}

void UIDCMC_Base::OnMovementModeChanged(EMovementMode InPreviousMovementMode, uint8 InPreviousCustomMode) // UCharacterMovementComponent
{
	if (!HasValidData())
	{
		return;
	}
	Super::OnMovementModeChanged(InPreviousMovementMode, InPreviousCustomMode);

	if (InPreviousCustomMode == static_cast<uint8>(EIDCustomMovementMode::Ladder))
	{
		//IDCharacterOwner->TryLeaveActiveLadder();
	}
	if (IsClinging() || IsOnLadder())
	{
		check(MovementMode == EMovementMode::MOVE_Custom);

		StopMovementKeepPathing();
		ClearAccumulatedForces();
		IDCharacterOwner->ResetJumpState();
	}
}

void UIDCMC_Base::ControlledCharacterMove(const FVector& InInputVector, float InDeltaSeconds) // UCharacterMovementComponent
{
	Super::ControlledCharacterMove(InInputVector, InDeltaSeconds);


}

void UIDCMC_Base::PhysCustom(float InDeltaSeconds, int32 InIterations) // UCharacterMovementComponent
{
	if (InDeltaSeconds < MIN_TICK_TIME)
	{
		return;
	}
	if (IsInVehicle())
	{
		return;
	}
	//RestorePreAdditiveRootMotionVelocity();

	if (IsOnLadder())
	{
		PhysLadder(InDeltaSeconds, InIterations);
	}
	else if (IsClinging())
	{
		PhysCling(InDeltaSeconds, InIterations);
	}
}
//~ End Character Movement: Movement Modes

//~ Begin Jump
bool UIDCMC_Base::CanAttemptJump() const // UCharacterMovementComponent
{
	if (MovementMode == EMovementMode::MOVE_Custom)
	{
		return IsJumpAllowed() && !IsInVehicle();
	}
	else
	{
		return Super::CanAttemptJump();
	}
}

bool UIDCMC_Base::DoJump(bool bInReplayingMoves, float InDeltaSeconds) // UCharacterMovementComponent
{
	if (Super::DoJump(bInReplayingMoves, InDeltaSeconds))
	{
		check(IDGameState);

		IDGameState->TryPlayDefaultCharacterStepSound(IDCharacterOwner, FName("Foot0"), 1.0f);

		return true;
	}
	return false;
}

void UIDCMC_Base::ProcessLanded(const FHitResult& InHitResult, float InRemainingTime, int32 InIterations) // UCharacterMovementComponent
{
	Super::ProcessLanded(InHitResult, InRemainingTime, InIterations);

	//UE_LOG(LogServer, Log, TEXT("Land VeloctyZ = %f"), LastUpdateVelocity.Z);

	float FallVelocity = -LastUpdateVelocity.Z;
	if (FallVelocity > 400.0f)
	{
		check(IDGameState);
		IDGameState->TryPlayDefaultCharacterStepSound(IDCharacterOwner, FName("Foot0"), (FallVelocity - 200.0f) / 1200.0f);
	}
}
//~ End Jump
	
//~ Begin Capsule
void UIDCMC_Base::LerpCapsuleHalfHeightTo(float InHalfHeight, float InSpeed)
{
	float CurrentHalfHeight = CharacterOwner->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
	if (CurrentHalfHeight == InHalfHeight)
	{
		return;
	}
	UWorld* World = GetWorld();
	check(World);

	LerpCapsuleHalfHeightTarget = InHalfHeight;
	LerpCapsuleHalfHeightSpeed = InSpeed;
	bool LerpCapsuleHalfHeightDirection = CurrentHalfHeight < InHalfHeight;

	LerpCapsuleHalfHeightLastTickTime = World->GetTimeSeconds();
	LerpCapsuleHalfHeightTickTimerHandle = World->GetTimerManager().SetTimerForNextTick(this, &UIDCMC_Base::LerpCapsuleHalfHeightTick);
}

void UIDCMC_Base::LerpCapsuleHalfHeightTick()
{
	UWorld* World = GetWorld();

	check(World);

	float DeltaSeconds = World->GetTimeSeconds() - LerpCapsuleHalfHeightLastTickTime;
	float DeltaHalfHeight = DeltaSeconds * LerpCapsuleHalfHeightSpeed;

	UCapsuleComponent* CapsuleComponent = IDCharacterOwner->GetCapsuleComponent();

	float CurrentHalfHeight = CapsuleComponent->GetUnscaledCapsuleHalfHeight();
	float NewHalfHeight = 0.0f;

	if (CurrentHalfHeight < LerpCapsuleHalfHeightTarget)
	{
		NewHalfHeight = FMath::Min(CurrentHalfHeight + DeltaHalfHeight, LerpCapsuleHalfHeightTarget);
	}
	else if (CurrentHalfHeight > LerpCapsuleHalfHeightTarget)
	{
		NewHalfHeight = FMath::Max(CurrentHalfHeight - DeltaHalfHeight, LerpCapsuleHalfHeightTarget);
	}
	else
	{
		return;
	}
	CapsuleComponent->SetCapsuleHalfHeight(NewHalfHeight);

	LerpCapsuleHalfHeightTickTimerHandle = World->GetTimerManager().SetTimerForNextTick(this, &UIDCMC_Base::LerpCapsuleHalfHeightTick);
}
//~ End Capsule
	
//~ Begin Impact
void UIDCMC_Base::HandleImpact(const FHitResult& InHitResult, float InTimeSlice, const FVector& InMoveDelta) // UMovementComponent
{
	Super::HandleImpact(InHitResult, InTimeSlice, InMoveDelta);

	check(IDGameState);

	EPhysicalSurface ImpactSurface = UGameplayStatics::GetSurfaceType(InHitResult);

	float ImpactVelocity = LastUpdateVelocity | InHitResult.ImpactNormal;

	UE_LOG(LogGameplay, Verbose, TEXT("UIDCMC_Base::HandleImpact() ImpactVelocity is %f"), ImpactVelocity);

	if (ImpactVelocity > ImpactFXVelocityThreshold)
	{
		IDGameState->Local_CreatePhysicsImpactFX(InHitResult.ImpactPoint, InHitResult.ImpactNormal.ToOrientationRotator(), ImpactSurface, ImpactVelocity);
	}
}
//~ End Impact

//~ Begin Velocity
void UIDCMC_Base::ApplyVelocityBraking(float InDeltaSeconds, float InFriction, float InBrakingDeceleration)
{
	Super::ApplyVelocityBraking(InDeltaSeconds, InFriction, InBrakingDeceleration);

	/*if (MovementMode == EMovementMode::MOVE_Custom)
	{
		Super::ApplyVelocityBraking(InDeltaSeconds, CurrentCustomFriction, InCurrentCustomBrakingDeceleration);
	}
	else
	{
		Super::ApplyVelocityBraking(InDeltaSeconds, InFriction, InBrakingDeceleration);
	}*/
}
//~ End Velocity

//~ Begin Navigation
void UIDCMC_Base::RequestPathMove(const FVector& InInput) // UNavMovementComponent
{
	Super::RequestPathMove(InInput);


}

void UIDCMC_Base::RequestDirectMove(const FVector& InInput, bool bInForceMaxSpeed) // UNavMovementComponent
{
	Super::RequestDirectMove(InInput, bInForceMaxSpeed);


}
//~ End Navigation

//~ Begin Vehicle
bool UIDCMC_Base::IsInVehicle() const
{
	return CustomMovementMode == static_cast<uint8>(EIDCustomMovementMode::InVehicle);
}
//~ End Vehicle

//~ Begin Ladder
bool UIDCMC_Base::IsOnLadder() const
{
	return CustomMovementMode == static_cast<uint8>(EIDCustomMovementMode::Ladder);
}

void UIDCMC_Base::ActivateLadderCooldown()
{
	bLadderOnCooldown = true;

	GetWorld()->GetTimerManager().SetTimer(LadderCooldownHandle, FTimerDelegate::CreateLambda([this]
	{
		bLadderOnCooldown = false;
	}), LadderCooldown, false);
}

void UIDCMC_Base::PhysLadder(float InDeltaSeconds, int32 InIterations)
{
	ALadder_Spline* ActiveLadder = IDCharacterOwner->GetActiveLadder();

	if (ActiveLadder == nullptr)
	{
		return;
	}
	FVector OldLocation = UpdatedComponent->GetComponentLocation();

	// Apply acceleration
	if (!HasAnimRootMotion() && !CurrentRootMotion.HasOverrideVelocity())
	{
		CalcVelocity(InDeltaSeconds, 0.0f, false, BrakingDecelerationLadder);
		checkf(!Velocity.ContainsNaN(), TEXT("PhysLadder: Velocity contains NaN after CalcVelocity (%s)\n%s"), *GetPathNameSafe(this), *Velocity.ToString());
	}
	ApplyRootMotionToVelocity(InDeltaSeconds);

	if (Velocity.IsNearlyZero(1e-3f))
	{
		return;
	}
	bool bHitLadderEnd = false;
	const FVector NewLocation = ActiveLadder->GetVelocityMovedAlongLadderLocation(OldLocation, InDeltaSeconds, Velocity, bHitLadderEnd);

	FHitResult Hit = FHitResult(1.0f);
	SafeMoveUpdatedComponent(NewLocation - OldLocation, UpdatedComponent->GetComponentQuat(), true, Hit);

	if (Hit.Time == 1.0f)
	{
		if (bHitLadderEnd)
		{
			IDCharacterOwner->OnHitLadderEndDelegate.Broadcast();
		}
	}
}

FVector UIDCMC_Base::GetCurrentLadderMovementVelocityForAI(float InDeltaSeconds) const
{
	ALadder_Spline* ActiveLadder = IDCharacterOwner->GetActiveLadder();

	if (ActiveLadder == nullptr)
	{
		return FVector::ZeroVector;
	}
	FVector OwnerLocation = UpdatedComponent->GetComponentLocation();
	FVector LadderDirection = ActiveLadder->GetLadderDirectionAtLocation(OwnerLocation);
	return LadderDirection * (bLadderMovementForwardForAI ? MaxLadderMovementSpeed : -MaxLadderMovementSpeed);
}
//~ End Ladder

//~ Begin Cling
bool UIDCMC_Base::IsClinging() const
{
	return CustomMovementMode == static_cast<uint32>(EIDCustomMovementMode::Cling);
}

bool UIDCMC_Base::CanCling(FAheadObstacleData& OutAheadObstacleData, float InCharacterToClingedClawsHeight, float InMaxDistanceToBringOnPlace)
{
	if (GetAheadObstacleData(OutAheadObstacleData, InCharacterToClingedClawsHeight))
	{
		if (!IDCharacterOwner->GetWorld()->LineTraceTestByChannel(IDCharacterOwner->GetActorLocation(), OutAheadObstacleData.OutClingedCharacterLocation, ECC_OnlyCharacterIgnore))
		{
			if (OutAheadObstacleData.OutClingedCharacterToGroundDistance > IDCharacterOwner->GetDefaultHalfHeight())
			{
				return (IDCharacterOwner->GetActorLocation() - OutAheadObstacleData.OutClingedCharacterLocation).SizeSquared() < InMaxDistanceToBringOnPlace * InMaxDistanceToBringOnPlace;
			}
		}
	}
	return false;
}

bool UIDCMC_Base::CanClimb(FAheadObstacleData& OutAheadObstacleData, bool& bNeedCrouchAfterCling, float InCharacterToClingedClawsHeight, float InMaxDistanceToBringOnPlace)
{
	bool bCanCling = CanCling(OutAheadObstacleData, InCharacterToClingedClawsHeight, InMaxDistanceToBringOnPlace);

	if (!OutAheadObstacleData.bObstacleFound)
	{
		return false;
	}
	if (bCanCling && !IsClinging())
	{
		return false;
	}
	float CapsuleHalfHeight = IDCharacterOwner->GetDefaultHalfHeight();
	bool bCanClimb = CapsuleHalfHeight <= OutAheadObstacleData.OutClearanceAboveObstacle && !OutAheadObstacleData.bHasCloseWallOnFoundLedge;

	if (!bCanCling)
	{
		float OwnerToClingedClaws = OutAheadObstacleData.OutClingedClawsLocation.Z - IDCharacterOwner->GetActorLocation().Z;

		if (OwnerToClingedClaws >= 0)
		{
			bCanClimb |= OwnerToClingedClaws < InCharacterToClingedClawsHeight;
		}
		else
		{
			bCanClimb |= (OutAheadObstacleData.OutStandOnCharacterLocation - IDCharacterOwner->GetActorLocation()).SizeSquared() < InMaxDistanceToBringOnPlace * InMaxDistanceToBringOnPlace;
		}
	}
	return bCanClimb;
}

//bool UIDCMC_Base::CanClimbOver(FAheadObstacleData& OutAheadObstacleData, float InCharacterToClingedClawsHeight)
//{
//	bool bNeedCrouchAfterClimb;
//
//	if (CanClimb(OutAheadObstacleData, bNeedCrouchAfterClimb, InCharacterToClingedClawsHeight))
//	{
//		return OutAheadObstacleData.bLedgeLengthLessCapsuleRadius;
//	}
//	return false;
//}

void UIDCMC_Base::SetClingInput(float InForwardValue, float InRightValue)
{
	ClingInputForwardValue = InForwardValue;
	ClingInputRightValue = InRightValue;
}

void UIDCMC_Base::PhysCling(float InDeltaSeconds, int32 InIterations)
{

}

bool UIDCMC_Base::GetAheadObstacleData(FAheadObstacleData& OutAheadObstacleData, float InCharacterToClingedClawsHeight)
{
	OutAheadObstacleData = FAheadObstacleData();

	UCapsuleComponent* CapsuleComponent = IDCharacterOwner->GetCapsuleComponent();

	float CapsuleRadius = CapsuleComponent->GetScaledCapsuleRadius();
	float CapsuleHalfHeight = CapsuleComponent->GetScaledCapsuleHalfHeight();

	UCharacterMovementComponent* BaseCMC = IDCharacterOwner->GetCharacterMovement();

	FVector ViewLocation = IDCharacterOwner->GetViewLocation();
	FVector ViewDirection2D = CapsuleComponent->GetForwardVector();

	UWorld* World = IDCharacterOwner->GetWorld();

	TArray<AActor*> ArrayWithCharacter;
	ArrayWithCharacter.Add(IDCharacterOwner);

	TArray<AActor*> IgnoreObstacleArray;

	FHitResult FirstHitResult;
	FHitResult HitResult;

	FVector Start = IDCharacterOwner->GetActorLocation();
	Start.Z += ((InCharacterToClingedClawsHeight - CapsuleHalfHeight) / 2) + 20.0f;

	FVector End = ViewDirection2D * (BaseCMC->Velocity.Size() * 0.5f + 20.0f) + Start;

#if WITH_EDITORONLY_DATA
	EDrawDebugTrace::Type DrawDebugTrace = bDrawClingDebug ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None;
#else
	EDrawDebugTrace::Type DrawDebugTrace = EDrawDebugTrace::None;
#endif // WITH_EDITORONLY_DATA
	if (UKismetSystemLibrary::CapsuleTraceSingle(World, Start, End, CapsuleRadius, (InCharacterToClingedClawsHeight + CapsuleHalfHeight + 60.0f) / 2, TraceTypeQuery_OnlyCharacterIgnore, false, ArrayWithCharacter, DrawDebugTrace, HitResult, true))
	{
		OutAheadObstacleData.bObstacleFound = true;

		FirstHitResult = HitResult;
		IgnoreObstacleArray.Add(FirstHitResult.GetActor());
		OutAheadObstacleData.OutDirectionToObstacle = -FirstHitResult.ImpactNormal;

		Start = FirstHitResult.ImpactNormal * -5.0f + FirstHitResult.ImpactPoint;
		End = Start + FVector(0.0f, 0.0f, 3000.0f);

	AnotherOne:

		if (UKismetSystemLibrary::LineTraceSingle(World, Start, End, TraceTypeQuery_OnlyCharacterIgnore, false, IgnoreObstacleArray, EDrawDebugTrace::None, HitResult, true))
		{
			if (World->LineTraceTestByChannel(HitResult.ImpactPoint, HitResult.ImpactPoint + FVector(0.0f, 0.0f, -10.0f), ECC_OnlyCharacterIgnore))
			{
				IgnoreObstacleArray.Add(HitResult.GetActor());
				goto AnotherOne;
			}
			else
			{
				End = Start;
				Start = HitResult.ImpactPoint;
			}
		}
		else
		{
			End = Start;
			Start += FVector(0.0f, 0.0f, 3000.0f);
		}
		if (World->LineTraceSingleByChannel(HitResult, Start, End, ECC_OnlyCharacterIgnore))
		{
			OutAheadObstacleData.OutClingedClawsLocation = HitResult.ImpactPoint;
			OutAheadObstacleData.OutClingedCharacterLocation = FirstHitResult.ImpactNormal * CapsuleRadius + FirstHitResult.ImpactPoint;
			OutAheadObstacleData.OutClingedCharacterLocation.Z = OutAheadObstacleData.OutClingedClawsLocation.Z - InCharacterToClingedClawsHeight;
			OutAheadObstacleData.OutClearanceAboveObstacle = Start.Z - OutAheadObstacleData.OutClingedClawsLocation.Z;
		}
		Start = OutAheadObstacleData.OutClingedClawsLocation + FVector(0.0f, 0.0f, 20.0f);
		End = FirstHitResult.ImpactNormal * -CapsuleRadius + Start;

		OutAheadObstacleData.bHasCloseWallOnFoundLedge = World->LineTraceTestByChannel(Start, End, ECC_OnlyCharacterIgnore);
		OutAheadObstacleData.OutStandOnCharacterLocation = FirstHitResult.ImpactNormal * -CapsuleRadius + OutAheadObstacleData.OutClingedClawsLocation + FVector(0.0f, 0.0f, CapsuleHalfHeight);

		Start = End;
		End = Start + FVector(0.0f, 0.0f, -40.0f);

		OutAheadObstacleData.bLedgeDepthLessCapsuleRadius = OutAheadObstacleData.bHasCloseWallOnFoundLedge ? true : !World->LineTraceTestByChannel(Start, End, ECC_OnlyCharacterIgnore);

		Start = OutAheadObstacleData.OutClingedCharacterLocation;
		Start.Z = OutAheadObstacleData.OutClingedClawsLocation.Z;
		End = Start + FVector(0.0f, 0.0f, -3000.f);

		if (World->LineTraceSingleByChannel(HitResult, Start, End, ECC_OnlyCharacterIgnore))
		{
			OutAheadObstacleData.OutClingedCharacterToGroundDistance = OutAheadObstacleData.OutClingedCharacterLocation.Z - HitResult.ImpactPoint.Z;
		}
		else
		{
			OutAheadObstacleData.OutClingedCharacterToGroundDistance = 10e6;
		}
#if WITH_EDITORONLY_DATA
		if (bDrawClingDebug)
		{
			DrawDebugBox(World, OutAheadObstacleData.OutClingedCharacterLocation, FVector(CapsuleRadius, CapsuleRadius, CapsuleHalfHeight), FirstHitResult.ImpactNormal.ToOrientationQuat(), FColor(255, 0, 234), false, 10.0f, 0, 15.0f);
			DrawDebugBox(World, OutAheadObstacleData.OutClingedClawsLocation, FVector(3.0f, 40.0f, 3.0f), FirstHitResult.ImpactNormal.ToOrientationQuat(), FColor::Yellow, false, 10.0f, 0, 15.0f);
			DrawDebugBox(World, OutAheadObstacleData.OutStandOnCharacterLocation, FVector(CapsuleRadius, CapsuleRadius, CapsuleHalfHeight), FirstHitResult.ImpactNormal.ToOrientationQuat(), FColor::Green, false, 10.0f, 0, 15.0f);
		}
#endif // WITH_EDITORONLY_DATA
		return true;
	}
	else
	{
		OutAheadObstacleData.bObstacleFound = false;
		return false;
	}
}

void UIDCMC_Base::ProcessCling(float InDeltaSeconds)
{
	float RelativeForwardValue = FVector::DotProduct({ ClingInputForwardValue, 0.0f, 0.0f }, UpdatedComponent->GetForwardVector());
	float RelativeRightValue = FVector::DotProduct({ 0.0f, ClingInputRightValue, 0.0f }, UpdatedComponent->GetRightVector());

	if (RelativeForwardValue != 0.0f)
	{


		RelativeForwardValue = 0.0f;
	}
	if (RelativeRightValue != 0.0f)
	{
		UWorld* World = GetWorld();
		check(World);

		FVector OwnerLocation = UpdatedComponent->GetComponentLocation();

		FVector ForwardVector = UpdatedComponent->GetForwardVector();
		FVector RightVector = UpdatedComponent->GetRightVector();

		float CapsuleRadius = IDCharacterOwner->GetCapsuleComponent()->GetScaledCapsuleRadius();

		FHitResult HitResult;
		TArray<AActor*> ActorsToIgnore;

		FVector Start = OwnerLocation;
		FVector End = ForwardVector * (CapsuleRadius + 1.0f) + Start;

		FVector ClingedClawsLocation;

		bool bIsWallAhead = World->LineTraceSingleByChannel(HitResult, Start, End, ECC_OnlyCharacterIgnore);

		Start = End;
		End = Start + FVector(0.0f, 0.0f, 500.0f);

		if (!bIsWallAhead)
		{
			World->LineTraceSingleByChannel(HitResult, Start, End, ECC_OnlyCharacterIgnore);
		}
		ActorsToIgnore.Add(HitResult.GetActor());

	AnotherOne:

		if (UKismetSystemLibrary::LineTraceSingle(World, Start, End, TraceTypeQuery_OnlyCharacterIgnore, false, ActorsToIgnore, EDrawDebugTrace::None, HitResult, true))
		{
			if (World->LineTraceTestByChannel(HitResult.ImpactPoint, HitResult.ImpactPoint + FVector(0.0f, 0.0f, -10.0f), ECC_OnlyCharacterIgnore))
			{
				ActorsToIgnore.Add(HitResult.GetActor());

				goto AnotherOne;
			}
			else End = HitResult.ImpactPoint;
		}
		if (World->LineTraceSingleByChannel(HitResult, End, Start, ECC_OnlyCharacterIgnore))
		{
			ClingedClawsLocation = HitResult.ImpactPoint;
		}
		else
		{
			check(!HitResult.bBlockingHit); // Character Clinged on air or some other bad

			return;
		}
		FVector NewOwnerLocation = FVector::ZeroVector;
		FRotator NewRotation = UpdatedComponent->GetComponentRotation();

		Start = FVector(OwnerLocation.X, OwnerLocation.Y, ClingedClawsLocation.Z - 1.0f);
		End = RelativeRightValue * RightVector * (CapsuleRadius + 10.0f) + Start;

		TArray<AActor*> EmptyArray;

		if (!UKismetSystemLibrary::CapsuleTraceSingle(World, Start, End, (CapsuleRadius - 5.0f), 0.05f, TraceTypeQuery_OnlyCharacterIgnore, false, EmptyArray, EDrawDebugTrace::None, HitResult, true, FLinearColor::Red, FLinearColor::Green, 15.0f))
		{
			Start = RelativeRightValue * RightVector * (CapsuleRadius + 1.0f) + ClingedClawsLocation + FVector(0.0f, 0.0f, 1.0f);
			End = Start + FVector(0.0f, 0.0f, -5.0f);

			if (World->LineTraceTestByChannel(Start, End, ECC_OnlyCharacterIgnore))
			{
				NewOwnerLocation = GetActorLocation() + RightVector * RelativeRightValue * ClingedMovementHorizontalSpeed * InDeltaSeconds;
			}
			else
			{
				End = ClingedClawsLocation + FVector(0.0f, 0.0f, -1.0f);
				Start = RelativeRightValue * RightVector * (CapsuleRadius * 2.5f) + End;

				if (UKismetSystemLibrary::CapsuleTraceSingle(World, Start, End, (CapsuleRadius * 0.5f), 0.05f, TraceTypeQuery_OnlyCharacterIgnore, false, EmptyArray, EDrawDebugTrace::None, HitResult, true, FLinearColor::Red, FLinearColor::Green, 15.0f))
				{
					HitResult.ImpactNormal.Z = 0.0f;
					HitResult.ImpactNormal.Normalize();

					NewOwnerLocation = HitResult.ImpactNormal * CapsuleRadius + HitResult.ImpactPoint;
					NewRotation = (-HitResult.ImpactNormal).Rotation();

					FVector ParallelToNextLedgeVector = FRotator(0.0f, (-RelativeRightValue * 90.0f), 0.0f).RotateVector(HitResult.ImpactNormal);
					NewOwnerLocation += ParallelToNextLedgeVector * CapsuleRadius;

					if (!World->LineTraceTestByChannel(NewOwnerLocation, -HitResult.ImpactNormal * (CapsuleRadius + 5.0f) + NewOwnerLocation, ECC_OnlyCharacterIgnore))
					{
						NewOwnerLocation += ParallelToNextLedgeVector * -CapsuleRadius;
					}
					NewOwnerLocation.Z = OwnerLocation.Z;
				}
			}
		}
		else
		{
			HitResult.ImpactNormal.Z = 0.0f;
			HitResult.ImpactNormal.Normalize();

			NewOwnerLocation = HitResult.ImpactNormal * CapsuleRadius + HitResult.ImpactPoint;
			NewRotation = (-HitResult.ImpactNormal).Rotation();
			NewOwnerLocation.Z = OwnerLocation.Z;
		}
		UpdatedComponent->SetWorldLocationAndRotation(NewOwnerLocation, NewRotation);
		RelativeRightValue = 0.0f;
	}
}
//~ End Cling
