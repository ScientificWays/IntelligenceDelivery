// Scientific Ways

#include "AI/IDAIController.h"

#include "AI/IDPFC_Base.h"
#include "AI/IDCrowdManager.h"
#include "AI/IDAIPerceptionComponent.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDPlayerState.h"

#include "Interfaces/PawnInterface.h"

#include "Mapping/AIHint.h"

AIDAIController::AIDAIController(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.SetDefaultSubobjectClass<UIDPFC_Base>(TEXT("PathFollowingComponent")))
{
	bWantsPlayerState = true;

	BasePFC = Cast<UIDPFC_Base>(GetPathFollowingComponent());
	BasePFC->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::Good);

	IDAIPerceptionComponent = CreateDefaultSubobject<UIDAIPerceptionComponent>("IDAIPerceptionComponent");
	SetPerceptionComponent(*IDAIPerceptionComponent);

	FocusInterpSpeed = 50.0f;

	FirearmShootDelay = 0.2f;
	FirearmShootDuration = 1.0f;
}

//~ Begin Initialize
void AIDAIController::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	UpdateAIDisabled();
}

void AIDAIController::BeginPlay() // AActor
{
	Super::BeginPlay();

	//CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));
}

void AIDAIController::Tick(float InDeltaSeconds) // AActor
{
	Super::Tick(InDeltaSeconds);


}
//~ End Initialize

//~ Begin Pawn
void AIDAIController::OnPossess(APawn* InPawn) // AController
{
	if (InPawn == GetPawn())
	{
		UE_LOG(LogServer, Log, TEXT("%s AIDAIController::OnPossess() Trying to possess pawn %s twice! Ignoring."), *GetName(), *InPawn->GetName());
		return;
	}
	Super::OnPossess(InPawn);

	if (TScriptInterface<IPawnInterface> PawnInterface = GetPawn())
	{
		for (const FName& SampleState : StateSet)
		{
			PawnInterface->NotifyAIStateStart(SampleState, true);
		}
	}
	IDAIPerceptionComponent->RequestStimuliListenerUpdate();
}

void AIDAIController::OnUnPossess() // AController
{
	TryUnOccupyCurrentAIHint();

	if (TScriptInterface<IPawnInterface> PawnInterface = GetPawn())
	{
		for (const FName& SampleState : StateSet)
		{
			PawnInterface->NotifyAIStateEnd(SampleState, true);
		}
	}
	Super::OnUnPossess();
}

void AIDAIController::PawnPendingDestroy(APawn* InPawn) // AController
{
	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
	
	if (IDGameMode && IDGameMode->K2_ShouldDestroyAIControllerWhenPawnDestroyed(this, InPawn))
	{
		Destroy();
	}
	else
	{
		Super::PawnPendingDestroy(InPawn);
	}
}
//~ End Pawn

//~ Begin Blackboard
bool AIDAIController::InitializeBlackboard(UBlackboardComponent& InBlackboardComponent, UBlackboardData& InBlackboardAsset) // AAIController
{
	if (Super::InitializeBlackboard(InBlackboardComponent, InBlackboardAsset))
	{
		InBlackboardComponent.SetValueAsFloat(GET_MEMBER_NAME_CHECKED(ThisClass, FirearmShootDelay), FirearmShootDelay);
		InBlackboardComponent.SetValueAsFloat(GET_MEMBER_NAME_CHECKED(ThisClass, FirearmShootDuration), FirearmShootDuration);
		return true;
	}
	return false;
}
//~ End Blackboard

//~ Begin View
void AIDAIController::ClearAllFocuses()
{
	for (FFocusKnowledge::FFocusItem& SamplePriority : FocusInformation.Priorities)
	{
		SamplePriority.Actor = nullptr;
		SamplePriority.Position = FAISystem::InvalidLocation;
	}
}

FVector AIDAIController::GetFocalPointOnActor(const AActor* InActor) const // AAIController
{
	return InActor ? InActor->GetTargetLocation(const_cast<AIDAIController*>(this)) : FAISystem::InvalidLocation;
}

void AIDAIController::UpdateControlRotation(float InDeltaSeconds, bool bInUpdatePawn) // AAIController
{
	APawn* OwnerPawn = GetPawn();

	if (OwnerPawn)
	{
		FRotator NewControlRotation = GetControlRotation();

		if (ControlRotationBlockSet.IsEmpty())
		{
			const FVector FocalPoint = GetFocalPoint();

			if (FAISystem::IsValidLocation(FocalPoint))
			{
				FQuat CurrentQuat = GetControlRotation().Quaternion();
				FQuat TargetQuat = (FocalPoint - OwnerPawn->GetPawnViewLocation()).ToOrientationQuat();

				if (!CurrentQuat.Equals(TargetQuat, 1e-3f))
				{
					NewControlRotation = FQuat::Slerp(CurrentQuat, TargetQuat, FMath::Min(FocusInterpSpeed * InDeltaSeconds, 1.0f)).Rotator();
					SetControlRotation(NewControlRotation);
				}
			}
			else if (bSetControlRotationFromPawnOrientation)
			{
				NewControlRotation = OwnerPawn->GetActorRotation();
				SetControlRotation(NewControlRotation);
			}
		}
		if (bInUpdatePawn)
		{
			const FRotator CurrentPawnRotation = OwnerPawn->GetActorRotation();

			if (!CurrentPawnRotation.Equals(NewControlRotation, 1e-3f))
			{
				OwnerPawn->FaceRotation(NewControlRotation, InDeltaSeconds);
			}
		}
	}
}
//~ End View

//~ Begin Team
const FTeamIdentity& AIDAIController::GetTeamIdentity() const // ITeamInterface
{
	if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
	{
		return IDPlayerState->GetTeamIdentity();
	}
	else if (TScriptInterface<ITeamInterface> PawnTeamInterface = GetPawn())
	{
		return PawnTeamInterface->GetTeamIdentity();
	}
	else
	{
		return FTeamIdentity::None;
	}
}

void AIDAIController::SetTeamIdentity(const FTeamIdentity& InTeamIdentity) // ITeamInderface
{
	if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
	{
		IDPlayerState->SetTeamIdentity(InTeamIdentity);
	}
	else if (TScriptInterface<ITeamInterface> PawnTeamInterface = GetPawn())
	{
		return PawnTeamInterface->SetTeamIdentity(InTeamIdentity);
	}
}
//~ End Team

//~ Begin State
void AIDAIController::NotifyAIStateStart(const FName& InStateName)
{
	StateSet.Add(InStateName);
	K2_OnAIStateStart(InStateName);

	if (TScriptInterface<IPawnInterface> PawnInterface = GetPawn())
	{
		PawnInterface->NotifyAIStateStart(InStateName, false);
	}
}

void AIDAIController::NotifyAIStateEnd(const FName& InStateName)
{
	StateSet.Remove(InStateName);
	K2_OnAIStateEnd(InStateName);

	if (TScriptInterface<IPawnInterface> PawnInterface = GetPawn())
	{
		PawnInterface->NotifyAIStateEnd(InStateName, false);
	}
}
//~ End State

//~ Begin Hints
void AIDAIController::TryOccupyAIHint(AAIHint* InHint)
{
	if (InHint == nullptr)
	{
		return;
	}
	TryUnOccupyCurrentAIHint();

	OccupiedAIHint = InHint;
	OccupiedAIHint->HandleOccupied(this);
}

void AIDAIController::TryUnOccupyCurrentAIHint()
{
	if (OccupiedAIHint)
	{
		OccupiedAIHint->HandleUnOccupied(this);
		OccupiedAIHint = nullptr;
	}
}
//~ End Hints

//~ Begin Debug
void AIDAIController::UpdateAIDisabled()
{
	if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
	{
		if (BrainComponent)
		{
			bAIDisabled = IDGameMode->IsAIDisabled();

			if (bAIDisabled)
			{
				BrainComponent->PauseLogic(TEXT("Pause from AIDAIController::UpdateAIDisabled()"));
			}
			else
			{
				BrainComponent->ResumeLogic(TEXT("Resume from AIDAIController::UpdateAIDisabled()"));
			}
		}
		else
		{
			UE_LOG(LogServer, Log, TEXT("AIDAIController::UpdateAIDisabled() BrainComponent is nullptr!"));
		}
	}
	else
	{
		UE_LOG(LogServer, Log, TEXT("AIDAIController::UpdateAIDisabled() IDGameMode is nullptr!"));
	}
}
//~ End Debug

/*bool AIDAIController::CanShoot()
{
	UWorld* World = GetWorld();
	APawn* OwnerPawn = GetPawn();

	FVector Start = OwnerPawn->GetPawnViewLocation();
	FRotator ViewDirection = GetControlRotation();
	ViewDirection.Yaw -= 10.f;
	FVector End;

	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(OwnerPawn);
	FHitResult HitResult;

	for (int32 i = 0; i <= 10; i++)
	{
		End = Start + ViewDirection.Vector() * 10000.f;

		if (UKismetSystemLibrary::LineTraceSingle(World, Start, End, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, ActorsToIgnore, EDrawDebugTrace::Type::None, HitResult, true))
		{
			if (APawn* HitPawn = Cast<APawn>(HitResult.GetActor()))
			{
				//DrawDebugBox(GetWorld(), HitResult.ImpactPoint, FVector(3, 3, 3), FColor::Green, false, 1.f, 1, 2);

				if (HitPawn != OwnerPawn && IsFriendly(HitPawn)) return false;
			}
		}
		ViewDirection.Yaw += 2.f;
	}
	float FalseRadius = 100.f;

	for (int32 i = 0; i <= 8; i++)
	{
		End = Start + FRotator(0.f, i * 45.f, 0.f).RotateVector(ViewDirection.Vector() * FalseRadius);

		if (UKismetSystemLibrary::LineTraceSingle(World, Start, End, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, ActorsToIgnore, EDrawDebugTrace::Type::None, HitResult, true))
		{
			if (APawn* HitPawn = Cast<APawn>(HitResult.GetActor()))
			{
				if (HitPawn != OwnerPawn && IsFriendly(HitPawn)) return false;
			}
		}
	}
	return true;
}*/
