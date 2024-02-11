// Scientific Ways

#include "Framework/IDGameMode_Base.h"

#include "Assets/Addons/GameModeDataAsset.h"

#include "Framework/IDHUD.h"
#include "Framework/IDGameSession.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDSaveGame_Base.h"
#include "Framework/IDGameState_Base.h"
#include "Framework/IDServerStatReplicator.h"
#include "Framework/IDPlayerController_Base.h"

#include "Gameplay/IDSpectatorPawn.h"

AIDGameMode_Base::AIDGameMode_Base()
{
	bStartPlayersAsSpectators = false;
	bUseSeamlessTravel = true;
	bDestroyAIControllersOnStartToLeaveMap = true;

	GameSessionClass = AIDGameSession::StaticClass();
	GameStateClass = AIDGameState_Base::StaticClass();
	PlayerControllerClass = AIDPlayerController_Base::StaticClass();
	PlayerStateClass = AIDPlayerState::StaticClass();
	HUDClass = AIDHUD::StaticClass();
	DefaultPawnClass = AIDSpectatorPawn::StaticClass();
	SpectatorClass = AIDSpectatorPawn::StaticClass();
	ReplaySpectatorPlayerControllerClass = AIDPlayerController_Base::StaticClass();
	ServerStatReplicatorClass = AIDServerStatReplicator::StaticClass();

	CurrentSaveGameSlot = TEXT("");
	CurrentSaveGameUserIndex = 0;
}

//~ Begin Initialize
void AIDGameMode_Base::InitGame(const FString& InMapName, const FString& InOptions, FString& InOutErrorMessage) // AGameModeBase
{
	Super::InitGame(InMapName, InOptions, InOutErrorMessage);

	SessionSeed = BP_InitSessionSeed();
	BP_InitOptions(InOptions);

	UIDGameInstance* IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);
	IDGameInstance->MoveTravelJoiningPlayerArrayTo(LobbyJoiningPlayerArray);

	if (LobbyJoiningPlayerArray.Num() > 0)
	{
		BP_OnLobbyJoiningPlayerArrayInitialized();
	}
}

void AIDGameMode_Base::InitGameState() // AGameModeBase
{
	Super::InitGameState();

	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(IDGameState_Base);
	IDGameState_Base->InitGameSettings();

	BP_OnInitGameState();
}

void AIDGameMode_Base::StartPlay() // AGameModeBase
{
	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(IDGameState_Base);

	const FIDGameSettings& GameSettings = IDGameState_Base->GetGameSettings();
	if (!GameSettings.SaveGameSlot.IsEmpty())
	{
		SetCurrentSaveGameSlotAndLoad(GameSettings.SaveGameSlot, GameSettings.SaveGameUserIndex);
	}
	Super::StartPlay(); // GameState->HandleBeginPlay()
}
//~ End Initialize

//~ Begin Travel
void AIDGameMode_Base::ProcessServerTravel(const FString& InURL, bool bInAbsolute) // AGameModeBase
{
	if (GetWorld()->WorldType == EWorldType::PIE && bUseSeamlessTravel && !FParse::Param(FCommandLine::Get(), TEXT("MultiprocessOSS")))
	{
		if (!IConsoleManager::Get().FindConsoleVariable(TEXT("net.AllowPIESeamlessTravel"))->GetInt())
		{
			GEngine->AddOnScreenDebugMessage(-1, 60.0f, FColor::Red, FString::Printf(TEXT("AIDGameMode_Base::ProcessServerTravel() Seamless travel is disabled in PIE, set net.AllowPIESeamlessTravel=1 to enable!")), true, { 1.2f, 1.2f });
		}
	}
	Super::ProcessServerTravel(InURL, bInAbsolute);
}

void AIDGameMode_Base::PostSeamlessTravel() // AGameModeBase
{
	Super::PostSeamlessTravel();

	
}

void AIDGameMode_Base::StartToLeaveMap() // AGameModeBase
{
	Super::StartToLeaveMap();

	if (bDestroyAIControllersOnStartToLeaveMap)
	{
		for (TActorIterator<AAIController> SampleAI(GetWorld()); SampleAI; ++SampleAI)
		{
			SampleAI->Destroy();
		}
	}
}
//~ End Travel

//~ Begin Session
int32 AIDGameMode_Base::BP_InitSessionSeed_Implementation() const
{
	return FMath::Rand();
}
//~ End Session

//~ Begin Login
bool AIDGameMode_Base::HasAllLobbyPlayersJoined() const
{
	return LobbyJoiningPlayerArray.IsEmpty();
}

void AIDGameMode_Base::PostLogin(APlayerController* InPlayerController) // AGameModeBase
{
	Super::PostLogin(InPlayerController);
	//check(!LobbyJoiningPlayerArray.Contains(InPlayerController->PlayerState->GetUniqueId()));
	RemovePlayerFromLobbyJoiningArray(InPlayerController);
}

void AIDGameMode_Base::Logout(AController* InController) // AGameModeBase
{
	Super::Logout(InController);
	RemovePlayerFromLobbyJoiningArray(InController);
}

void AIDGameMode_Base::HandleStartingNewPlayer_Implementation(APlayerController* InPlayerController) // AGameModeBase
{
	AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(InPlayerController->PlayerState);
	check(IDPlayerState);

	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(IDGameState_Base);

	const FTeamIdentity& JoinTeamIdentity = IDPlayerState->GetTeamIdentity(); // Join team identity handles cases when game was not saved

	if (JoinTeamIdentity != FTeamIdentity::None)
	{
		if (IDGameState_Base->CanPlayerJoinTeam(IDPlayerState, JoinTeamIdentity))
		{
			OnPlayerJoinTeam(IDPlayerState, JoinTeamIdentity);
		}
		else
		{
			UE_LOG(LogGameMode, Error, TEXT("AIDGameMode_Base::HandleStartingNewPlayer_Implementation() %s can't join team from IDPlayerState %s"), *IDPlayerState->GetName(), *JoinTeamIdentity.ToString());
		}
	}
	else
	{
		Super::HandleStartingNewPlayer_Implementation(InPlayerController);
	}
}

bool AIDGameMode_Base::MustSpectate_Implementation(APlayerController* InPlayerController) const // AGameModeBase
{
	//TScriptInterface<ITeamInterface> PlayerTeamInterface = InPlayerController;
	//return PlayerTeamInterface->IsSpectator();
	return Super::MustSpectate_Implementation(InPlayerController);
}

void AIDGameMode_Base::RemovePlayerFromLobbyJoiningArray(AController* InController)
{
	if (LobbyJoiningPlayerArray.Remove(InController->PlayerState->GetUniqueId()) > 0)
	{
		if (LobbyJoiningPlayerArray.IsEmpty())
		{
			BP_OnAllLobbyPlayersJoined();
		}
	}
}

void AIDGameMode_Base::BP_OnAllLobbyPlayersJoined_Implementation()
{
	
}
//~ End Login

//~ Begin Restart
void AIDGameMode_Base::RestartAllPlayerControllers()
{
	for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
	{
		APlayerController* PlayerController = Iterator->Get();

		if (PlayerCanRestart(PlayerController))
		{
			RestartPlayer(PlayerController);
		}
	}
}

void AIDGameMode_Base::HandlePlayerNoTeam(AIDPlayerState* InPlayerState)
{
	check(InPlayerState->GetTeamName().IsNone());

	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(IDGameState_Base);

	FTeamIdentity NewTeamIdentity = FTeamIdentity::None;
	BP_TryGetPreferredTeamIdentityForNewPlayer(InPlayerState, NewTeamIdentity);

	if (NewTeamIdentity.TeamName.IsNone())
	{
		if (BP_TryGetNewTeamForNewPlayer(InPlayerState, NewTeamIdentity.TeamName))
		{
			if (IDGameState_Base->CanPlayerJoinTeam(InPlayerState, NewTeamIdentity))
			{
				OnPlayerJoinTeam(InPlayerState, NewTeamIdentity);
			}
			else
			{
				UE_LOG(LogGameMode, Error, TEXT("AIDGameMode_Base::HandlePlayerNoTeam() %s can't join team from BP_TryGetNewTeamForNewPlayer() \"%s\""), *InPlayerState->GetName(), *NewTeamIdentity.ToString());
			}
		}
	}
	else if (IDGameState_Base->CanPlayerJoinTeam(InPlayerState, NewTeamIdentity))
	{
		OnPlayerJoinTeam(InPlayerState, NewTeamIdentity);
	}
}

void AIDGameMode_Base::RestartPlayer(AController* InController) // AGameModeBase
{
	if (InController == nullptr || InController->IsPendingKillPending())
	{
		return;
	}
	AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(InController->PlayerState);
	check(IDPlayerState);

	if (IDPlayerState->GetTeamName().IsNone())
	{
		HandlePlayerNoTeam(IDPlayerState);
		return;
	}
	Super::RestartPlayer(InController);
}
//~ End Restart

//~ Begin Teams
void AIDGameMode_Base::OnPlayerJoinTeam(AIDPlayerState* InPlayerState, const FTeamIdentity& InNewTeamIdentity)
{
	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(InPlayerState && IDGameState_Base);
	FTeamIdentity AdjustedTeamIdentity = InNewTeamIdentity;

	if (AdjustedTeamIdentity.UniqueSlotIndex == INDEX_NONE)
	{
		int32 NewUniqueSlotIndex = INDEX_NONE;

		TArray<int32> FreeUniqueSlotArray;
		IDGameState_Base->GetTeamFreeUniqueSlotIndexArray(AdjustedTeamIdentity.TeamName, FreeUniqueSlotArray);

		if (FreeUniqueSlotArray.Num() > 0)
		{
			if (BP_TrySelectUniqueSlotForPlayerJoiningNewTeam(InPlayerState, AdjustedTeamIdentity.TeamName, FreeUniqueSlotArray, NewUniqueSlotIndex))
			{
				AdjustedTeamIdentity.UniqueSlotIndex = NewUniqueSlotIndex;
			}
		}
	}
	// UniqueSlotIndex may be valid now
	if (AdjustedTeamIdentity.UniqueSlotIndex != INDEX_NONE)
	{
		FUniqueSlot& UniqueSlot = IDGameState_Base->GetTeamUniqueSlotEditable(AdjustedTeamIdentity);
		UniqueSlot.PlayerState = InPlayerState;
	}
	InPlayerState->SetTeamIdentity(AdjustedTeamIdentity);

	if (APlayerController* PlayerController = Cast<APlayerController>(InPlayerState->GetOwner()))
	{
		if (AdjustedTeamIdentity.TeamName == FTeamIdentity::Spectators)
		{
			PlayerController->ChangeState(NAME_Spectating);
			PlayerController->ClientGotoState(NAME_Spectating);
		}
		else
		{
			//PlayerController->ChangeState(NAME_Playing);

			if (PlayerCanRestart(PlayerController))
			{
				RestartPlayer(PlayerController);
			}
		}
	}
	IDGameState_Base->OnTeamDataChanged.Broadcast();

	if (CurrentSaveGameObject)
	{
		CurrentSaveGameObject->UpdatePlayerTeamPreferencesData(InPlayerState);
	}
}

void AIDGameMode_Base::OnPlayerLeaveTeam(AIDPlayerState* InPlayerState, const FTeamIdentity& InOldTeamIdentity)
{
	BP_HandlePlayerLeaveTeam(InPlayerState, InOldTeamIdentity);

	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(InPlayerState && IDGameState_Base);

	if (InOldTeamIdentity.UniqueSlotIndex != INDEX_NONE)
	{
		FUniqueSlot& UniqueSlot = IDGameState_Base->GetTeamUniqueSlotEditable(InOldTeamIdentity);
		check(UniqueSlot.PlayerState == InPlayerState);
		UniqueSlot.PlayerState = nullptr;
	}
	InPlayerState->SetTeamIdentity(FTeamIdentity::None);
	IDGameState_Base->OnTeamDataChanged.Broadcast();

	/*if (CurrentSaveGameObject)
	{
		CurrentSaveGameObject->UpdatePlayerTeamPreferencesData(InPlayerState);
	}*/
}

void AIDGameMode_Base::AddTeamScore(const FName& InTeamName, int32 InScore, const bool bInOverride)
{
	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(IDGameState_Base);

	FTeamData& TeamData = IDGameState_Base->GetTeamDataEditable(InTeamName);

	if (bInOverride)
	{
		TeamData.TeamScore = InScore;
	}
	else
	{
		TeamData.TeamScore += InScore;
	}
	IDGameState_Base->OnTeamDataChanged.Broadcast();
}

void AIDGameMode_Base::SwapTeams(const FName& InFirstTeamName, const FName& InSecondTeamName, const bool bInSwapScore)
{
	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(IDGameState_Base);

	const FTeamDefinition& FirstTeamDefinition = IDGameState_Base->GetTeamDefinition(InFirstTeamName);
	const FTeamDefinition& SecondTeamDefinition = IDGameState_Base->GetTeamDefinition(InSecondTeamName);

	FTeamData& FirstTeamData = IDGameState_Base->GetTeamDataEditable(InFirstTeamName);
	FTeamData& SecondTeamData = IDGameState_Base->GetTeamDataEditable(InSecondTeamName);

	if (bInSwapScore)
	{
		Swap(FirstTeamData.TeamScore, SecondTeamData.TeamScore);
	}
	int32 MaxPlayersToSwap = FMath::Min(FirstTeamDefinition.MaxHumanPlayers, SecondTeamDefinition.MaxHumanPlayers);

	TArray<AIDPlayerState*> FirstTeamPlayers;
	IDGameState_Base->GetTeamPlayerStateArray(InFirstTeamName, FirstTeamPlayers, true);
	FirstTeamPlayers.SetNum(FMath::Min(MaxPlayersToSwap, FirstTeamPlayers.Num()));

	TArray<AIDPlayerState*> SecondTeamPlayers;
	IDGameState_Base->GetTeamPlayerStateArray(InSecondTeamName, SecondTeamPlayers, true);
	SecondTeamPlayers.SetNum(FMath::Min(MaxPlayersToSwap, SecondTeamPlayers.Num()));

	TArray<FTeamIdentity> FirstTeamIdentityArray;
	TArray<FTeamIdentity> SecondTeamIdentityArray;

	for (AIDPlayerState* SamplePlayer : FirstTeamPlayers)
	{
		check(SamplePlayer);
		FTeamIdentity& TeamIdentity = FirstTeamIdentityArray.Add_GetRef(SamplePlayer->GetTeamIdentity());
		OnPlayerLeaveTeam(SamplePlayer, TeamIdentity);
	}
	for (AIDPlayerState* SamplePlayer : SecondTeamPlayers)
	{
		check(SamplePlayer);
		FTeamIdentity& TeamIdentity = SecondTeamIdentityArray.Add_GetRef(SamplePlayer->GetTeamIdentity());
		OnPlayerLeaveTeam(SamplePlayer, SamplePlayer->GetTeamIdentity());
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
	IDGameState_Base->OnTeamDataChanged.Broadcast();
	BP_OnTeamsWereSwapped(InFirstTeamName, InSecondTeamName, bInSwapScore);
}

bool AIDGameMode_Base::BP_TrySelectUniqueSlotForPlayerJoiningNewTeam_Implementation(AIDPlayerState* InPlayerState, const FName& InNewTeamName, const TArray<int32>& InFreeUniqueSlotArray, int32& OutNewUniqueSlotIndex) const
{
	check(InFreeUniqueSlotArray.Num() > 0);
	OutNewUniqueSlotIndex = InFreeUniqueSlotArray[0];
	return true;
}

bool AIDGameMode_Base::BP_TryGetNewTeamForNewPlayer_Implementation(AIDPlayerState* InPlayerState, FName& OutNewTeamName) const
{
	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(IDGameState_Base);

	TArray<FName> FilteredTeamNameArray;
	IDGameState_Base->FilterTeamsFillPercentage(FilteredTeamNameArray);
	Algo::Reverse(FilteredTeamNameArray);

	for (const FName& SampleTeamName : FilteredTeamNameArray)
	{
		if (IDGameState_Base->CanPlayerJoinTeam(InPlayerState, FTeamIdentity(SampleTeamName)))
		{
			OutNewTeamName = SampleTeamName;
			return true;
		}
	}
	if (IDGameState_Base->CanPlayerJoinTeam(InPlayerState, FTeamIdentity::Spectators))
	{
		OutNewTeamName = FTeamIdentity::Spectators;
		return true;
	}
	return false;
}

bool AIDGameMode_Base::BP_TryGetPreferredTeamIdentityForNewPlayer_Implementation(AIDPlayerState* InPlayerState, FTeamIdentity& OutTeamIdentity) const
{
	if (CurrentSaveGameObject)
	{
		FPlayerTeamPreferences Preferences;
		if (CurrentSaveGameObject->TryGetPlayerTeamPreferencesData(InPlayerState->GetUniqueId(), Preferences))
		{
			AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
			check(IDGameState_Base);

			int32 UniqueSlotIndex = INDEX_NONE;
			IDGameState_Base->TryFindTeamUniqueSlotWithCharacterClass(Preferences.LastTeamName, Preferences.LastUniqueSlotPlayerCharacterClass, UniqueSlotIndex);
			if (UniqueSlotIndex != INDEX_NONE)
			{
				OutTeamIdentity = { Preferences.LastTeamName, UniqueSlotIndex };
				return true;
			}
		}
	}
	return false;
}

void AIDGameMode_Base::BP_HandlePlayerLeaveTeam_Implementation(AIDPlayerState* InPlayerState, const FTeamIdentity& InTeamIdentity)
{
	AIDPlayerController_Base* PlayerController = InPlayerState->GetOwner<AIDPlayerController_Base>();
	check(PlayerController);
	PlayerController->UnPossess();
}
//~ End Teams

//~ Begin SaveGame
FString AIDGameMode_Base::GetLocalSaveGameSlotsPath() const
{
	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(IDGameState_Base);
	const FIDGameSettings& GameSettings = IDGameState_Base->GetGameSettings();
	return TEXT("GameModes/") + (GameSettings.GameModeDataAsset ? GameSettings.GameModeDataAsset->UniqueName : TEXT("BadSaves")) + TEXT("/");
}

class FFindSavesVisitor : public IPlatformFile::FDirectoryVisitor
{
public:
	FFindSavesVisitor() {}

	virtual bool Visit(const TCHAR* InFilenameOrDirectory, bool bInIsDirectory) override // FDirectoryVisitor
	{
		if (!bInIsDirectory)
		{
			FString FullFilePath(InFilenameOrDirectory);
			if (FPaths::GetExtension(FullFilePath) == TEXT("sav"))
			{
				FString CleanFilename = FPaths::GetBaseFilename(FullFilePath);
				CleanFilename = CleanFilename.Replace(TEXT(".sav"), TEXT(""));
				SaveGameSlotArray.Add(CleanFilename);
			}
		}
		return true;
	}
	TArray<FString> SaveGameSlotArray;
};

void AIDGameMode_Base::GetAllSaveGameSlotsArray(TArray<FString>& OutArray) const
{
	FString SavesFolder = FPaths::ProjectSavedDir() + TEXT("SaveGames/") + GetLocalSaveGameSlotsPath();

	if (!SavesFolder.IsEmpty())
	{
		FFindSavesVisitor Visitor;
		FPlatformFileManager::Get().GetPlatformFile().IterateDirectory(*SavesFolder, Visitor);
		OutArray = Visitor.SaveGameSlotArray;
	}
}

UIDSaveGame_Base* AIDGameMode_Base::GetCurrentSaveGameData(FString& OutSlot, int32& OutUserIndex) const
{
	OutSlot = CurrentSaveGameSlot;
	OutUserIndex = CurrentSaveGameUserIndex;
	return CurrentSaveGameObject;
}

void AIDGameMode_Base::SetCurrentSaveGameSlotAndLoad(const FString& InSaveGameSlot, const int32 InUserIndex, const bool bInAsync, const bool bInSyncCreateIfNotFound, const bool bInUpdateGameSettings)
{
	if (InSaveGameSlot.IsEmpty())
	{
		UE_LOG(LogGameMode, Warning, TEXT("AIDGameMode_Base::SetCurrentSaveGameSlotAndLoad() called with empty InSaveGameSlot! Cancelled."));
		return;
	}
	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(IDGameState_Base);

	CurrentSaveGameSlot = InSaveGameSlot;
	CurrentSaveGameUserIndex = InUserIndex;

	if (bInUpdateGameSettings)
	{
		IDGameState_Base->SetGameSettingsSaveGameData(CurrentSaveGameSlot, CurrentSaveGameUserIndex);
	}
	LoadSaveGameFromCurrentSlot(bInAsync, bInSyncCreateIfNotFound);
}

void AIDGameMode_Base::ClearCurrentSaveGameSlot(const bool bInUpdateGameSettings)
{
	AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
	check(IDGameState_Base);

	CurrentSaveGameSlot = FString();
	CurrentSaveGameUserIndex = 0;

	if (bInUpdateGameSettings)
	{
		IDGameState_Base->SetGameSettingsSaveGameData(CurrentSaveGameSlot, CurrentSaveGameUserIndex);
	}
	HandleSaveGameSlotChanged(CurrentSaveGameSlot, CurrentSaveGameUserIndex, nullptr);
}

void AIDGameMode_Base::SaveGameToCurrentSlot(const bool bInAsync)
{
	if (CurrentSaveGameSlot.IsEmpty() || CurrentSaveGameObject == nullptr)
	{
		UE_LOG(LogGameMode, Warning, TEXT("AIDGameMode_Base::SaveGameToCurrentSlot() called with empty CurrentSaveGameSlot or CurrentSaveGameObject == nullptr! Cancelled."));
		return;
	}
	FString FullSaveGameSlotPath = GetLocalSaveGameSlotsPath() + CurrentSaveGameSlot;

	if (bInAsync)
	{
		UGameplayStatics::AsyncSaveGameToSlot(CurrentSaveGameObject, FullSaveGameSlotPath, CurrentSaveGameUserIndex, FAsyncSaveGameToSlotDelegate::CreateUObject(this, &AIDGameMode_Base::BP_OnAsyncSaveGameToSlotFinishedSaving));
	}
	else
	{
		UGameplayStatics::SaveGameToSlot(CurrentSaveGameObject, FullSaveGameSlotPath, CurrentSaveGameUserIndex);
	}
}

void AIDGameMode_Base::LoadSaveGameFromCurrentSlot(const bool bInAsync, const bool bInSyncCreateIfNotFound)
{
	if (CurrentSaveGameSlot.IsEmpty())
	{
		UE_LOG(LogGameMode, Warning, TEXT("AIDGameMode_Base::LoadSaveGameFromCurrentSlot() called with empty CurrentSaveGameSlot! Cancelled."));
		return;
	}
	FString FullSaveGameSlotPath = GetLocalSaveGameSlotsPath() + CurrentSaveGameSlot;

	if (UGameplayStatics::DoesSaveGameExist(FullSaveGameSlotPath, CurrentSaveGameUserIndex))
	{
		if (bInAsync)
		{
			UGameplayStatics::AsyncLoadGameFromSlot(FullSaveGameSlotPath, CurrentSaveGameUserIndex, FAsyncLoadGameFromSlotDelegate::CreateUObject(this, &AIDGameMode_Base::HandleSaveGameSlotChanged));
		}
		else
		{
			USaveGame* LoadedSaveGameObject = UGameplayStatics::LoadGameFromSlot(FullSaveGameSlotPath, CurrentSaveGameUserIndex);
			HandleSaveGameSlotChanged(CurrentSaveGameSlot, CurrentSaveGameUserIndex, LoadedSaveGameObject);
		}
	}
	else if (bInSyncCreateIfNotFound)
	{
		AIDGameState_Base* IDGameState_Base = Cast<AIDGameState_Base>(GameState);
		check(IDGameState_Base);

		if (TSoftClassPtr<UIDSaveGame_Base> SaveGameClass = IDGameState_Base->GetSaveGameClass())
		{
			USaveGame* NewSaveGameObject = UGameplayStatics::CreateSaveGameObject(SaveGameClass.LoadSynchronous());

			if (UIDSaveGame_Base* BaseSaveGameObject = Cast<UIDSaveGame_Base>(NewSaveGameObject))
			{
				BaseSaveGameObject->SessionSeed = SessionSeed;
			}
			HandleSaveGameSlotChanged(CurrentSaveGameSlot, CurrentSaveGameUserIndex, NewSaveGameObject);
		}
	}
}

void AIDGameMode_Base::HandleSaveGameSlotChanged(const FString& InSaveGameSlot, const int32 InUserIndex, USaveGame* InSaveGameObject)
{
	CurrentSaveGameObject = Cast<UIDSaveGame_Base>(InSaveGameObject);

	if (CurrentSaveGameObject)
	{
		SessionSeed = CurrentSaveGameObject->SessionSeed;
	}
	BP_HandleSaveGameSlotChanged(CurrentSaveGameSlot, CurrentSaveGameUserIndex, CurrentSaveGameObject);
}
//~ End SaveGame
