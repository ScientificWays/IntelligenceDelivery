// Scientific Ways

#include "Framework/IDGameInstance.h"

#include "Assets/IDAssetManager.h"
#include "Assets/Addons/GameModeDataAsset.h"

#include "Framework/IDGameState_Base.h"
#include "Framework/IDGameUserSettings.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/PlayerCharacter.h"

#include "MoviePlayer.h"
#include "Online/OnlineSessionNames.h"

UIDGameInstance::UIDGameInstance()
{
//~ Begin Session
	OnCreateSessionCompleteDelegate = FOnCreateSessionCompleteDelegate::CreateUObject(this, &UIDGameInstance::OnCreateSessionComplete);

	OnStartSessionCompleteDelegate = FOnStartSessionCompleteDelegate::CreateUObject(this, &UIDGameInstance::OnStartSessionComplete);
	OnFindSessionsCompleteDelegate = FOnFindSessionsCompleteDelegate::CreateUObject(this, &UIDGameInstance::OnFindSessionsComplete);

	OnSessionUserInviteAcceptedDelegate = FOnSessionUserInviteAcceptedDelegate::CreateUObject(this, &UIDGameInstance::OnSessionUserInviteAccepted);
//~ End Session
}

//~ Begin Initialize
void UIDGameInstance::Init()
{
	Super::Init();

	FWorldDelegates::OnSeamlessTravelStart.AddUObject(this, &UIDGameInstance::OnSeamlessTravelStart);

	FCoreUObjectDelegates::PreLoadMap.AddUObject(this, &UIDGameInstance::OnPreLoadMap);
	FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &UIDGameInstance::PostLoadMapWithWorld);

	IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());//OnlineSub->GetSessionInterface();
	
	if (SessionInterface.IsValid())
	{
		OnSessionUserInviteAcceptedDelegateHandle = SessionInterface->AddOnSessionUserInviteAcceptedDelegate_Handle(OnSessionUserInviteAcceptedDelegate);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 60.0f, FColor::Red, "Failed to load SessionInterface");
	}
	SetShouldReloadAddons(true);

	UIDGameUserSettings::GetIDGameUserSettings()->ApplyAudioSettings(this);
}

void UIDGameInstance::Shutdown()
{
	IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());

	if (SessionInterface.IsValid())
	{
		SessionInterface->ClearOnSessionUserInviteAcceptedDelegate_Handle(OnSessionUserInviteAcceptedDelegateHandle);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 60.0f, FColor::Red, "Failed to load SessionInterface");
	}
	Super::Shutdown();
}
//~ End Initialize

//~ Begin Travel
void UIDGameInstance::OnSeamlessTravelStart(UWorld* InCurrentWorld, const FString& InMapName)
{
	if (!IsRunningDedicatedServer())
	{
		UWidgetLayoutLibrary::RemoveAllWidgets(this);
	}
}

void UIDGameInstance::OnPreLoadMap(const FString& InMapName)
{
	if (!IsRunningDedicatedServer())
	{
		FLoadingScreenAttributes LoadingScreen;
		LoadingScreen.bAutoCompleteWhenLoadingCompletes = false;
		LoadingScreen.WidgetLoadingScreen = FLoadingScreenAttributes::NewTestLoadingScreenWidget();

		GetMoviePlayer()->SetupLoadingScreen(LoadingScreen);
	}
}

void UIDGameInstance::PostLoadMapWithWorld(UWorld* InNewWorld)
{

}

void UIDGameInstance::UpdateTravelGameSettings(const FIDGameSettings& InGameSettings)
{
	TravelGameSettings = InGameSettings;
}

void UIDGameInstance::UpdateTravelJoiningPlayerArray()
{
	TravelJoiningPlayerArray.Empty();

	for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
	{
		if (APlayerState* SamplePlayerState = Iterator->Get()->PlayerState)
		{
			TravelJoiningPlayerArray.Add(SamplePlayerState->GetUniqueId());
		}
	}
}

void UIDGameInstance::UpdateTravelTeamUniqueSlotClassOverrideData(const TArray<FTeamData>& InTeamDataArray)
{
	TravelTeamUniqueSlotClassOverrideDataMap.Empty(InTeamDataArray.Num());

	AIDGameState_Base* IDGameState_Base = GetWorld()->GetGameState<AIDGameState_Base>();
	check(IDGameState_Base);

	for (const FTeamData& SampleSlotData : InTeamDataArray)
	{
		const FName& SampleTeamName = SampleSlotData.TeamName;
		FTeamUniqueSlotClassOverrideData& NewTeamUniqueSlotClassData = TravelTeamUniqueSlotClassOverrideDataMap.Add(SampleTeamName, FTeamUniqueSlotClassOverrideData());

		for (int32 SampleIndex = 0; SampleIndex < SampleSlotData.UniqueSlotArray.Num(); ++SampleIndex)
		{
			const FUniqueSlot& SampleSlot = SampleSlotData.UniqueSlotArray[SampleIndex];
			if (IDGameState_Base->BP_ShouldRememberTravelTeamUniqueSlotClassOverrideData(SampleTeamName, SampleSlot, SampleIndex))
			{
				NewTeamUniqueSlotClassData.IndexClassMap.Add(SampleIndex, SampleSlot.PlayerCharacterClass);
			}
		}
	}
}

void UIDGameInstance::MoveTravelGameSettingsTo(FIDGameSettings& InOutGameSettings)
{
	if (TravelGameSettings.GameModeDataAsset)
	{
		InOutGameSettings.GameModeDataAsset = TravelGameSettings.GameModeDataAsset;

		InOutGameSettings.SaveGameSlot = TravelGameSettings.SaveGameSlot;
		InOutGameSettings.SaveGameUserIndex = TravelGameSettings.SaveGameUserIndex;
	}
	if (TravelGameSettings.MapDataAsset)
	{
		InOutGameSettings.MapDataAsset = TravelGameSettings.MapDataAsset;
	}
	TravelGameSettings = FIDGameSettings();
}

void UIDGameInstance::MoveTravelJoiningPlayerArrayTo(TArray<FUniqueNetIdRepl>& InOutPlayerArray)
{
	InOutPlayerArray.Empty();
	Swap(InOutPlayerArray, TravelJoiningPlayerArray);
}

void UIDGameInstance::MoveTravelTeamUniqueSlotClassOverrideDataTo(TMap<FName, FTeamUniqueSlotClassOverrideData>& InOutDataMap)
{
	for (TPair<FName, FTeamUniqueSlotClassOverrideData>& SampleTravelTeamData : TravelTeamUniqueSlotClassOverrideDataMap)
	{
		FTeamUniqueSlotClassOverrideData& SampleGameStateTeamData = InOutDataMap.FindOrAdd(SampleTravelTeamData.Key);

		for (TPair<int32, TSubclassOf<APlayerCharacter>>& SampleTravelTeamClassData : SampleTravelTeamData.Value.IndexClassMap)
		{
			SampleGameStateTeamData.IndexClassMap.Add(SampleTravelTeamClassData);
		}
	}
	TravelTeamUniqueSlotClassOverrideDataMap.Empty();
}
//~ End Travel

//~ Begin Session
void UIDGameInstance::CreateSession(APlayerController* InPlayerController, int32 InPublicConnections, int32 InPrivateConnections, const FIDSessionSettings& InSessionSettings)
{
	SessionPlayerController = InPlayerController;

	FOnlineSubsystemBPCallHelperExposed Helper(TEXT("CreateSession"), GetWorld());
	Helper.QueryIDFromPlayerController(SessionPlayerController);

	if (Helper.IsValid())
	{
		IOnlineSessionPtr Sessions = Helper.OnlineSub->GetSessionInterface();

		if (Sessions.IsValid())
		{
			OnCreateSessionCompleteDelegateHandle = Sessions->AddOnCreateSessionCompleteDelegate_Handle(OnCreateSessionCompleteDelegate);

			FOnlineSessionSettings Settings;
			Settings.NumPublicConnections = InPublicConnections;
			Settings.NumPrivateConnections = InPrivateConnections;
			Settings.bShouldAdvertise = InSessionSettings.bShouldAdvertise;
			Settings.bAllowJoinInProgress = InSessionSettings.bAllowJoinInProgress;
			Settings.bIsLANMatch = InSessionSettings.bIsLANMatch;
			Settings.bIsDedicated = InSessionSettings.bIsDedicated;
			Settings.bUsesStats = InSessionSettings.bUsesStats;
			Settings.bAllowInvites = InSessionSettings.bAllowInvites;
			Settings.bUsesPresence = InSessionSettings.bUsesPresence;
			Settings.bAllowJoinViaPresence = InSessionSettings.bAllowJoinViaPresence;
			Settings.bAllowJoinViaPresenceFriendsOnly = InSessionSettings.bAllowJoinViaPresenceFriendsOnly;
			Settings.bAntiCheatProtected = InSessionSettings.bAntiCheatProtected;
			Settings.bUseLobbiesIfAvailable = InSessionSettings.bUseLobbiesIfAvailable;
			Settings.bUseLobbiesVoiceChatIfAvailable = InSessionSettings.bUseLobbiesVoiceChatIfAvailable;

			check(!InSessionSettings.bIsDedicated || !InSessionSettings.bUsesPresence);

			if (!InSessionSettings.bIsDedicated)
			{
				if (SessionPlayerController && Helper.UserID.IsValid())
				{
					bool bSuccess = Sessions->CreateSession(*Helper.UserID, NAME_GameSession, Settings);

					if (!bSuccess)
					{
						FFrame::KismetExecutionMessage(TEXT("CreateSession returned false"), ELogVerbosity::Error);
					}
				}
				else
				{
					FFrame::KismetExecutionMessage(TEXT("Invalid Player controller when attempting to start a session"), ELogVerbosity::Warning);

					Sessions->ClearOnCreateSessionCompleteDelegate_Handle(OnCreateSessionCompleteDelegateHandle);
					BP_StartSessionCallback(FString(), /*bWasSuccessful =*/ false); // Fail immediately
				}
			}
			else
			{
				Sessions->CreateSession(0, NAME_GameSession, Settings);
			}
			return; // BP_StartSessionCallback will get called, nothing more to do now
		}
		else
		{
			FFrame::KismetExecutionMessage(TEXT("Sessions not supported by Online Subsystem"), ELogVerbosity::Error);
		}
	}
	else
	{
		BP_StartSessionCallback(FString(), false);
	}
}

void UIDGameInstance::OnCreateSessionComplete(FName SessionName, bool bWasSuccessful)
{
	FOnlineSubsystemBPCallHelperExposed Helper(TEXT("CreateSessionCallback"), GetWorld());
	Helper.QueryIDFromPlayerController(SessionPlayerController);

	if (Helper.IsValid())
	{
		IOnlineSessionPtr Sessions = Helper.OnlineSub->GetSessionInterface();

		if (Sessions.IsValid())
		{
			Sessions->ClearOnCreateSessionCompleteDelegate_Handle(OnCreateSessionCompleteDelegateHandle);

			if (bWasSuccessful)
			{
				OnStartSessionCompleteDelegateHandle = Sessions->AddOnStartSessionCompleteDelegate_Handle(OnStartSessionCompleteDelegate);
				Sessions->StartSession(NAME_GameSession);
				return; // OnStartCompleted will get called, nothing more to do now
			}
		}
	}
	if (!bWasSuccessful)
	{
		BP_StartSessionCallback(FString(), false);
	}
}

void UIDGameInstance::OnStartSessionComplete(FName SessionName, bool bWasSuccessful)
{
	FOnlineSubsystemBPCallHelperExposed Helper(TEXT("StartSessionCallback"), GetWorld());
	Helper.QueryIDFromPlayerController(SessionPlayerController);
	check(Helper.IsValid());

	IOnlineSessionPtr Sessions = Helper.OnlineSub->GetSessionInterface();
	check(Sessions.IsValid());

	Sessions->ClearOnStartSessionCompleteDelegate_Handle(OnStartSessionCompleteDelegateHandle);

	BP_StartSessionCallback(Sessions->GetNamedSession(SessionName)->OwningUserName, bWasSuccessful);
}

void UIDGameInstance::FindSessions(APlayerController* InPlayerController, int32 InMaxResults, bool bIsLANMatch, bool bUsePresence, bool bEmptyServersOnly, bool bNonEmptyServersOnly, bool bSecureServersOnly, int32 InMinSlotsAvailable)
{
	SessionPlayerController = InPlayerController;

	FOnlineSubsystemBPCallHelperExposed Helper(TEXT("FindSessions"), GetWorld());
	Helper.QueryIDFromPlayerController(SessionPlayerController);

	if (Helper.IsValid())
	{
		IOnlineSessionPtr Sessions = Helper.OnlineSub->GetSessionInterface();

		if (Sessions.IsValid())
		{
			OnFindSessionsCompleteDelegateHandle = Sessions->AddOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteDelegate);

			SearchObject = MakeShareable(new FOnlineSessionSearch);
			SearchObject->MaxSearchResults = InMaxResults;
			SearchObject->bIsLanQuery = bIsLANMatch;

			// Search either with setting or do not consider it at all
			if (bUsePresence)
				SearchObject->QuerySettings.Set(SEARCH_PRESENCE, bUsePresence, EOnlineComparisonOp::Equals);

			if (bEmptyServersOnly)
				SearchObject->QuerySettings.Set(SEARCH_EMPTY_SERVERS_ONLY, bEmptyServersOnly, EOnlineComparisonOp::Equals);

			if (bNonEmptyServersOnly)
				SearchObject->QuerySettings.Set(SEARCH_NONEMPTY_SERVERS_ONLY, bNonEmptyServersOnly, EOnlineComparisonOp::Equals);

			if (bSecureServersOnly)
				SearchObject->QuerySettings.Set(SEARCH_SECURE_SERVERS_ONLY, bSecureServersOnly, EOnlineComparisonOp::Equals);

			if (InMinSlotsAvailable > 0)
				SearchObject->QuerySettings.Set(SEARCH_MINSLOTSAVAILABLE, InMinSlotsAvailable, EOnlineComparisonOp::GreaterThanEquals);

			Sessions->FindSessions(*Helper.UserID, SearchObject.ToSharedRef());

			// OnQueryCompleted will get called, nothing more to do now
			return;
		}
		else
		{
			FFrame::KismetExecutionMessage(TEXT("Sessions not supported by Online Subsystem"), ELogVerbosity::Warning);
		}
	}
	else
	{
		// Fail immediately
		BP_FindSessionsCallback(TArray<FBlueprintSessionResult>());
	}
}

void UIDGameInstance::OnFindSessionsComplete(bool bWasSuccessful)
{
	TArray<FBlueprintSessionResult> SessionSearchResults;

	FOnlineSubsystemBPCallHelperExposed Helper(TEXT("FindSessionsCallback"), GetWorld());
	Helper.QueryIDFromPlayerController(SessionPlayerController);

	if (!bRunSecondSearch && Helper.IsValid())
	{
		IOnlineSessionPtr Sessions = Helper.OnlineSub->GetSessionInterface();

		if (Sessions.IsValid())
		{
			Sessions->ClearOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteDelegateHandle);
		}
	}
	if (bWasSuccessful)
	{
		if (bIsOnSecondSearch)
		{
			if (SearchObjectDedicated.IsValid())
			{
				// Just log the results for now, will need to add a blueprint-compatible search result struct
				for (auto& Result : SearchObjectDedicated->SearchResults)
				{
					FString ResultText = FString::Printf(TEXT("Found a session. Ping is %d"), Result.PingInMs);
					FFrame::KismetExecutionMessage(*ResultText, ELogVerbosity::Log);

					FBlueprintSessionResult FindResult;
					FindResult.OnlineResult = Result;
					SessionSearchResults.Add(FindResult);
				}
				BP_FindSessionsCallback(SessionSearchResults);

				return;
			}
		}
		else
		{
			if (SearchObject.IsValid())
			{
				// Just log the results for now, will need to add a blueprint-compatible search result struct
				for (auto& Result : SearchObject->SearchResults)
				{
					FString ResultText = FString::Printf(TEXT("Found a session. Ping is %d"), Result.PingInMs);
					FFrame::KismetExecutionMessage(*ResultText, ELogVerbosity::Log);

					FBlueprintSessionResult FindResult;
					FindResult.OnlineResult = Result;
					SessionSearchResults.Add(FindResult);
				}
				if (!bRunSecondSearch)
				{
					BP_FindSessionsCallback(SessionSearchResults);

					return;
				}
			}
		}
	}
	else
	{
		if (!bRunSecondSearch)
		{
			// Need to account for only one of the searches failing
			if (SessionSearchResults.Num() > 0)
				BP_FindSessionsCallback(SessionSearchResults);
			else
				BP_FindSessionsCallback(SessionSearchResults);

			return;
		}
	}
	if (Helper.IsValid() && bRunSecondSearch)
	{
		bRunSecondSearch = false;
		bIsOnSecondSearch = true;
		IOnlineSessionPtr Sessions = Helper.OnlineSub->GetSessionInterface();
		Sessions->FindSessions(*Helper.UserID, SearchObjectDedicated.ToSharedRef());
	}
	else // We lost our player controller
	{
		BP_FindSessionsCallback(SessionSearchResults);
	}
}

void UIDGameInstance::OnSessionUserInviteAccepted(const bool bWasSuccessful, int32 InLocalPlayerIndex, TSharedPtr<const FUniqueNetId> InPersonInvited, const FOnlineSessionSearchResult& InSessionToJoin)
{
	if (bWasSuccessful)
	{
		if (InSessionToJoin.IsValid())
		{
			FBlueprintSessionResult BlueprintResult;
			BlueprintResult.OnlineResult = InSessionToJoin;
			BP_OnSessionUserInviteAccepted(InLocalPlayerIndex, BlueprintResult);
		}
		else
		{
			FFrame::KismetExecutionMessage(TEXT("Return a bad search result in OnSessionUserInviteAccepted!"), ELogVerbosity::Warning);
		}
	}
}
//~ End Session

//~ Begin Game
void UIDGameInstance::ReturnToMainMenu() // UGameInstance
{
	Super::ReturnToMainMenu();


}
//~ End Game

//~ Begin Addons
void UIDGameInstance::SetAddonsReloadState(EAddonsReloadState InNewState)
{
	AddonsReloadState = InNewState;
	OnAddonsReloadStateChanged.Broadcast(AddonsReloadState);
}
//~ End Addons
