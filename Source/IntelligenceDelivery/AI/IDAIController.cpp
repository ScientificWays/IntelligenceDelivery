// Scientific Ways

#include "AI/IDAIController.h"

#include "AI/Types_AI.h"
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

	InteractFailedActorResetTime = 15.0f;

	bNoPerceptionAutoDestroyPawn = false;
	NoPerceptionCounter = 0;
	NoPerceptionCounterMax = 2;
	NoPerceptionCheckTimeMinMax = { 15.0f, 20.0f };

	FocusInterpSpeed = 50.0f;

	DefaultFirearmShootDelay = 0.2f;
	DefaultFirearmShootDuration = 1.0f;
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

	if (bNoPerceptionAutoDestroyPawnTick)
	{
		NoPerceptionAutoDestroyPawnTick(InDeltaSeconds);
	}
}
//~ End Initialize

//~ Begin Interact
int32 AIDAIController::CheckInteractTraceFailedNumFor(AActor* InTargetActor) const
{
	if (const int32* FailedNum = InteractFailedActorMap.Find(InTargetActor))
	{
		return *FailedNum;
	}
	return 0;
}

void AIDAIController::HandlePawnInteractTraceFailed()
{
	if (AActor* TargetActor = Cast<AActor>(Blackboard->GetValueAsObject(FIDBlackboard::KeyInteractActor)))
	{
		TWeakObjectPtr<AActor> WeakTargetActor = TargetActor;
		++InteractFailedActorMap.FindOrAdd(WeakTargetActor);

		FTimerHandle TimerHandle;
		TWeakObjectPtr<AIDAIController> WeakThis = this;
		GetWorldTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateLambda([WeakThis, WeakTargetActor]
		{
			if (AIDAIController* RawThis = WeakThis.Get())
			{
				if (int32* FailedNum = RawThis->InteractFailedActorMap.Find(WeakTargetActor))
				{
					if (--(*FailedNum) <= 0)
					{
						RawThis->InteractFailedActorMap.Remove(WeakTargetActor);
					}
				}
			}
		}), InteractFailedActorResetTime, false);
	}
}
//~ End Interact

//~ Begin Pawn
void AIDAIController::OnPossess(APawn* InPawn) // AController
{
	if (InPawn == GetPawn())
	{
		ensure(false);
		UE_LOG(LogServer, Log, TEXT("%s AIDAIController::OnPossess() Trying to possess pawn %s twice! Ignoring."), *GetName(), *InPawn->GetName());
		return;
	}
	Super::OnPossess(InPawn);

	if (bNoPerceptionAutoDestroyPawn)
	{
		NoPerceptionCounter = 0;
		bNoPerceptionAutoDestroyPawnTick = true;
		NoPerceptionCheckTimeLeft = FMath::RandRange(NoPerceptionCheckTimeMinMax.X, NoPerceptionCheckTimeMinMax.Y);
	}
	if (IPawnInterface* PawnInterface = GetPawn<IPawnInterface>())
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

	if (IPawnInterface* PawnInterface = GetPawn<IPawnInterface>())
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
	
	if (IDGameMode && IDGameMode->BP_ShouldDestroyAIControllerWhenPawnDestroyed(this, InPawn))
	{
		Destroy();
	}
	else
	{
		Super::PawnPendingDestroy(InPawn);
	}
}

void AIDAIController::NoPerceptionAutoDestroyPawnTick(float InDeltaSeconds)
{
	APawn* ControlledPawn = GetPawn();

	if (ControlledPawn == nullptr)
	{
		return;
	}
	NoPerceptionCheckTimeLeft -= InDeltaSeconds;
	
	if (NoPerceptionCheckTimeLeft > 0.0f)
	{

	}
	else
	{
		if (BP_NoPerceptionAutoDestroyPawnCheck())
		{
			++NoPerceptionCounter;
			if (NoPerceptionCounter >= NoPerceptionCounterMax)
			{
				NoPerceptionCounter = 0;

				if (IPawnInterface* PawnInterface = Cast<IPawnInterface>(ControlledPawn))
				{
					PawnInterface->Kill();
				}
				else
				{
					ControlledPawn->Destroy();
				}
				bNoPerceptionAutoDestroyPawnTick = false;
			}
		}
		else
		{
			NoPerceptionCounter = 0;
		}
		NoPerceptionCheckTimeLeft = FMath::RandRange(NoPerceptionCheckTimeMinMax.X, NoPerceptionCheckTimeMinMax.Y);
	}
}

bool AIDAIController::BP_NoPerceptionAutoDestroyPawnCheck_Implementation() const
{
	return IDAIPerceptionComponent ? !IDAIPerceptionComponent->HasAnyCurrentlyPerceivedActors() : false;
}
//~ End Pawn

//~ Begin Blackboard
bool AIDAIController::InitializeBlackboard(UBlackboardComponent& InBlackboardComponent, UBlackboardData& InBlackboardAsset) // AAIController
{
	if (Super::InitializeBlackboard(InBlackboardComponent, InBlackboardAsset))
	{
		UpdateFirearmShootDelay(DefaultFirearmShootDelay);
		UpdateFirearmShootDuration(DefaultFirearmShootDuration);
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
	if (APawn* ControlledPawn = GetPawn())
	{
		FRotator NewControlRotation = GetControlRotation();

		if (ControlRotationBlockSet.IsEmpty())
		{
			const FVector FocalPoint = GetFocalPoint();

			if (FAISystem::IsValidLocation(FocalPoint))
			{
				FQuat CurrentQuat = GetControlRotation().Quaternion();
				FQuat TargetQuat = (FocalPoint - ControlledPawn->GetPawnViewLocation()).ToOrientationQuat();

				if (!CurrentQuat.Equals(TargetQuat, 1e-3f))
				{
					NewControlRotation = FQuat::Slerp(CurrentQuat, TargetQuat, FMath::Min(FocusInterpSpeed * InDeltaSeconds, 1.0f)).Rotator();
					SetControlRotation(NewControlRotation);
				}
			}
			else if (bSetControlRotationFromPawnOrientation)
			{
				NewControlRotation = ControlledPawn->GetActorRotation();
				SetControlRotation(NewControlRotation);
			}
		}
		if (bInUpdatePawn)
		{
			const FRotator CurrentPawnRotation = ControlledPawn->GetActorRotation();

			if (!CurrentPawnRotation.Equals(NewControlRotation, 1e-3f))
			{
				ControlledPawn->FaceRotation(NewControlRotation, InDeltaSeconds);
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
	else if (ITeamInterface* PawnTeamInterface = GetPawn<ITeamInterface>())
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
	else if (ITeamInterface* PawnTeamInterface = GetPawn<ITeamInterface>())
	{
		return PawnTeamInterface->SetTeamIdentity(InTeamIdentity);
	}
}
//~ End Team

//~ Begin State
void AIDAIController::NotifyAIStateStart(const FName& InStateName)
{
	StateSet.Add(InStateName);
	BP_OnAIStateStart(InStateName);

	if (IPawnInterface* PawnInterface = GetPawn<IPawnInterface>())
	{
		PawnInterface->NotifyAIStateStart(InStateName, false);
	}
}

void AIDAIController::NotifyAIStateEnd(const FName& InStateName)
{
	StateSet.Remove(InStateName);
	BP_OnAIStateEnd(InStateName);

	if (IPawnInterface* PawnInterface = GetPawn<IPawnInterface>())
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

//~ Begin Weapons
void AIDAIController::UpdateFirearmShootDelay(float InDelay)
{
	if (Blackboard)
	{
		Blackboard->SetValueAsFloat(FIDBlackboard::FirearmShootDelay, InDelay);
	}
}

void AIDAIController::UpdateFirearmShootDuration(float InDuration)
{
	if (Blackboard)
	{
		Blackboard->SetValueAsFloat(FIDBlackboard::FirearmShootDuration, InDuration);
	}
}
//~ End Weapons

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
