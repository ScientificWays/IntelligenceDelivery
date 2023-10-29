// Scientific Ways

#include "Framework/IDGameMode.h"

#include "AI/IDCrowdManager.h"
#include "AI/IDAIController.h"
#include "AI/IDNavigationSystem.h"

#include "Assets/ConfigDataAsset.h"
#include "Assets/GameModeDataAsset.h"

#include "Framework/IDHUD.h"
#include "Framework/Analyst.h"
#include "Framework/Architect.h"
#include "Framework/IDGameState.h"
#include "Framework/IDGameSession.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDLevelScriptActor.h"
#include "Framework/IDPlayerController.h"
#include "Framework/IDServerStatReplicator.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Gameplay/IDItem.h"
#include "Gameplay/IDSpectatorPawn.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/PlayerCharacter.h"
#include "Gameplay/Characters/NonPlayerCharacter.h"
#include "Gameplay/Characters/InterceptorCharacter.h"

#include "Mapping/ItemSpawner.h"
#include "Mapping/MapPointSpawn.h"
#include "Mapping/MappingFunctionLibrary.h"

#include "Algo/Reverse.h"

AIDGameMode::AIDGameMode()
{
	PrimaryActorTick.bCanEverTick = false;

	bUseSeamlessTravel = true;
	bPauseable = true;
	bStartPlayersAsSpectators = false;

	DefaultPawnClass = AIDCharacter_Base::StaticClass();
	PlayerControllerClass = AIDPlayerController::StaticClass();
	PlayerStateClass = AIDPlayerState::StaticClass();
	GameStateClass = AIDGameState::StaticClass();
	HUDClass = AIDHUD::StaticClass();
	GameSessionClass = AIDGameSession::StaticClass();
	SpectatorClass = AIDSpectatorPawn::StaticClass();
	ReplaySpectatorPlayerControllerClass = AIDPlayerController::StaticClass();
	ServerStatReplicatorClass = AIDServerStatReplicator::StaticClass();

	AnalystClass = AAnalyst::StaticClass();

	bDelayedGameStart = false;

	DiedPlayerInactiveStateMaxDuration = 2.0f;
	bDisableBlueprintCharacterSpawn_PlayerCharacters = false;
	bDisableBlueprintCharacterSpawn_NonPlayerCharacters = false;

	MaxNPCs = 30;

	NPCSpawnLimitShortPeriod = 10;
	NPCSpawnLimitShortPeriodSeconds = 60.0f;
	NPCSpawnLimitLongPeriod = 60;
	NPCSpawnLimitLongPeriodSeconds = 360.0f;

	LoudEventDefaultValues = {
		{ELoudEventType::Shoot, 0.05f},
		{ELoudEventType::Incap, 0.25f},
		{ELoudEventType::VehicleBump, 0.2f},
		{ELoudEventType::Environment, 0.5f}
	};

	bAIDisabled = false;
}

//~ Begin Editor
#if WITH_EDITOR
void AIDGameMode::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDGameMode, MaxNPCs))
		{
			NPCSpawnLimitShortPeriod = FMath::Min(NPCSpawnLimitShortPeriod, MaxNPCs);
			NPCSpawnLimitLongPeriod = FMath::Min(NPCSpawnLimitShortPeriod, MaxNPCs);
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDGameMode, NPCSpawnLimitShortPeriod))
		{
			NPCSpawnLimitLongPeriod = FMath::Max(NPCSpawnLimitShortPeriod, NPCSpawnLimitLongPeriod);
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDGameMode, NPCSpawnLimitShortPeriodSeconds))
		{
			NPCSpawnLimitLongPeriodSeconds = FMath::Max(NPCSpawnLimitShortPeriodSeconds, NPCSpawnLimitLongPeriodSeconds);
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDGameMode, NPCSpawnLimitLongPeriod))
		{
			NPCSpawnLimitShortPeriod = FMath::Min(NPCSpawnLimitShortPeriod, NPCSpawnLimitLongPeriod);
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDGameMode, NPCSpawnLimitLongPeriodSeconds))
		{
			NPCSpawnLimitShortPeriodSeconds = FMath::Min(NPCSpawnLimitShortPeriodSeconds, NPCSpawnLimitLongPeriodSeconds);
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void AIDGameMode::PostSeamlessTravel() // AGameModeBase
{
	Super::PostSeamlessTravel();


}

void AIDGameMode::StartToLeaveMap() // AGameModeBase
{
	Super::StartToLeaveMap();

	UIDGameInstance* IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);

	IDGameInstance->TravelGameSettings = FIDGameSettings();
}

void AIDGameMode::PreInitializeComponents() // AActor
{
	Super::PreInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	FString MapName = GetWorld()->GetMapName();
	MapName.RemoveFromStart(GetWorld()->StreamingLevelsPrefix);
	bProcedural = MapName.Equals(TEXT("M_Procedural"));

	IDGameState = Cast<AIDGameState>(GameState);
	IDLevelScriptActor = Cast<AIDLevelScriptActor>(GetWorld()->GetLevelScriptActor());

	if (GIsEditor && IDLevelScriptActor == nullptr)
	{
		GEngine->AddOnScreenDebugMessage(-1, 60.0f, FColor::Red, FString::Printf(TEXT("AIDGameMode::PostInitializeComponents() IDLevelScriptActor is nullptr!")));
		//GEngine->Exec(nullptr, TEXT("QUIT_EDITOR"), *GLog);
		//UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, true);
	}
	Analyst = SpawnAnalyst();
	Architect = SpawnArchitect();
}

void AIDGameMode::InitGame(const FString& InMapName, const FString& InOptions, FString& InOutErrorMessage) // AGameModeBase
{
	Super::InitGame(InMapName, InOptions, InOutErrorMessage);

	K2_InitOptions(InOptions);

	SessionSeed = K2_InitSessionSeed();

	UIDGameInstance* IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);

	LobbyJoiningPlayerArray = IDGameInstance->TravelJoiningPlayerArray;
	IDGameInstance->TravelJoiningPlayerArray.Empty();

	if (LobbyJoiningPlayerArray.Num() > 0)
	{
		K2_OnLobbyJoiningPlayerArraySet();
	}
	bPreGameSetupHandled = false;
}

void AIDGameMode::InitGameState()
{
	Super::InitGameState();
	K2_OnInitGameState();
}

void AIDGameMode::StartPlay() // AGameModeBase
{
	K2_HandlePreGameSetup();
	if (IDLevelScriptActor)
	{
		IDLevelScriptActor->K2_HandlePreGameSetup_PersistentLevel(this, IDGameState);
	}
	bPreGameSetupHandled = true;
	if (!bDelayedGameStart)
	{
		GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateLambda([this]
		{
			TryStartGame();
		}));
	}
}
//~ End Initialize

//~ Begin Game
bool AIDGameMode::K2_CanStartGame_Implementation() const
{
	return LobbyJoiningPlayerArray.IsEmpty();
}

bool AIDGameMode::TryStartGame()
{
	if (!bPreGameSetupHandled)
	{
		UE_LOG(LogGameMode, Warning, TEXT("AIDGameMode::TryStartGame() failed because pre game setup is not handled!"));
		return false;
	}
	if (HasGameStarted())
	{
		UE_LOG(LogGameMode, Warning, TEXT("AIDGameMode::TryStartGame() failed because game has already started!"));
		return false;
	}
	if (!K2_CanStartGame())
	{
		return false;
	}
	UE_LOG(LogGameMode, Log, TEXT("AIDGameMode::TryStartGame() game starts..."));

	Super::StartPlay(); // GameState->HandleBeginPlay()
	K2_PostBeginPlay();

	//TryRespawnAllPlayerCharacters();

	if (UIDCrowdManager* IDCrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this)))
	{
		TArray<AActor*> IDCrowdManagerSettingsActorArray;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), AIDCrowdManagerSettings::StaticClass(), IDCrowdManagerSettingsActorArray);

		if (!IDCrowdManagerSettingsActorArray.IsEmpty())
		{
			IDCrowdManager->SetSettings(Cast<AIDCrowdManagerSettings>(IDCrowdManagerSettingsActorArray[0]));
		}
		for (TSubclassOf<class AIDTactic>& TacticSubclass : TacticSubclassArray)
		{
			IDCrowdManager->AddTactic(TacticSubclass);
		}
	}
	return true;
}

bool AIDGameMode::TryEndGame()
{
	if (HasMatchEnded())
	{
		UE_LOG(LogGameMode, Warning, TEXT("TryEndGame() failed because game has already ended"));
		return false;
	}
	IDGameState->HandleEndGame();
	K2_OnGameEnded();
	return true;
}

void AIDGameMode::RestartGame(const bool bAbsolute, const FString& InOptions)
{
	if (GameSession->CanRestartGame())
	{
		GetWorld()->ServerTravel("?Restart?" + InOptions, bAbsolute);
	}
}

void AIDGameMode::K2_CollectDataForGameplayDebugger_Implementation(APlayerController* InPlayerController, AActor* InDebugActor, TArray<FGameModeGameplayDebugData>& OutDebugDataArray) const
{
	OutDebugDataArray.Add({ FColor::White, TEXT("[Common Info]") });
	if (bProcedural)
	{
		OutDebugDataArray.Add({ FColor::White, TEXT("Procedural world") });
	}
	OutDebugDataArray.Add({ FColor::White, FString::Printf(TEXT("Session seed: %i"), SessionSeed) });
	OutDebugDataArray.Add({ FColor::White, FString::Printf(TEXT("Registered NPCs: %i"), GetRegisteredNPCNum()) });
	OutDebugDataArray.Add({ FColor::White, TEXT("Game State:") });
	if (IDGameState)
	{
		OutDebugDataArray.Add({ FColor::White, FString::Printf(TEXT("Current phase: %s"), *IDGameState->GetCurrentPhase().ToString()) });
	}
	else
	{
		OutDebugDataArray.Add({ FColor::Red, TEXT("Game State is invalid!") });
	}
	OutDebugDataArray.Add({ FColor::White, TEXT("[Analyst]")});
	if (Analyst)
	{
		if (Analyst->bAnalyseNPCs)
		{
			OutDebugDataArray.Add({ FColor::White, FString::Printf(TEXT("(NPCs) Spawned recently: %i"), Analyst->GetNPCSpawnedRecently()) });
			OutDebugDataArray.Add({ FColor::White, FString::Printf(TEXT("(NPCs) Died recently: %i"), Analyst->GetNPCDiedRecently()) });
			OutDebugDataArray.Add({ FColor::White, FString::Printf(TEXT("(NPCs) Counter reset time left: %.2f"), Analyst->GetNPCCounterResetTimeLeft()) });
		}
		if (Analyst->bAnalysePath)
		{
			OutDebugDataArray.Add({ FColor::White, FString::Printf(TEXT("(Path) Percentage: %.2f"), Analyst->GetCurrentPathPercentage()) });
		}
		if (Analyst->bAnalyseLoudness)
		{
			OutDebugDataArray.Add({ FColor::White, FString::Printf(TEXT("(Loudness) Value: %.2f"), Analyst->GetCurrentLoudnessValue()) });
			FVector LastLoudLocation = Analyst->GetLastLoudLocation();
			OutDebugDataArray.Add({ FColor::White, FString::Printf(TEXT("(Loudness) Last loud location: (%i, %i, %i)"), LastLoudLocation.X, LastLoudLocation.Y, LastLoudLocation.Z) });
		}
	}
	else
	{
		OutDebugDataArray.Add({ FColor::Red, TEXT("Analyst is invalid!") });
	}
}
//~ End Game

//~ Begin Session
int32 AIDGameMode::K2_InitSessionSeed_Implementation() const
{
	return FMath::Rand();
}
//~ End Session

//~ Begin Procedural
int32 AIDGameMode::GetCurrentProceduralStageIndex() const
{
	return INDEX_NONE;
}

bool AIDGameMode::IsLastProceduralStage() const
{
	return false;
}

AArchitect* AIDGameMode::SpawnArchitect_Implementation()
{
	FActorSpawnParameters SpawnInfo;
	SpawnInfo.Owner = this;
	SpawnInfo.Instigator = GetInstigator();
	return GetWorld()->SpawnActor<AArchitect>(AArchitect::StaticClass(), FTransform(), SpawnInfo);
}
//~ End Procedural

//~ Begin Phases
//~ End Phases

//~ Begin Lobby
bool AIDGameMode::HasAllLobbyPlayersJoined() const
{
	return LobbyJoiningPlayerArray.IsEmpty();
}

void AIDGameMode::RemovePlayerFromLobbyJoiningArray(AController* InController)
{
	if (LobbyJoiningPlayerArray.Remove(InController->PlayerState->GetUniqueId()) > 0)
	{
		if (LobbyJoiningPlayerArray.IsEmpty())
		{
			K2_OnAllLobbyPlayersJoined();
		}
	}
}

void AIDGameMode::K2_OnAllLobbyPlayersJoined_Implementation()
{
	if (!bDelayedGameStart && bPreGameSetupHandled)
	{
		TryStartGame();
	}
}
//~ End Lobby

//~ Begin Login
void AIDGameMode::Logout(AController* InController) // AGameModeBase
{
	Super::Logout(InController);

	RemovePlayerFromLobbyJoiningArray(InController);
}
//~ End Login

//~ Begin Respawn
bool AIDGameMode::K2_ShouldDestroyUnPossessedPawn_Implementation(AIDPlayerController* InPlayerController, APawn* InPawn) const
{
	return true;
}

bool AIDGameMode::K2_ShouldDestroyAIControllerWhenPawnDestroyed_Implementation(AIDAIController* InAIController, APawn* InPawn) const
{
	return InAIController && InAIController->GetTeamUniqueSlotIndex() == INDEX_NONE;
}

bool AIDGameMode::TryRespawnPlayer(AController* InController)
{
	ERespawnType RespawnType = K2_GetRespawnTypeForPlayer(InController);

	switch (RespawnType)
	{
		case ERespawnType::Restart:
		{
			if (PlayerCanRestart(Cast<APlayerController>(InController)))
			{
				InController->UnPossess();
				RestartPlayer(InController);
				return true;
			}
			break;
		}
		case ERespawnType::Teleport:
		{
			if (APawn* PlayerPawn = InController->GetPawn())
			{
				if (AActor* StartSpot = FindPlayerStart(InController))
				{
					FVector StartLocation = StartSpot->GetActorLocation();
					if (ACharacter* PlayerCharacter = Cast<AIDCharacter_Base>(PlayerPawn))
					{
						StartLocation.Z += PlayerCharacter->GetDefaultHalfHeight();
					}
					FRotator SpawnRotation = StartSpot->GetActorRotation();
					SpawnRotation.Roll = 0.0f;
					InController->SetControlRotation(SpawnRotation);
					PlayerPawn->SetActorLocationAndRotation(StartLocation, SpawnRotation, false, nullptr, ETeleportType::ResetPhysics);
					return true;
				}
			}
			break;
		}
		default:
		{
			break;
		}
	}
	return false;
}

void AIDGameMode::RespawnAllHumanPlayers(const bool bDeadOnly)
{
	UE_LOG(LogGameMode, Verbose, TEXT("AIDGameMode::RespawnAllHumanPlayers()"));

	for (APlayerState* SamplePlayerState : IDGameState->PlayerArray)
	{
		if (SamplePlayerState->IsABot())
		{
			continue;
		}
		if (AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(SamplePlayerState))
		{
			if (bDeadOnly && IDPlayerState->IsAlive())
			{
				continue;
			}
			if (AController* OwningController = IDPlayerState->GetOwningController())
			{
				TryRespawnPlayer(OwningController);
			}
		}
	}
}

void AIDGameMode::RespawnTeamHumanPlayers(const FName& InTeamName, const bool bDeadOnly)
{
	UE_LOG(LogGameMode, Verbose, TEXT("AIDGameMode::RespawnTeamHumanPlayers() Team: %s"), *InTeamName.ToString());

	TArray<APlayerState*> CurrentPlayerArray = IDGameState->PlayerArray; // AI player states can be removed while respawning

	for (APlayerState* SamplePlayerState : CurrentPlayerArray)
	{
		if (SamplePlayerState->IsABot())
		{
			continue;
		}
		if (AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(SamplePlayerState))
		{
			const FTeamIdentity& SampleTeamIdentity = IDPlayerState->GetTeamIdentity();

			if (SampleTeamIdentity.TeamName != InTeamName)
			{
				continue;
			}
			if (bDeadOnly && IDPlayerState->IsAlive())
			{
				continue;
			}
			if (AController* SampleController = IDPlayerState->GetOwningController())
			{
				TryRespawnPlayer(SampleController);
			}
		}
	}
}

void AIDGameMode::RespawnTeamUniqueSlotPlayerCharacters(const FName& InTeamName, const bool bDeadOnly)
{
	const FTeamData& TeamData = IDGameState->GetTeamData(InTeamName);

	for (int32 SampleIndex = 0; SampleIndex < TeamData.UniqueSlotArray.Num(); ++SampleIndex)
	{
		const FUniqueSlot& SampleUniqueSlot = TeamData.UniqueSlotArray[SampleIndex];

		if (bDeadOnly && SampleUniqueSlot.PlayerCharacter)
		{
			continue;
		}
		const FTeamIdentity& SampleTeamIdentity = FTeamIdentity(InTeamName, SampleIndex);
		const FUniqueSlot& UniqueSlot = IDGameState->GetTeamUniqueSlot(SampleTeamIdentity);

		if (TSubclassOf<APlayerCharacter> PlayerCharacaterClass = UniqueSlot.PlayerCharacterClass)
		{
			APlayerCharacter* NewPlayerCharacter = SpawnNewPlayerCharacter(PlayerCharacaterClass, SampleTeamIdentity);
		}
		else
		{
			UE_LOG(LogGameMode, Error, TEXT("AIDGameMode::RespawnTeamUniqueSlotPlayerCharacters() UniqueSlot.PlayerCharacterClass was nullptr for team %s index %i! Can't respawn character."), *InTeamName.ToString(), SampleIndex);
		}
	}
}

void AIDGameMode::KillTeamCharacters(const FName& InTeamName, const bool bDestroyImmediately, const bool bBotsOnly, const bool bSkipUniqueSlots)
{
	UE_LOG(LogGameMode, Verbose, TEXT("AIDGameMode::DestroyTeamCharacters() Team: %s"), *InTeamName.ToString());

	for (TActorIterator<AIDCharacter_Base> SampleCharacter(GetWorld()); SampleCharacter; ++SampleCharacter)
	{
		const FTeamIdentity& SampleTeamIdentity = SampleCharacter->GetTeamIdentity();

		if (SampleTeamIdentity.TeamName != InTeamName)
		{
			continue;
		}
		if (bBotsOnly && SampleCharacter->IsPlayerControlled())
		{
			continue;
		}
		if (bSkipUniqueSlots && SampleTeamIdentity.UniqueSlotIndex != INDEX_NONE)
		{
			continue;
		}
		if (bDestroyImmediately)
		{
			SampleCharacter->Destroy();
		}
		else
		{
			SampleCharacter->Kill();
		}
	}
}

APlayerCharacter* AIDGameMode::K2_SpawnNewPlayerCharacter(const TSubclassOf<APlayerCharacter>& InPlayerCharacterClass, const FTeamIdentity& InTeamIdentity, FString InOverrideBotName, const bool bOverrideTransform, FVector InOverrideLocation, FRotator InOverrideRotation)
{
	if (bDisableBlueprintCharacterSpawn_PlayerCharacters)
	{
		UE_LOG(LogGameMode, Verbose, TEXT("AIDGameMode::K2_SpawnNewPlayerCharacter() suppressed (bDisableBlueprintCharacterSpawn_PlayerCharacters == true)"));

		return nullptr;
	}
	return SpawnNewPlayerCharacter(InPlayerCharacterClass, InTeamIdentity, InOverrideBotName, bOverrideTransform, InOverrideLocation, InOverrideRotation);
}

APlayerCharacter* AIDGameMode::SpawnNewPlayerCharacter(const TSubclassOf<APlayerCharacter>& InPlayerCharacterClass, const FTeamIdentity& InTeamIdentity, FString InOverrideBotName, const bool bOverrideTransform, FVector InOverrideLocation, FRotator InOverrideRotation)
{
	if (InTeamIdentity.UniqueSlotIndex != INDEX_NONE)
	{
		FUniqueSlot& UniqueSlot = IDGameState->GetTeamUniqueSlotEditable(InTeamIdentity);

		if (UniqueSlot.PlayerCharacter)
		{
			UniqueSlot.PlayerCharacter->Destroy(); // Destroy previous unique slot character
			UniqueSlot.PlayerCharacter = nullptr;
			UE_LOG(LogGameMode, Verbose, TEXT("AIDGameMode::SpawnNewPlayerCharacter() Destroyed old player character %s %s"), *UniqueSlot.PlayerCharacter->GetName(), *InTeamIdentity.ToString());
		}
		// Will be called anyway later
		//IDGameState->OnTeamDataChanged.Broadcast();
	}
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	APlayerCharacter* NewCharacter = GetWorld()->SpawnActor<APlayerCharacter>(InPlayerCharacterClass, FVector(0.0f, 0.0f, 10000.0f), FRotator::ZeroRotator, SpawnParameters);
	check(NewCharacter);

	AIDAIController* BotController = NewCharacter->GetController<AIDAIController>();
	check(BotController);

	AIDPlayerState* BotPlayerState = BotController->GetPlayerState<AIDPlayerState>();
	check(BotPlayerState);

	BotPlayerState->SetPlayerName(InOverrideBotName.IsEmpty() ? NewCharacter->GetPawnBotName() : InOverrideBotName);

	if (!InTeamIdentity.TeamName.IsNone())
	{
		BotPlayerState->SetTeamIdentity(InTeamIdentity);
	}
	UE_LOG(LogGameMode, Verbose, TEXT("AIDGameMode::SpawnNewPlayerCharacter() Spawned new player character %s %s"), *NewCharacter->GetName(), *InTeamIdentity.ToString());

	if (InTeamIdentity.UniqueSlotIndex != INDEX_NONE)
	{
		FUniqueSlot& UniqueSlot = IDGameState->GetTeamUniqueSlotEditable(InTeamIdentity);
		UniqueSlot.PlayerCharacter = NewCharacter;

		if (UniqueSlot.PlayerState)
		{
			UniqueSlot.PlayerState->GetOwningController()->Possess(UniqueSlot.PlayerCharacter);
		}
		if (UniqueSlot.BotPlayerState)
		{
			UniqueSlot.BotPlayerState->Destroy();
		}
		UniqueSlot.BotPlayerState = BotPlayerState;
		IDGameState->OnTeamDataChanged.Broadcast();
	}
	FVector StartLocation = FVector::ZeroVector;
	FRotator StartRotation = FRotator::ZeroRotator;

	if (bOverrideTransform)
	{
		StartLocation = InOverrideLocation;
		StartRotation = InOverrideRotation;
		UE_LOG(LogGameMode, Verbose, TEXT("AIDGameMode::SpawnNewPlayerCharacter() Using override location and rotation for new player character %s (before adding CapsuleHalfHeight): [%s] [%s]"), *NewCharacter->GetName(), *StartLocation.ToString(), *StartRotation.ToString());
	}
	else
	{
		AActor* StartSpot = FindPlayerStart(NewCharacter->GetController());
		StartLocation = StartSpot->GetActorLocation();
		StartRotation = FRotator(0.0f, StartSpot->GetActorRotation().Yaw, 0.0f);
		UE_LOG(LogGameMode, Verbose, TEXT("AIDGameMode::SpawnNewPlayerCharacter() Found StartSpot %s for new player character %s. Start location and rotation (before adding CapsuleHalfHeight): [%s] [%s]"), *StartSpot->GetName(), *NewCharacter->GetName(), *StartLocation.ToString(), *StartRotation.ToString());
	}
	StartLocation.Z += NewCharacter->GetDefaultHalfHeight();

	NewCharacter->SetActorLocationAndRotation(StartLocation, StartRotation, false, nullptr, ETeleportType::ResetPhysics);
	NewCharacter->GetController()->SetControlRotation(StartRotation);

	if (IDLevelScriptActor)
	{
		IDLevelScriptActor->K2_OnPlayerCharacterSpawn(NewCharacter);
	}
	K2_OnPlayerCharacterSpawn(NewCharacter);
	return NewCharacter;
}

bool AIDGameMode::UpdatePlayerStartSpot(AController* InController, const FString& InPortalString, FString& OutErrorMessage) // AGameModeBase
{
	APlayerController* PlayerConrtoller = Cast<APlayerController>(InController);

	for (TActorIterator<AMapPointSpawn> SamplePointSpawn(GetWorld()); SamplePointSpawn; ++SamplePointSpawn)
	{
		if (!SamplePointSpawn->IsEnabled())
		{
			continue;
		}
		if (SamplePointSpawn->HasTeam(FDefaultTeamNames::Spectators))
		{
			PlayerConrtoller->SetInitialLocationAndRotation(SamplePointSpawn->GetActorLocation(), SamplePointSpawn->GetActorRotation());
			PlayerConrtoller->SetViewTarget(*SamplePointSpawn);
			PlayerConrtoller->StartSpot = *SamplePointSpawn;
			return true;
		}
	}
	return UpdatePlayerStartSpot(PlayerConrtoller, InPortalString, OutErrorMessage);
}

void AIDGameMode::HandleStartingNewPlayer_Implementation(APlayerController* InPlayerController) // AGameModeBase
{
	AIDPlayerController* IDPlayerController = Cast<AIDPlayerController>(InPlayerController);
	check(IDPlayerController);
	
	const FTeamIdentity& JoinTeamIdentity = IDPlayerController->GetTeamIdentity();

	if (JoinTeamIdentity != FTeamIdentity::None)
	{
		if (IDGameState->CanPlayerJoinTeam(IDPlayerController, JoinTeamIdentity))
		{
			OnPlayerJoinTeam(IDPlayerController, JoinTeamIdentity);
		}
		else
		{
			UE_LOG(LogGameMode, Error, TEXT("AIDGameMode::HandleStartingNewPlayer_Implementation() %s can't join team from IDPlayerController %s"), *IDPlayerController->GetName(), *JoinTeamIdentity.ToString());
		}
	}
	else
	{
		FTeamIdentity NewTeamIdentity = FTeamIdentity::None;
		check(NewTeamIdentity.UniqueSlotIndex == INDEX_NONE);

		if (K2_TryGetNewTeamForNewPlayer(IDPlayerController, NewTeamIdentity.TeamName))
		{
			if (IDGameState->CanPlayerJoinTeam(IDPlayerController, NewTeamIdentity))
			{
				OnPlayerJoinTeam(IDPlayerController, NewTeamIdentity);
			}
			else
			{
				UE_LOG(LogGameMode, Error, TEXT("AIDGameMode::HandleStartingNewPlayer_Implementation() %s can't join team from K2_TryGetNewTeamForNewPlayer() %s"), *IDPlayerController->GetName(), *NewTeamIdentity.ToString());
			}
		}
		else
		{
			Super::HandleStartingNewPlayer_Implementation(InPlayerController);
		}
	}
	RemovePlayerFromLobbyJoiningArray(InPlayerController);
	IDGameState->UpdateServerTimeSeconds();
}

bool AIDGameMode::MustSpectate_Implementation(APlayerController* InPlayerController) const // AGameModeBase
{
	TScriptInterface<ITeamInterface> PlayerTeamInterface = InPlayerController;
	return PlayerTeamInterface->IsSpectator();
}

bool AIDGameMode::PlayerCanRestart_Implementation(APlayerController* InPlayerController) // AGameModeBase
{
	if (MustSpectate(InPlayerController))
	{
		return false;
	}
	if (!HasGameStarted() || HasGameEnded())
	{
		return false;
	}
	// Check for pending to kill and ask the player controller
	return Super::PlayerCanRestart_Implementation(InPlayerController);
}

void AIDGameMode::RestartPlayer(AController* InController) // AGameModeBase
{
	if (InController == nullptr || InController->IsPendingKillPending())
	{
		return;
	}
	// Custom path for unique slots, existing pawn and creating selected class array
	if (AIDPlayerController* PlayerController = Cast<AIDPlayerController>(InController))
	{
		const FTeamIdentity& TeamIdentity = PlayerController->GetTeamIdentity();
		
		// Unique slot players only allowed to use pawn in their slot
		if (TeamIdentity.UniqueSlotIndex != INDEX_NONE)
		{
			const FUniqueSlot& UniqueSlot = IDGameState->GetTeamUniqueSlot(TeamIdentity);
			check(InController->PlayerState == UniqueSlot.PlayerState);

			if (APlayerCharacter* PlayerCharacter = UniqueSlot.PlayerCharacter)
			{
				InController->Possess(PlayerCharacter);
				FinishRestartPlayer(InController, PlayerCharacter->GetActorRotation());
			}
			return;
		}
		// Give to player new class select options and don't respawn
		else if (APawn* ExistingPawn = K2_TryGetExistingPawnForRestartPlayer(PlayerController))
		{
			InController->Possess(ExistingPawn);
			FinishRestartPlayer(InController, ExistingPawn->GetActorRotation());
			return;
		}
		// If exists, respawn override will be used later
		else if (PlayerController->GetSelectedCharacterClass_RespawnOverride() == nullptr)
		{
			// Give to player new class select options and don't respawn
			TArray<FName> NewClassSelectArray;
			if (K2_GetClassSelectArrayForRestartPlayer(PlayerController, NewClassSelectArray))
			{
				PlayerController->SetClassSelectArray(NewClassSelectArray);
				FinishRestartPlayer(InController, InController->GetControlRotation());
				return;
			}
		}
	}
	// Copy of default AGameModeBase::RestartPlayer(), but use Possess() instead of SetPawn()
	AActor* StartSpot = FindPlayerStart(InController);
	if (StartSpot == nullptr)
	{
		if (InController->StartSpot != nullptr)
		{
			StartSpot = InController->StartSpot.Get();
			UE_LOG(LogGameMode, Warning, TEXT("AIDGameMode::RestartPlayer: Player start not found, using last start spot"));
		}
	}
	if (!StartSpot)
	{
		UE_LOG(LogGameMode, Warning, TEXT("AIDGameMode::RestartPlayer: Player start not found"));
		return;
	}
	FRotator SpawnRotation = StartSpot->GetActorRotation();

	UE_LOG(LogGameMode, Verbose, TEXT("AIDGameMode::RestartPlayer %s"), (InController && InController->PlayerState) ? *InController->PlayerState->GetPlayerName() : TEXT("Unknown"));

	if (InController->GetPawn() != nullptr)
	{
		SpawnRotation = InController->GetPawn()->GetActorRotation();
	}
	else if (GetDefaultPawnClassForController(InController) != nullptr)
	{
		if (APawn* NewPawn = SpawnDefaultPawnFor(InController, StartSpot))
		{
			InController->Possess(NewPawn);
		}
	}
	if (!IsValid(InController->GetPawn()))
	{
		FailedToRestartPlayer(InController);
	}
	else
	{
		InitStartSpot(StartSpot, InController);
		FinishRestartPlayer(InController, SpawnRotation);
	}
}

AActor* AIDGameMode::ChoosePlayerStart_Implementation(AController* InController) // AGameModeBase
{
	if (TScriptInterface<ITeamInterface> TeamInterface = InController)
	{
		const FTeamIdentity& TeamIdentity = TeamInterface->GetTeamIdentity();
		TArray<AMapPointSpawn*> TeamPointSpawnArray;

		for (TActorIterator<AMapPointSpawn> SamplePointSpawn(GetWorld()); SamplePointSpawn; ++SamplePointSpawn)
		{
			if (!SamplePointSpawn->IsEnabled())
			{
				continue;
			}
			if (SamplePointSpawn->HasTeam(/*HasGameStarted() ? */TeamIdentity.TeamName/* : FDefaultTeamNames::Spectators*/))
			{
				TeamPointSpawnArray.Add(*SamplePointSpawn);
			}
		}
		if (TeamPointSpawnArray.Num() > 0)
		{
			if (AActor* TeamSpawnActor = K2_GetBestTeamSpawnForPlayer(InController, TeamIdentity.TeamName, TeamPointSpawnArray))
			{
				return TeamSpawnActor;
			}
		}
	}
	// Choose from APlayerStart actors
	return Super::ChoosePlayerStart_Implementation(InController);
}

APawn* AIDGameMode::SpawnDefaultPawnFor_Implementation(AController* InController, AActor* InStartSpot) // AGameModeBase
{
	AIDPlayerController* PlayerController = Cast<AIDPlayerController>(InController);
	UE_CLOG(PlayerController == nullptr, LogGameMode, Warning, TEXT("AIDGameMode::SpawnDefaultPawnFor() PlayerController is not AIDPlayerController!"));

	if (TSubclassOf<APlayerCharacter> PlayerCharacterClass = GetDefaultPawnClassForController(InController))
	{
		FVector StartLocation = InStartSpot->GetActorLocation();
		FRotator StartRotation = InStartSpot->GetActorRotation();
		StartRotation.Roll = 0.0f;

		const FTeamIdentity& TeamIdentity = PlayerController ? PlayerController->GetTeamIdentity() : FTeamIdentity::None;
		return SpawnNewPlayerCharacter(PlayerCharacterClass, TeamIdentity, FString(), true, StartLocation, StartRotation);
	}
	// Spawn non player character pawn of class GetDefaultPawnClassForController() at start spot actor
	return Super::SpawnDefaultPawnFor_Implementation(InController, InStartSpot);
}

UClass* AIDGameMode::GetDefaultPawnClassForController_Implementation(AController* InController) // AGameModeBase
{
	if (TScriptInterface<ITeamInterface> TeamInterface = InController)
	{
		const FTeamIdentity& TeamIdentity = TeamInterface->GetTeamIdentity();

		if (TeamIdentity.UniqueSlotIndex != INDEX_NONE)
		{
			const FUniqueSlot& UniqueSlot = IDGameState->GetTeamUniqueSlot(TeamIdentity);

			if (TSubclassOf<APlayerCharacter> UniqueSlotCharacterClass = UniqueSlot.PlayerCharacterClass)
			{
				return UniqueSlotCharacterClass;
			}
		}
	}
	if (AIDPlayerController* PlayerController = Cast<AIDPlayerController>(InController))
	{
		if (TSubclassOf<APlayerCharacter> SelectedCharacterClass = PlayerController->GetSelectedCharacterClass_RespawnOverride())
		{
			return SelectedCharacterClass;
		}
	}
	if (TSubclassOf<APawn> NewPawnClass = K2_GetNewPawnClassForRestartPlayer(Cast<AIDPlayerController>(InController)))
	{
		return NewPawnClass;
	}
	// Pawn class from game mode settings
	return Super::GetDefaultPawnClassForController_Implementation(InController);
}

void AIDGameMode::FailedToRestartPlayer(AController* InController) // AGameModeBase
{
	Super::FailedToRestartPlayer(InController);


}

void AIDGameMode::FinishRestartPlayer(AController* InController, const FRotator& InStartRotation) // AGameModeBase
{
	FRotator NewControllerRotation = InStartRotation;
	NewControllerRotation.Roll = 0.f;
	InController->ClientSetRotation(NewControllerRotation, true);
	InController->SetControlRotation(NewControllerRotation);

	if (IsValid(InController->GetPawn()))
	{
		SetPlayerDefaults(InController->GetPawn());
	}
	else
	{
		//InController->ChangeState(NAME_Spectating);
	}
	K2_OnRestartPlayer(InController);
}

ERespawnType AIDGameMode::K2_GetRespawnTypeForPlayer_Implementation(AController* InController) const
{
	return ERespawnType::Restart;
}

AActor* AIDGameMode::K2_GetBestTeamSpawnForPlayer_Implementation(AController* InController, const FName& InTeamName, const TArray<AMapPointSpawn*>& InTeamSpawnPointArray) const
{
	return TArray_Random(InTeamSpawnPointArray);
}

APawn* AIDGameMode::K2_TryGetExistingPawnForRestartPlayer_Implementation(AIDPlayerController* InPlayerController) const
{
	if (InPlayerController == nullptr)
	{
		return nullptr;
	}
	const FTeamIdentity& TeamIdentity = InPlayerController->GetTeamIdentity();

	if (TeamIdentity.UniqueSlotIndex != INDEX_NONE)
	{
		const FUniqueSlot& UniqueSlot = IDGameState->GetTeamUniqueSlot(TeamIdentity);

		if (APlayerCharacter* UniqueSlotCharacter = UniqueSlot.PlayerCharacter)
		{
			return UniqueSlotCharacter;
		}
	}
	return nullptr;
}

void AIDGameMode::TryStartDelayedPlayerCharacterRespawn(APlayerCharacter* InPlayerCharacter, AController* InController)
{
	float RespawnDelay = -1.0f;

	if (K2_OnDiedShouldRespawnPlayer(InPlayerCharacter, InController, RespawnDelay))
	{
		DelayedPlayerCharacterRespawn(InController, RespawnDelay);
	}
	if (RespawnDelay > 0.0f)
	{
		FTimerManager& TimerManager = GetWorldTimerManager();

		if (DiedPlayerInactiveStateMaxDuration > 0.0f)
		{
			FTimerHandle TimerHandle;
			TimerManager.SetTimer(TimerHandle, FTimerDelegate::CreateLambda([InController]
			{
				if (InController && InController->IsInState(NAME_Inactive))
				{
					InController->ChangeState(NAME_Spectating);

					if (APlayerController* PlayerController = Cast<APlayerController>(InController))
					{
						PlayerController->ClientGotoState(NAME_Spectating);
					}
				}
			}), FMath::Min(DiedPlayerInactiveStateMaxDuration, RespawnDelay), false);
		}
		else
		{
			InController->ChangeState(NAME_Spectating);

			if (APlayerController* PlayerController = Cast<APlayerController>(InController))
			{
				PlayerController->ClientGotoState(NAME_Spectating);
			}
		}
	}
}

void AIDGameMode::DelayedPlayerCharacterRespawn(AController* InController, float InRespawnDelay)
{
	FTimerManager& TimerManager = GetWorldTimerManager();

	if (InRespawnDelay == 0.0f)
	{
		TimerManager.SetTimerForNextTick(FTimerDelegate::CreateLambda([this, InController]
		{
			TryRespawnPlayer(InController);
		}));
	}
	if (InRespawnDelay > 0.0f)
	{
		FTimerHandle& RespawnDelayHandle = RespawnDelayHandleMap.FindOrAdd(InController);
		TimerManager.ClearTimer(RespawnDelayHandle);

		TimerManager.SetTimer(RespawnDelayHandle, FTimerDelegate::CreateLambda([this, InController]
		{
			TryRespawnPlayer(InController);

			RespawnDelayHandleMap.Remove(InController);
		}), InRespawnDelay, false);
	}
}

void AIDGameMode::DisableBlueprintCharacterSpawn(bool bPlayerCharacters, bool bNonPlayerCharacters)
{
	bDisableBlueprintCharacterSpawn_PlayerCharacters = bPlayerCharacters;
	bDisableBlueprintCharacterSpawn_NonPlayerCharacters = bNonPlayerCharacters;
}
//~ End Respawn

//~ Begin Spectating
void AIDGameMode::UpdateAllPlayersSpectatingTargets(const FName& InNewMode, const bool bInSkipSpectatorsWithValidTargets)
{
	for (TActorIterator<AIDPlayerController> SamplePlayerController(GetWorld()); SamplePlayerController; ++SamplePlayerController)
	{
		if (!SamplePlayerController->IsInState(NAME_Spectating))
		{
			continue;
		}
		if (bInSkipSpectatorsWithValidTargets && IsValid(SamplePlayerController->GetViewTarget()))
		{
			continue;
		}
		SamplePlayerController->ServerCamera_Implementation(InNewMode);
		SamplePlayerController->ServerViewNextPlayer_Implementation();
	}
}
//~ End Spectating

//~ Begin Teams
void AIDGameMode::AddTeamScore(const FName& InTeamName, int32 InScore)
{
	FTeamData& TeamData = IDGameState->GetTeamDataEditable(InTeamName);
	TeamData.TeamScore += InScore;

	IDGameState->OnTeamDataChanged.Broadcast();
}

void AIDGameMode::SwapTeams(const FName& InFirstTeamName, const FName& InSecondTeamName, const bool bSwapScore)
{
	FTeamData& FirstTeamData = IDGameState->GetTeamDataEditable(InFirstTeamName);
	FTeamData& SecondTeamData = IDGameState->GetTeamDataEditable(InSecondTeamName);

	if (bSwapScore)
	{
		Swap(FirstTeamData.TeamScore, SecondTeamData.TeamScore);
	}
	int32 MaxPlayersToSwap = FMath::Min(FirstTeamData.MaxHumanPlayers, SecondTeamData.MaxHumanPlayers);

	TArray<AIDPlayerController*> FirstTeamPlayers;
	IDGameState->GetTeamPlayerControllerArray(InFirstTeamName, FirstTeamPlayers);
	FirstTeamPlayers.SetNum(FMath::Min(MaxPlayersToSwap, FirstTeamPlayers.Num()));

	TArray<AIDPlayerController*> SecondTeamPlayers;
	IDGameState->GetTeamPlayerControllerArray(InSecondTeamName, SecondTeamPlayers);
	SecondTeamPlayers.SetNum(FMath::Min(MaxPlayersToSwap, SecondTeamPlayers.Num()));

	TArray<FTeamIdentity> FirstTeamIdentityArray;
	TArray<FTeamIdentity> SecondTeamIdentityArray;

	for (AIDPlayerController* SamplePC : FirstTeamPlayers)
	{
		check(SamplePC);
		FTeamIdentity& TeamIdentity = FirstTeamIdentityArray.Add_GetRef(SamplePC->GetTeamIdentity());
		OnPlayerLeaveTeam(SamplePC, TeamIdentity);
	}
	for (AIDPlayerController* SamplePC : SecondTeamPlayers)
	{
		check(SamplePC);
		FTeamIdentity& TeamIdentity = SecondTeamIdentityArray.Add_GetRef(SamplePC->GetTeamIdentity());
		OnPlayerLeaveTeam(SamplePC, SamplePC->GetTeamIdentity());
	}
	for (int32 SampleIndex = 0; SampleIndex < FirstTeamPlayers.Num(); ++SampleIndex)
	{
		OnPlayerJoinTeam(FirstTeamPlayers[SampleIndex], SecondTeamIdentityArray.IsValidIndex(SampleIndex)
			? SecondTeamIdentityArray[SampleIndex]
			: FTeamIdentity(InSecondTeamName));
	}
	for (int32 SampleIndex = 0; SampleIndex < SecondTeamPlayers.Num(); ++SampleIndex)
	{
		OnPlayerJoinTeam(SecondTeamPlayers[SampleIndex], FirstTeamIdentityArray.IsValidIndex(SampleIndex)
			? FirstTeamIdentityArray[SampleIndex]
			: FTeamIdentity(InFirstTeamName));
	}
	IDGameState->OnTeamDataChanged.Broadcast();
	K2_OnTeamsSwapped(InFirstTeamName, InSecondTeamName, bSwapScore);
}

void AIDGameMode::OnPlayerJoinTeam(AIDPlayerController* InPlayerController, const FTeamIdentity& InNewTeamIdentity)
{
	check(InPlayerController);
	AIDPlayerState* IDPlayerState = InPlayerController->GetPlayerState<AIDPlayerState>();
	check(IDPlayerState);

	FTeamIdentity AdjustedTeamIdentity = InNewTeamIdentity;

	if (AdjustedTeamIdentity.UniqueSlotIndex == INDEX_NONE)
	{
		int32 NewUniqueSlotIndex = INDEX_NONE;

		TArray<int32> FreeUniqueSlotArray;
		IDGameState->GetTeamFreeUniqueSlotIndexArray(AdjustedTeamIdentity.TeamName, FreeUniqueSlotArray);

		if (FreeUniqueSlotArray.Num() > 0)
		{
			if (K2_TrySelectUniqueSlotForPlayerJoiningNewTeam(InPlayerController, AdjustedTeamIdentity.TeamName, FreeUniqueSlotArray, NewUniqueSlotIndex))
			{
				AdjustedTeamIdentity.UniqueSlotIndex = NewUniqueSlotIndex;
			}
		}
	}
	// UniqueSlotIndex may be valid now
	if (AdjustedTeamIdentity.UniqueSlotIndex != INDEX_NONE)
	{
		FUniqueSlot& UniqueSlot = IDGameState->GetTeamUniqueSlotEditable(AdjustedTeamIdentity);
		UniqueSlot.PlayerState = IDPlayerState;
	}
	IDPlayerState->SetTeamIdentity(AdjustedTeamIdentity);
	InPlayerController->ResetClassSelectArray();

	if (AdjustedTeamIdentity.TeamName == FTeamIdentity::Spectators)
	{
		//InPlayerController->ChangeState(NAME_Spectating);
	}
	else
	{
		//InPlayerController->ChangeState(NAME_Playing);
		TryRespawnPlayer(InPlayerController);
	}
	IDGameState->OnTeamDataChanged.Broadcast();
}

void AIDGameMode::OnPlayerLeaveTeam(AIDPlayerController* InPlayerController, const FTeamIdentity& InOldTeamIdentity)
{
	check(InPlayerController);
	AIDPlayerState* IDPlayerState = InPlayerController->GetPlayerState<AIDPlayerState>();
	check(IDPlayerState);

	if (InOldTeamIdentity.UniqueSlotIndex != INDEX_NONE)
	{
		FUniqueSlot& UniqueSlot = IDGameState->GetTeamUniqueSlotEditable(InOldTeamIdentity);
		check(UniqueSlot.PlayerState == IDPlayerState);
		UniqueSlot.PlayerState = nullptr;
	}
	else
	{
		InPlayerController->UnPossess();
	}
	InPlayerController->ChangeState(NAME_Spectating);
	IDPlayerState->SetTeamIdentity(FTeamIdentity::None);

	IDGameState->OnTeamDataChanged.Broadcast();
}

bool AIDGameMode::K2_TryGetNewTeamForNewPlayer_Implementation(AIDPlayerController* InPlayerController, FName& OutNewTeamName) const
{
	TArray<FName> FilteredTeamNameArray;
	IDGameState->FilterTeamsFillPercentage(FilteredTeamNameArray);
	Algo::Reverse(FilteredTeamNameArray);

	for (const FName& SampleTeamName : FilteredTeamNameArray)
	{
		if (IDGameState->CanPlayerJoinTeam(InPlayerController, FTeamIdentity(SampleTeamName)))
		{
			OutNewTeamName = SampleTeamName;
			return true;
		}
	}
	if (IDGameState->CanPlayerJoinTeam(InPlayerController, FTeamIdentity::Spectators))
	{
		OutNewTeamName = FTeamIdentity::Spectators;
		return true;
	}
	return false;
}

bool AIDGameMode::K2_TrySelectUniqueSlotForPlayerJoiningNewTeam_Implementation(AIDPlayerController* InPlayerController, const FName& InNewTeamName, const TArray<int32>& InFreeUniqueSlotArray, int32& OutNewUniqueSlotIndex) const
{
	check(InFreeUniqueSlotArray.Num() > 0);

	OutNewUniqueSlotIndex = TArray_Random(InFreeUniqueSlotArray);
	return true;
}
//~ End Teams

//~ Begin GhostMode
void AIDGameMode::UnGhostAllPlayerCharacters(const bool bBotsOnly)
{
	for (TActorIterator<APlayerCharacter> SamplePlayerCharacter(GetWorld()); SamplePlayerCharacter; ++SamplePlayerCharacter)
	{
		if (bBotsOnly && SamplePlayerCharacter->IsPlayerControlled())
		{
			continue;
		}
		if (!SamplePlayerCharacter->IsInGhostMode())
		{
			continue;
		}
		SamplePlayerCharacter->RemoveGhostModeEffect();
	}
}
//~ End GhostMode

//~ Begin Skin
/*void AIDGameMode::UpdateAllCharactersSkinType()
{
	for (TActorIterator<APlayerCharacter> SamplePlayerCharacter(GetWorld()); SamplePlayerCharacter; ++SamplePlayerCharacter)
	{
		SamplePlayerCharacter->UpdateSkinTypeFromLevelScriptActor();
	}
}*/
//~ End Skin

//~ Begin Incap
void AIDGameMode::ReviveIncappedPlayerCharacters()
{
	for (TActorIterator<APlayerCharacter> SamplePlayerCharacter(GetWorld()); SamplePlayerCharacter; ++SamplePlayerCharacter)
	{
		if (SamplePlayerCharacter->IsIncapped())
		{
			SamplePlayerCharacter->TryRevive();
		}
	}
}
//~ End Incap

//~ Begin Items
bool AIDGameMode::K2_ShouldSpawnItemDrop_Implementation(const FInventoryItem& InItem, const FVector& InLocation, AIDCharacter_Base* InSpawnInstigator) const
{
	if (InSpawnInstigator == nullptr)
	{
		return true;
	}
	FItemFilterData FilterData;
	FilterData.bFilterItemName = true;
	FilterData.ItemName = InItem.ItemName;
	FilterData.bFilterLocation = true;
	FilterData.Location = InSpawnInstigator->GetPawnViewLocation();
	FilterData.RadiusSquared = FMath::Square(IDGameState->K2_GetInteractMaxDistance(InSpawnInstigator) * 1.5f);
	FilterData.bFilterPawnVisibility = true;
	FilterData.VisibilityTestPawn = InSpawnInstigator;
	FilterData.bFilterUnLimitedPickUp = true;
	FilterData.bUnLimitedPickUp = true;

	return UGameplayFunctionLibrary::GetItemFiltered(this, IDGameState->GetClassData().ItemClass, false, FilterData) == nullptr;
}

void AIDGameMode::K2_ItemActorOnSpawn_Implementation(AIDItem* InItem)
{
	APawn* SpawnInstigator = InItem->GetInstigator();

	if (SpawnInstigator == nullptr)
	{
		return;
	}
	FItemSpawnerFilterData FilterData;
	FilterData.bFilterItemName = true;
	FilterData.ItemName = InItem->GetItem().ItemName;
	FilterData.bFilterLocation = true;
	FilterData.Location = SpawnInstigator->GetPawnViewLocation();
	FilterData.RadiusSquared = FMath::Square(IDGameState->K2_GetInteractMaxDistance(SpawnInstigator) * 1.5f);
	FilterData.bFilterPawnVisibility = true;
	FilterData.VisibilityTestPawn = SpawnInstigator;
	FilterData.bFilterOccupied = true;
	FilterData.bOccupied = false;

	if (AItemSpawner* ItemSpawner = UMappingFunctionLibrary::GetItemSpawnerFiltered(this, AItemSpawner::StaticClass(), true, FilterData))
	{
		ItemSpawner->SetItemAsSpawned(InItem);
	}
}
//~ End Items

//~ Begin NPCs
bool AIDGameMode::K2_SpawnNPC(const TSubclassOf<ANonPlayerCharacter>& InNPCClass, const FVector& InLocation, const FRotator& InRotation)
{
	if (bDisableBlueprintCharacterSpawn_NonPlayerCharacters)
	{
		UE_LOG(LogGameMode, Verbose, TEXT("AIDGameMode::K2_SpawnNPC() suppressed (bDisableBlueprintCharacterSpawn_NonPlayerCharacters == true)"));
		return false;
	}
	return SpawnNPC(InNPCClass, InLocation, InRotation);
}

bool AIDGameMode::SpawnNPC(const TSubclassOf<ANonPlayerCharacter>& InNPCClass, const FVector& InLocation, const FRotator& InRotation)
{
	if (NPCSet.Num() == MaxNPCs)
	{
		return false;
	}
	check(NPCSet.Num() < MaxNPCs);

	FActorSpawnParameters ActorSpawnParams;
	//ActorSpawnParams.Owner = this;
	ActorSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	if (ANonPlayerCharacter* NPCCharacter = GetWorld()->SpawnActor<ANonPlayerCharacter>(InNPCClass, InLocation, InRotation, ActorSpawnParams))
	{
		check(NPCCharacter->Controller);

		NPCSet.Add(NPCCharacter);

		if (Analyst)
		{
			Analyst->OnNPCSpawn(NPCCharacter);
		}
		return true;
	}
	else
	{
		return false;
	}
}

int32 AIDGameMode::K2_SpawnNPCSquad(const FName& InNPCClass, const int32 InSquadSize, const FName& InSpawnPointTag, const int32 InMaxSpawnPoints, const bool bDisableFilters)
{
	if (bDisableBlueprintCharacterSpawn_NonPlayerCharacters)
	{
		UE_LOG(LogGameMode, Verbose, TEXT("AIDGameMode::K2_SpawnNPCSquad() suppressed (bDisableBlueprintCharacterSpawn_NonPlayerCharacters == true)"));
		return 0;
	}
	return SpawnNPCSquad(InNPCClass, InSquadSize, InSpawnPointTag, InMaxSpawnPoints, bDisableFilters);
}

int32 AIDGameMode::SpawnNPCSquad(const FName& InNPCClassName, const int32 InSquadSize, const FName& InSpawnPointTag, const int32 InMaxSpawnPoints, const bool bDisableFilters)
{
	const UDataTable* DataTable = IDGameState->GetClassData().CharacterClassDataTable;

	if (DataTable == nullptr)
	{
		UE_LOG(LogGameMode, Error, TEXT("AIDGameMode::SpawnNPCSquad() CharacterClassDataTable == nullptr!"));
		return 0;
	}
	const FCharacterClassData* ClassData = DataTable->FindRow<FCharacterClassData>(InNPCClassName, FString());

	TSubclassOf<ANonPlayerCharacter> NPCClass = ClassData ? *ClassData->CharacterClass : nullptr;

	if (NPCClass == nullptr)
	{
		UE_LOG(LogGameMode, Error, TEXT("AIDGameMode::SpawnNPCSquad() invalid or unknown class %s!"), *InNPCClassName.ToString());
		return 0;
	}
	TArray<AMappingActor_Base*> EnabledSpawnActorArray = UMappingFunctionLibrary::GetMappingActorsOfClass(this, AMapPointSpawn::StaticClass(), true);
	
	if (EnabledSpawnActorArray.Num() <= 0)
	{
		UE_LOG(LogGameMode, Warning, TEXT("AIDGameMode::SpawnNPCSquad() no AMapPointSpawn actors found at all!"));
		return 0;
	}
	TArray<AActor*> SquadPointSpawnArray;

	for (AActor* SampleActor : EnabledSpawnActorArray)
	{
		if (SampleActor->ActorHasTag(InSpawnPointTag))
		{
			if (SquadPointSpawnArray.Add(SampleActor) >= InMaxSpawnPoints - 1)
			{
				break;
			}
		}
	}
	if (SquadPointSpawnArray.Num() <= 0)
	{
		UE_LOG(LogGameMode, Warning, TEXT("AIDGameMode::SpawnNPCSquad() no AMapPointSpawn actors for NPC type %s found!"), *InNPCClassName.ToString());
		return 0;
	}
	TArray<AActor*> FilteredSquadSpawnPoints = bDisableFilters ? SquadPointSpawnArray : K2_FilterSquadSpawnPoints(InNPCClassName, SquadPointSpawnArray);

	if (FilteredSquadSpawnPoints.Num() <= 0)
	{
		UE_LOG(LogGameMode, Warning, TEXT("AIDGameMode::SpawnNPCSquad() no spawn actors after filtering!"));
		return 0;
	}
	int32 SpawnedNum = 0;

	for (int32 SampleIndex = 0; SampleIndex < InSquadSize; ++SampleIndex)
	{
		AActor* SampleSpawnPoint = FilteredSquadSpawnPoints[SampleIndex % FilteredSquadSpawnPoints.Num()];

		if (SpawnNPC(NPCClass, SampleSpawnPoint->GetActorLocation(), SampleSpawnPoint->GetActorRotation()))
		{
			++SpawnedNum;
		}
		if (NPCSet.Num() == MaxNPCs)
		{
			break;
		}
		check(NPCSet.Num() < MaxNPCs);
	}
	return SpawnedNum;
}

void AIDGameMode::BeginForcedNPCAssault()
{
	if (bNPCAssaultForced)
	{
		return;
	}
	bNPCAssaultForced = true;

	OnForceNPCAssaultStateChangedDelegate.Broadcast();
}

void AIDGameMode::EndForcedNPCAssault()
{
	if (!bNPCAssaultForced)
	{
		return;
	}
	bNPCAssaultForced = false;

	OnForceNPCAssaultStateChangedDelegate.Broadcast();
}

void AIDGameMode::OnNPCDied(ANonPlayerCharacter* InCharacter)
{
	const bool bRemovedNPC = (bool)NPCSet.Remove(InCharacter);

	if (bRemovedNPC && Analyst)
	{
		Analyst->OnNPCDied(InCharacter);
	}
}

TArray<AActor*> AIDGameMode::K2_FilterSquadSpawnPoints_Implementation(const FName& InNPCClass, const TArray<AActor*>& InSpawnActorArray) const
{
	return InSpawnActorArray;
}
//~ End NPCs

//~ Begin Mood
void AIDGameMode::SetCurrentPlayerMoodAdditive(float InAdditive)
{
	CurrentPlayerMoodAdditive = InAdditive;
}

void AIDGameMode::SetCurrentPlayerMoodOverride(float InOverride)
{
	CurrentPlayerMoodOverride = InOverride;
}

float AIDGameMode::GetPlayerMoodValue(APlayerCharacter* InPlayerCharacter) const
{
	float OutPlayerMood = Analyst->GetPlayerMoodValuePreAdjust(InPlayerCharacter);

	OutPlayerMood = K2_AdjustPlayerMoodValue(InPlayerCharacter, OutPlayerMood);

	return OutPlayerMood;
}

float AIDGameMode::K2_AdjustPlayerMoodValue_Implementation(APlayerCharacter* InPlayerCharacter, float InCurrentValue) const
{
	return InCurrentValue;
}
//~ End Mood

//~ Begin Analyst
AAnalyst* AIDGameMode::SpawnAnalyst()
{
	if (Analyst)
	{
		Analyst->Destroy();
	}
	FActorSpawnParameters SpawnInfo;
	SpawnInfo.Owner = this;
	SpawnInfo.Instigator = GetInstigator();
	return GetWorld()->SpawnActor<AAnalyst>(AnalystClass, FTransform(), SpawnInfo);
}
//~ End Analyst

//~ Begin AI
void AIDGameMode::SetAIDisabled(bool bDisabled)
{
	bAIDisabled = bDisabled;

	for (TActorIterator<AIDAIController> SampleController(GetWorld()); SampleController; ++SampleController)
	{
		SampleController->UpdateAIDisabled();
	}
}
//~ End AI

//~ Begin Widgets
void AIDGameMode::SetAllPlayersHUDVisibility(const bool bVisible)
{
	for (TActorIterator<AIDPlayerController> SamplePlayerController(GetWorld()); SamplePlayerController; ++SamplePlayerController)
	{
		SamplePlayerController->SetHUDWidgetVisibility(bVisible);
	}
}
//~ End Widgets

//~ Start PopUp
void AIDGameMode::ShowPopUp(FPopUpCloseSignature InCallbackEvent, const FName& InPopUpType, TArray<FName> InShowToTeamArray, const float InMaxShowTime)
{
	check(IDGameState);

	if (IDGameState->IsPopUpActive())
	{
		UE_LOG(LogGameMode, Error, TEXT("ShowPopUp() called when previous pop=up is not closed!"), *InPopUpType.ToString());
	}
	OnPopUpClose = InCallbackEvent;

	ResetPopUpState();

	IDGameState->SetPopUpInfo({ InPopUpType, InShowToTeamArray });

	GetWorldTimerManager().SetTimer(PopUpCloseHandle, FTimerDelegate::CreateLambda([this]
	{
		TryClosePopUp(true);
	}),
	InMaxShowTime, false);

	UE_LOG(LogGameMode, Log, TEXT("ShowPopUp() for %s pop-up"), *InPopUpType.ToString());
}

void AIDGameMode::TryClosePopUp(const bool bForceClose)
{
	int32 InteractAcceptNum = 0;

	int32 InteractDenyNum = 0;

	int32 InteractSkipNum = 0;

	int32 TotalInteractNum = 0;

	const FPopUpInfo& PopUpInfo = IDGameState->GetPopUpInfo();

	for (APlayerState* SamplePlayerState : IDGameState->PlayerArray)
	{
		if (AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(SamplePlayerState))
		{
			if (IDPlayerState->IsABot())
			{
				continue;
			}
			const FTeamIdentity& SampleTeamIdentity = IDPlayerState->GetTeamIdentity();

			bool bTeamFilterPass = false;

			for (const FName& SampleTeam : PopUpInfo.AffectedTeamArray)
			{
				if (SampleTeamIdentity.TeamName == SampleTeam)
				{
					bTeamFilterPass = true;

					break;
				}
			}
			if (bTeamFilterPass)
			{
				continue;
			}
			if (IDPlayerState->GetCurrentPopUpInteractState() == EPopUpInteract::Accept)
			{
				++InteractAcceptNum;
			}
			else if (IDPlayerState->GetCurrentPopUpInteractState() == EPopUpInteract::Deny)
			{
				++InteractDenyNum;
			}
			else if (IDPlayerState->GetCurrentPopUpInteractState() == EPopUpInteract::Skip)
			{
				++InteractSkipNum;
			}
			++TotalInteractNum;
		}
	}
	UE_LOG(LogGameMode, Log, TEXT("TryClosePopUp() InteractAcceptNum is %i, InteractDenyNum is %i, InteractSkipNum is %i, TotalInteractNum is %i"), InteractAcceptNum, InteractDenyNum, InteractSkipNum, TotalInteractNum);

	if (!bForceClose && InteractAcceptNum + InteractDenyNum + InteractSkipNum < TotalInteractNum)
	{
		return;
	}
	bool bInteractAccept = InteractAcceptNum > InteractDenyNum;

	OnPopUpClose.Execute(bInteractAccept);

	//OnPopUpClose.Unbind();

	GetWorldTimerManager().ClearTimer(PopUpCloseHandle);

	ResetPopUpState();
}

void AIDGameMode::ResetPopUpState()
{
	for (APlayerState* SamplePlayerState : IDGameState->PlayerArray)
	{
		if (AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(SamplePlayerState))
		{
			check(!IDPlayerState->IsABot() || IDPlayerState->GetCurrentPopUpInteractState() == EPopUpInteract::None);

			IDPlayerState->SetCurrentPopUpInteractState(EPopUpInteract::None);
		}
	}
	IDGameState->SetPopUpInfo(FPopUpInfo());
}
//~ End PopUp

//~ Begin Reset
void AIDGameMode::ResetLevelAdvanced(const bool bResetControllers, const bool bResetPlayerStates, const bool bResetPawns, const bool bResetGameMode, const bool bResetOtherActors, const bool bCallLevelScriptActorLevelReset)
{
	if (bResetControllers)
	{
		for (TActorIterator<AController> SampleController(GetWorld()); SampleController; ++SampleController)
		{
			if (APlayerController* SamplePlayerController = Cast<APlayerController>(*SampleController))
			{
				SamplePlayerController->ClientReset();
			}
			SampleController->Reset();
		}
	}
	if (bResetPlayerStates)
	{
		for (APlayerState* SamplePlayerState : IDGameState->PlayerArray)
		{
			SamplePlayerState->Reset();
		}
	}
	if (bResetPawns)
	{
		for (TActorIterator<APawn> SamplePawn(GetWorld()); SamplePawn; ++SamplePawn)
		{
			SamplePawn->Reset();
		}
	}
	if (bResetOtherActors)
	{
		for (FActorIterator ActorIterator(GetWorld()); ActorIterator; ++ActorIterator)
		{
			AActor* SampleActor = *ActorIterator;

			if (IsValid(SampleActor) &&
				SampleActor != this &&
				!SampleActor->IsA<AController>() &&
				!SampleActor->IsA<APlayerState>() &&
				!SampleActor->IsA<APawn>() &&
				ShouldReset(SampleActor))
			{
				SampleActor->Reset();
			}
		}
	}
	if (bResetGameMode)
	{
		Reset();
	}
	if (bCallLevelScriptActorLevelReset)
	{
		if (IDLevelScriptActor)
		{
			IDLevelScriptActor->LevelReset();
		}
	}
}

void AIDGameMode::CleanUpActors(const bool bSkipIfInfoActor, const bool bSkipIfNotMovableRoot, const bool bSkipIfNoPrimitiveComponents)
{
	ULevel* GameModeLevel = GetLevel();

	for (FActorIterator ActorIterator(GetWorld()); ActorIterator; ++ActorIterator)
	{
		AActor* SampleActor = *ActorIterator;

		if (!IsValid(SampleActor))
		{
			continue;
		}
		if (bSkipIfInfoActor && SampleActor->IsA<AInfo>())
		{
			continue;
		}
		if (bSkipIfNotMovableRoot && SampleActor->IsRootComponentMovable())
		{
			continue;
		}
		if (bSkipIfNoPrimitiveComponents && SampleActor->FindComponentByClass(UPrimitiveComponent::StaticClass()))
		{
			continue;
		}
		SampleActor->Destroy();
	}
}
//~ End Reset

//~ Begin Miscellaneous
void AIDGameMode::ReturnToLobby()
{
	ProcessServerTravel(UGameMapsSettings::GetGameDefaultMap());
}
//~ End Miscellaneous
