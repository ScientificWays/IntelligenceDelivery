// Scientific Ways

#include "AI/IDAIController.h"

#include "AI/IDAIFunctionLibrary.h"
#include "AI/IDAIPerceptionComponent.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDPlayerState.h"

//#include "Gameplay/Types_Gameplay.h"
#include "Gameplay/Characters/IDCharacter_Base.h"

#include "Interfaces/ControllerInterface.h"

AIDAIController::AIDAIController(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.SetDefaultSubobjectClass<UCrowdFollowingComponent>(TEXT("PathFollowingComponent")))
{
	bWantsPlayerState = true;

	CrowdFollowingComponent = Cast<UCrowdFollowingComponent>(GetPathFollowingComponent());
	CrowdFollowingComponent->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::Good);

	IDAIPerceptionComponent = CreateDefaultSubobject<UIDAIPerceptionComponent>("IDAIPerceptionComponent");
	SetPerceptionComponent(*IDAIPerceptionComponent);

	FocusInterpSpeed = 0.1f;

	//ControlRotation -= FRotator(0, 180, 0);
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

	CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));
	check(CrowdManager);
}

void AIDAIController::Tick(float InDeltaTime) // AActor
{
	Super::Tick(InDeltaTime);


}
//~ End Initialize

//~ Begin Pawn
UIDASC_Character* AIDAIController::TryGetCharacterASC() const // IControllerInterface
{
	if (AIDCharacter_Base* IDCharacter = GetPawn<AIDCharacter_Base>())
	{
		return IDCharacter->GetCharacterASC();
	}
	return nullptr;
}

void AIDAIController::OnPossess(APawn* InPawn) // AController
{
	if (InPawn == GetPawn())
	{
		UE_LOG(LogServer, Log, TEXT("%s AIDAIController::OnPossess() Trying to possess pawn %s twice! Ignoring."), *GetName(), *InPawn->GetName());
		return;
	}
	Super::OnPossess(InPawn);

	IDAIPerceptionComponent->RequestStimuliListenerUpdate();
}

void AIDAIController::OnUnPossess() // AController
{
	Super::OnUnPossess();

	
}
//~ End Pawn

//~ Begin Info
bool AIDAIController::IsAlive() const // IControllerInterface
{
	return GetPawn() != nullptr;
}
//~ End Info

//~ Begin View
void AIDAIController::ClearAllFocuses()
{
	for (FFocusKnowledge::FFocusItem& SamplePriority : FocusInformation.Priorities)
	{
		SamplePriority.Actor = nullptr;
		SamplePriority.Position = FAISystem::InvalidLocation;
	}
}

void AIDAIController::UpdateControlRotation(float InDeltaTime, bool bInUpdatePawn) // AAIController
{
	APawn* OwnerPawn = GetPawn();

	if (OwnerPawn)
	{
		FRotator NewControlRotation = GetControlRotation();

		const FVector FocalPoint = GetFocalPoint();

		if (FAISystem::IsValidLocation(FocalPoint))
		{
			FRotator CurrentRotation = GetControlRotation();
			FRotator TargetRotation = (FocalPoint - OwnerPawn->GetPawnViewLocation()).Rotation();

			if (!CurrentRotation.Equals(TargetRotation, 1e-3f))
			{
				NewControlRotation = FQuat::Slerp(FQuat(CurrentRotation), FQuat(TargetRotation), FocusInterpSpeed * InDeltaTime).Rotator();
				SetControlRotation(NewControlRotation);
			}
		}
		else if (bSetControlRotationFromPawnOrientation)
		{
			NewControlRotation = OwnerPawn->GetActorRotation();
			SetControlRotation(NewControlRotation);
		}
		if (bInUpdatePawn)
		{
			const FRotator CurrentPawnRotation = OwnerPawn->GetActorRotation();

			if (!CurrentPawnRotation.Equals(NewControlRotation, 1e-3f))
			{
				OwnerPawn->FaceRotation(NewControlRotation, InDeltaTime);
			}
		}
	}
}
//~ End View

//~ Begin Team
const FTeamIdentity& AIDAIController::GetTeamIdentity() const // IControllerInterface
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

void AIDAIController::UpdateAIDisabled()
{
	if (AIDGameMode* IDGameMode = Cast<AIDGameMode>(UGameplayStatics::GetGameMode(this)))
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

bool AIDAIController::CanShoot()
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
}
