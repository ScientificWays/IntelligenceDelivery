// Scientific Ways

#include "Gameplay/Characters/IDCMC_Base.h"

//#include "Gameplay/Types_Gameplay.h"
#include "Gameplay/Characters/IDCharacter_Base.h"

#include "Framework/IDGameState.h"

#include "Mapping/Ladder_Spline.h"

UIDCMC_Base::UIDCMC_Base()
{
	//FMovementProperties& MovementProperties = GetNavAgentPropertiesRef();
	NavAgentProps.bCanCrouch = true;

	SetWalkableFloorAngle(50.0f);
	
//~ Begin Character Movement: Physics Interaction
	RepulsionForce = 2000.0f;
	RepulsionCharacterScale = 0.1f;
//~ End Character Movement: Physics Interaction
	
//~ Begin Impact
	ImpactFXVelocityThreshold = 200.0f;
//~ End Impact

//~ Begin Ladder
	LadderMovementVerticalSpeed = 400.0f;
	LadderMovementHorizontalSpeed = 300.0f;
	LadderJumpOffVelocity = 200.0f;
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
//~ End Initialize
	
//~ Begin Tick
void UIDCMC_Base::TickComponent(float InDeltaTime, ELevelTick InTickType, FActorComponentTickFunction* InTickFunction) // UActorComponent
{
	Super::TickComponent(InDeltaTime, InTickType, InTickFunction);

	if (IsOnLadder())
	{
		ProcessLadder(InDeltaTime);
	}
	else if (IsClinging())
	{
		ProcessCling(InDeltaTime);
	}
}
//~ End Tick

//~ Begin Character Movement: Physics Interaction
void UIDCMC_Base::ApplyRepulsionForce(float InDeltaTime) // UCharacterMovementComponent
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
//~ End Character Movement: Physics Interaction

//~ Begin Movement
void UIDCMC_Base::OnMovementModeChanged(EMovementMode InPreviousMovementMode, uint8 InPreviousCustomMode) // UCharacterMovementComponent
{
	Super::OnMovementModeChanged(InPreviousMovementMode, InPreviousCustomMode);

	if (!HasValidData())
	{
		return;
	}
	if (IsClinging() || IsOnLadder())
	{
		check(MovementMode == EMovementMode::MOVE_Custom);

		StopMovementKeepPathing();
		ClearAccumulatedForces();
		IDCharacterOwner->ResetJumpState();
	}
}

/*void UIDCMC_Base::PerformMovement(float InDeltaSeconds) // UCharacterMovementComponent
{
	if (!HasValidData())
	{
		return;
	}
	if (IsClinging())
	{
		PerfrormClinging(InDeltaSeconds);
	}
	else
	{
		Super::PerformMovement(InDeltaSeconds);
	}
}*/
//~ End Movement

//~ Begin Jump
bool UIDCMC_Base::CanAttemptJump() const // UCharacterMovementComponent
{
	if (MovementMode == EMovementMode::MOVE_Custom)
	{
		EIDCustomMovementMode IDCustomMovementMode = static_cast<EIDCustomMovementMode>(CustomMovementMode);

		return IsJumpAllowed() && (IDCustomMovementMode == EIDCustomMovementMode::Cling || IDCustomMovementMode == EIDCustomMovementMode::Ladder);
	}
	else
	{
		return Super::CanAttemptJump();
	}
	return false;
}

bool UIDCMC_Base::DoJump(bool bReplayingMoves) // UCharacterMovementComponent
{
	if (Super::DoJump(bReplayingMoves))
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

	check(IDGameState);

	//UE_LOG(LogServer, Log, TEXT("Land VeloctyZ = %f"), LastUpdateVelocity.Z);

	float FallVelocity = -LastUpdateVelocity.Z;

	if (FallVelocity > 400.0f)
	{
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

	float DeltaTime = World->GetTimeSeconds() - LerpCapsuleHalfHeightLastTickTime;
	float DeltaHalfHeight = DeltaTime * LerpCapsuleHalfHeightSpeed;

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

	float ImpactVelocity = LastUpdateVelocity.Size();

	//UE_LOG(LogServer, Log, TEXT("ImpactVelocity is %f"), ImpactVelocity);

	if (ImpactVelocity > ImpactFXVelocityThreshold)
	{
		IDGameState->Local_CreatePhysicsImpactFX(InHitResult.ImpactPoint, InHitResult.ImpactNormal.ToOrientationRotator(), ImpactSurface, ImpactVelocity);
	}
}
//~ End Impact

//~ Begin Velocity
void UIDCMC_Base::ApplyVelocityBraking(float InDeltaTime, float InFriction, float InBrakingDeceleration)
{
	Super::ApplyVelocityBraking(InDeltaTime, InFriction, InBrakingDeceleration);

	/*if (MovementMode == EMovementMode::MOVE_Custom)
	{
		Super::ApplyVelocityBraking(InDeltaTime, CurrentCustomFriction, InCurrentCustomBrakingDeceleration);
	}
	else
	{
		Super::ApplyVelocityBraking(InDeltaTime, InFriction, InBrakingDeceleration);
	}*/
}
//~ End Velocity

//~ Begin Ladder
bool UIDCMC_Base::IsOnLadder() const
{
	return CustomMovementMode == static_cast<uint32>(EIDCustomMovementMode::Ladder);
}

void UIDCMC_Base::SetLadderInput(float InForwardValue, float InRightValue)
{
	LadderInputForwardValue = InForwardValue;
	LadderInputRightValue = InRightValue;
}

void UIDCMC_Base::ProcessLadder(float InDeltaTime)
{
	ALadder_Spline* ActiveLadder = IDCharacterOwner->GetActiveLadder();

	if (ActiveLadder == nullptr)
	{
		return;
	}
	if (LadderInputForwardValue != 0.0f || LadderInputRightValue != 0.0f)
	{
		FVector NewLocation = ActiveLadder->ProcessCharacterLocation(IDCharacterOwner, InDeltaTime, LadderInputForwardValue * LadderMovementVerticalSpeed, LadderInputRightValue * LadderMovementHorizontalSpeed);
		UpdatedComponent->SetWorldLocation(NewLocation);

		LadderInputForwardValue = 0.0f;
		LadderInputRightValue = 0.0f;
	}
}
//~ End Ladder

//~ Begin Cling
bool UIDCMC_Base::IsClinging() const
{
	return CustomMovementMode == static_cast<uint32>(EIDCustomMovementMode::Cling);
}

void UIDCMC_Base::SetClingInput(float InForwardValue, float InRightValue)
{
	ClingInputForwardValue = InForwardValue;
	ClingInputRightValue = InRightValue;
}

void UIDCMC_Base::ProcessCling(float InDeltaTime)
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
		FVector NewOwnerLocation;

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
				NewOwnerLocation = GetActorLocation() + RightVector * RelativeRightValue * ClingedMovementHorizontalSpeed * InDeltaTime;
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
