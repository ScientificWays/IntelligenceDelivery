// Scientific Ways

#include "Gameplay/AI/IDAIController.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDPlayerState.h"

#include "Gameplay/GameplayTypes.h"
#include "Gameplay/AI/IDCrowdManager.h"
#include "Gameplay/AI/IDAIPerceptionComponent.h"
#include "Gameplay/AI/IDAIFunctionLibrary.h"

#include "Interfaces/CharacterInterface.h"
#include "Interfaces/ControllerInterface.h"

//AIDAIController::AIDAIController() {}

//AIDAIController::AIDAIController(const FObjectInitializer& ObjectInitializer)
//	: Super(ObjectInitializer.SetDefaultSubobjectClass<UCrowdFollowingComponent>(TEXT("PathFollowingComponent")))
AIDAIController::AIDAIController()
{
	bWantsPlayerState = true;

	IDAIPerceptionComponent = CreateDefaultSubobject<UIDAIPerceptionComponent>("IDAIPerceptionComponent");
	SetPerceptionComponent(*IDAIPerceptionComponent);

	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("Sight Config"));

	SightConfig->SightRadius = 6000.0f;
	SightConfig->LoseSightRadius = 6100.0f;
	SightConfig->PeripheralVisionAngleDegrees = 70.0f; 

	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

	IDAIPerceptionComponent->SetDominantSense(*SightConfig->GetSenseImplementation());
	IDAIPerceptionComponent->ConfigureSense(*SightConfig);

	HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("Hearing Config"));

	HearingConfig->HearingRange = 6000.f;
	HearingConfig->LoSHearingRange = 6100.f;

	HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	HearingConfig->DetectionByAffiliation.bDetectFriendlies = true;
	HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;

	IDAIPerceptionComponent->ConfigureSense(*HearingConfig);

	CrowdFollowingComponent = CreateDefaultSubobject<UCrowdFollowingComponent>("CrowdFollowingComponent");

	SetPathFollowingComponent(CrowdFollowingComponent);

	CrowdFollowingComponent->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::Good);
}

//~ Begin Initialize
void AIDAIController::BeginPlay() // AActor
{
	Super::BeginPlay();

	check(HasAuthority());

	UpdateAIDisabled();

	CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));
}

void AIDAIController::Tick(float InDeltaTime) // AActor
{
	Super::Tick(InDeltaTime);


}
//~ End Initialize

//~ Begin Pawn
UIDASC_Character* AIDAIController::TryGetCharacterASC() const // IControllerInterface
{
	if (TScriptInterface<ICharacterInterface> CharacterInterface = GetPawn())
	{
		return CharacterInterface->GetASC();
	}
	return nullptr;
}

void AIDAIController::OnPossess(APawn* InPawn) // AController
{
	Super::OnPossess(InPawn);

	if (TScriptInterface<ICharacterInterface> CharacterInterface = InPawn)
	{
		RunBehaviorTree(CharacterInterface->GetDefaultBehaviorTree());
	}
}

void AIDAIController::OnUnPossess() // AController
{
	Super::OnUnPossess();

	ChangeState(NAME_Spectating);
}
//~ End Pawn

//~ Begin Info
bool AIDAIController::IsAlive() const // IControllerInterface
{
	return GetPawn() != nullptr;
}
//~ End Info

//~ Begin Team
const FTeamIdentity& AIDAIController::GetTeamIdentity() const // IControllerInterface
{
	if (TScriptInterface<ITeamInterface> PawnTeamInterface = GetPawn())
	{
		return PawnTeamInterface->GetTeamIdentity();
	}
	else if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
	{
		return IDPlayerState->GetTeamIdentity();
	}
	else
	{
		return FDefaultTeamIdentity::None;
	}
}

const bool AIDAIController::IsEnemy(AController* InController) const
{
	if (TScriptInterface<ITeamInterface> CheckedTeamInterface = InController)
	{
		const FTeamIdentity& CheckedTeamIdentity = CheckedTeamInterface->GetTeamIdentity();

		if (CheckedTeamIdentity.TeamName != FDefaultTeams::Spectator && CheckedTeamIdentity.TeamName != FDefaultTeams::None)
		{
			if (GetTeamIdentity().TeamName != CheckedTeamIdentity.TeamName)
			{
				return true;
			}
		}
	}
	return false;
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

	const TArray<AActor*> ActorsToIgnore;

	FHitResult HitResult;

	TArray<AActor*> ActorsToIgnoere;

	ActorsToIgnoere.Add(OwnerPawn);

	for (int32 i = 0; i <= 10; i++)
	{
		End = Start + ViewDirection.Vector() * 10000.f;

		if (UKismetSystemLibrary::LineTraceSingle(World, Start, End, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, ActorsToIgnoere, EDrawDebugTrace::Type::None, HitResult, true))
		{
			if (APawn* HitPawn = Cast<APawn>(HitResult.GetActor()))
			{
				//DrawDebugBox(GetWorld(), HitResult.ImpactPoint, FVector(3, 3, 3), FColor::Green, false, 1.f, 1, 2);

				if (HitPawn != OwnerPawn && !IsEnemy(HitPawn->GetController())) return false;
			}
		}
		ViewDirection.Yaw += 2.f;
	}
	float FalseRadius = 100.f;

	for (int32 i = 0; i <= 8; i++)
	{
		End = Start + FRotator(0.f, i * 45.f, 0.f).RotateVector(ViewDirection.Vector() * FalseRadius);

		if (UKismetSystemLibrary::LineTraceSingle(World, Start, End, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, ActorsToIgnoere, EDrawDebugTrace::Type::None, HitResult, true))
		{
			if (APawn* HitPawn = Cast<APawn>(HitResult.GetActor()))
			{
				if (HitPawn != OwnerPawn && !IsEnemy(HitPawn->GetController())) return false;
			}
		}
	}
	return true;
}

void AIDAIController::UpdateControlRotation(float DeltaTime, bool bUpdatePawn)
{
	APawn* const OwnerPawn = GetPawn();

	if (OwnerPawn)
	{
		FRotator NewControlRotation = GetControlRotation();

		const FVector FocalPoint = GetFocalPoint();

		if (FAISystem::IsValidLocation(FocalPoint))
		{
			NewControlRotation = (FocalPoint - OwnerPawn->GetPawnViewLocation()).Rotation();
		}
		else if (bSetControlRotationFromPawnOrientation)
		{
			NewControlRotation = OwnerPawn->GetActorRotation();
		}
		SetControlRotation(NewControlRotation);

		if (bUpdatePawn)
		{
			const FRotator CurrentPawnRotation = OwnerPawn->GetActorRotation();

			if (CurrentPawnRotation.Equals(NewControlRotation, 1e-3f) == false)
			{
				OwnerPawn->FaceRotation(NewControlRotation, DeltaTime);
			}
		}
	}
}
