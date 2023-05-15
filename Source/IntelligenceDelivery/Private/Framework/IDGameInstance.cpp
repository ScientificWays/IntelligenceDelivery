// Scientific Ways

#include "Framework/IDGameInstance.h"

#include "Framework/IDGameState_Menu.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/PlayableCharacter.h"

#include "Assets/IDAssetManager.h"
#include "Assets/GameModeDataAsset.h"

UIDGameInstance::UIDGameInstance()
{
//~ Begin Session
	OnCreateSessionCompleteDelegate = FOnCreateSessionCompleteDelegate::CreateUObject(this, &UIDGameInstance::OnCreateSessionComplete);

	OnStartSessionCompleteDelegate = FOnStartSessionCompleteDelegate::CreateUObject(this, &UIDGameInstance::OnStartSessionComplete);
	OnFindSessionsCompleteDelegate = FOnFindSessionsCompleteDelegate::CreateUObject(this, &UIDGameInstance::OnFindSessionsComplete);

	OnSessionUserInviteAcceptedDelegate = FOnSessionUserInviteAcceptedDelegate::CreateUObject(this, &UIDGameInstance::OnSessionUserInviteAccepted);
//~ End Session
}

void UIDGameInstance::Init()
{
	IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());//OnlineSub->GetSessionInterface();
	
	if (SessionInterface.IsValid())
	{
		OnSessionUserInviteAcceptedDelegateHandle = SessionInterface->AddOnSessionUserInviteAcceptedDelegate_Handle(OnSessionUserInviteAcceptedDelegate);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 60.0f, FColor::Red, "Failed to load SessionInterface");
	}
	Super::Init();

	SetShouldReloadAddons(true);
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

void UIDGameInstance::CreateSession(APlayerController* InPlayerController, int32 InPublicConnections, int32 InPrivateConnections, bool bUseLAN, bool bDedicatedServer, bool bAllowInvites, bool bAllowJoinInProgress, bool bIsDedicatedServer, bool bUsesPresence, bool bAllowJoinViaPresence, bool bAllowJoinViaPresenceFriendsOnly, bool bAntiCheatProtected, bool bUsesStats, bool bShouldAdvertise)
{
	SessionPlayerController = InPlayerController;

	FOnlineSubsystemBPCallHelperExposed Helper(TEXT("CreateSession"), GetWorld());

	Helper.QueryIDFromPlayerController(SessionPlayerController);

	if (Helper.IsValid())
	{
		auto Sessions = Helper.OnlineSub->GetSessionInterface();

		if (Sessions.IsValid())
		{
			OnCreateSessionCompleteDelegateHandle = Sessions->AddOnCreateSessionCompleteDelegate_Handle(OnCreateSessionCompleteDelegate);

			FOnlineSessionSettings Settings;

			Settings.NumPublicConnections = InPublicConnections;

			Settings.NumPrivateConnections = InPrivateConnections;

			Settings.bShouldAdvertise = bShouldAdvertise;

			Settings.bAllowJoinInProgress = bAllowJoinInProgress;

			Settings.bIsLANMatch = bUseLAN;

			Settings.bAllowJoinViaPresence = bAllowJoinViaPresence;

			Settings.bIsDedicated = bDedicatedServer;

			Settings.bUsesPresence = bUsesPresence;

			Settings.bAllowJoinViaPresenceFriendsOnly = bAllowJoinViaPresenceFriendsOnly;

			Settings.bAntiCheatProtected = bAntiCheatProtected;

			Settings.bUsesStats = bUsesStats;

			Settings.bShouldAdvertise = bShouldAdvertise;

			Settings.bAllowInvites = bAllowInvites;

			check(!bDedicatedServer || !bUsesPresence);

			if (!bDedicatedServer)
			{
				if (SessionPlayerController && Helper.UserID.IsValid())
				{
					Sessions->CreateSession(*Helper.UserID, NAME_GameSession, Settings);
				}
				else
				{
					FFrame::KismetExecutionMessage(TEXT("Invalid Player controller when attempting to start a session"), ELogVerbosity::Warning);

					Sessions->ClearOnCreateSessionCompleteDelegate_Handle(OnCreateSessionCompleteDelegateHandle);

					// Fail immediately
					K2_CreateSessionCallback(FString(), /*bWasSuccessful =*/ false);
				}
			}
			else
			{
				Sessions->CreateSession(0, NAME_GameSession, Settings);
			}
			// K2_CreateSessionCallback will get called, nothing more to do now
			return;
		}
		else
		{
			FFrame::KismetExecutionMessage(TEXT("Sessions not supported by Online Subsystem"), ELogVerbosity::Warning);
		}
	}
	else
	{
		K2_CreateSessionCallback(FString(), /*bWasSuccessful =*/ false);
	}
}

void UIDGameInstance::OnCreateSessionComplete(FName SessionName, bool bWasSuccessful)
{
	FOnlineSubsystemBPCallHelperExposed Helper(TEXT("CreateSessionCallback"), GetWorld());

	Helper.QueryIDFromPlayerController(SessionPlayerController);

	if (Helper.IsValid())
	{
		auto Sessions = Helper.OnlineSub->GetSessionInterface();

		if (Sessions.IsValid())
		{
			Sessions->ClearOnCreateSessionCompleteDelegate_Handle(OnCreateSessionCompleteDelegateHandle);

			if (bWasSuccessful)
			{
				OnStartSessionCompleteDelegateHandle = Sessions->AddOnStartSessionCompleteDelegate_Handle(OnStartSessionCompleteDelegate);

				Sessions->StartSession(NAME_GameSession);

				// OnStartCompleted will get called, nothing more to do now
				return;
			}
		}
	}
	if (!bWasSuccessful)
	{
		K2_CreateSessionCallback(FString(), bWasSuccessful);
	}
}

void UIDGameInstance::OnStartSessionComplete(FName SessionName, bool bWasSuccessful)
{
	FOnlineSubsystemBPCallHelperExposed Helper(TEXT("StartSessionCallback"), GetWorld());

	Helper.QueryIDFromPlayerController(SessionPlayerController);

	check(Helper.IsValid());

	auto Sessions = Helper.OnlineSub->GetSessionInterface();

	check(Sessions.IsValid());

	Sessions->ClearOnStartSessionCompleteDelegate_Handle(OnStartSessionCompleteDelegateHandle);

	K2_CreateSessionCallback(Sessions->GetNamedSession(SessionName)->OwningUserName, bWasSuccessful);
}

void UIDGameInstance::FindSessions(APlayerController* InPlayerController, int32 InMaxResults, bool bUseLAN, bool bUsePresence, bool bEmptyServersOnly, bool bNonEmptyServersOnly, bool bSecureServersOnly, int32 InMinSlotsAvailable)
{
	SessionPlayerController = InPlayerController;

	FOnlineSubsystemBPCallHelperExposed Helper(TEXT("FindSessions"), GetWorld());

	Helper.QueryIDFromPlayerController(SessionPlayerController);

	if (Helper.IsValid())
	{
		auto Sessions = Helper.OnlineSub->GetSessionInterface();

		if (Sessions.IsValid())
		{
			OnFindSessionsCompleteDelegateHandle = Sessions->AddOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteDelegate);

			SearchObject = MakeShareable(new FOnlineSessionSearch);

			SearchObject->MaxSearchResults = InMaxResults;

			SearchObject->bIsLanQuery = bUseLAN;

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
		K2_FindSessionsCallback(TArray<FBlueprintSessionResult>());
	}
}

void UIDGameInstance::OnFindSessionsComplete(bool bWasSuccessful)
{
	TArray<FBlueprintSessionResult> SessionSearchResults;

	FOnlineSubsystemBPCallHelperExposed Helper(TEXT("FindSessionsCallback"), GetWorld());

	Helper.QueryIDFromPlayerController(SessionPlayerController);

	if (!bRunSecondSearch && Helper.IsValid())
	{
		auto Sessions = Helper.OnlineSub->GetSessionInterface();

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
				K2_FindSessionsCallback(SessionSearchResults);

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
					K2_FindSessionsCallback(SessionSearchResults);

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
				K2_FindSessionsCallback(SessionSearchResults);
			else
				K2_FindSessionsCallback(SessionSearchResults);

			return;
		}
	}
	if (Helper.IsValid() && bRunSecondSearch)
	{
		bRunSecondSearch = false;

		bIsOnSecondSearch = true;

		auto Sessions = Helper.OnlineSub->GetSessionInterface();

		Sessions->FindSessions(*Helper.UserID, SearchObjectDedicated.ToSharedRef());
	}
	else // We lost our player controller
	{
		K2_FindSessionsCallback(SessionSearchResults);
	}
}

void UIDGameInstance::OnSessionUserInviteAccepted(const bool bWasSuccessful, int32 InLocalPlayer, TSharedPtr<const FUniqueNetId> InPersonInvited, const FOnlineSessionSearchResult& InSessionToJoin)
{
	if (bWasSuccessful)
	{
		if (InSessionToJoin.IsValid())
		{
			FBlueprintSessionResult BlueprintResult;

			BlueprintResult.OnlineResult = InSessionToJoin;

			K2_OnSessionUserInviteAccepted(InLocalPlayer, BlueprintResult);
		}
		else
		{
			FFrame::KismetExecutionMessage(TEXT("Return a bad search result in OnSessionUserInviteAccepted!"), ELogVerbosity::Warning);
		}
	}
}

//~ Begin Lobby
bool UIDGameInstance::IsInLobby() const
{
	if (UWorld* World = GetWorld())
	{
		if (AIDGameState_Menu* IDGameState_Menu = World->GetGameState<AIDGameState_Menu>())
		{
			return IDGameState_Menu->IsInLobby();
		}
	}
	return false;
}

void UIDGameInstance::UpdateRelevantTeamUniqueSlotClassDataArray(const TArray<FLobbyTeamSlotData>& LobbyTeamSlotDataArray)
{
	RelevantTeamUniqueSlotClassDataArray.Empty(LobbyTeamSlotDataArray.Num());

	for (const FLobbyTeamSlotData& SampleSlotData : LobbyTeamSlotDataArray)
	{
		FLobbyTeamUniqueSlotClassData& NewClassData = RelevantTeamUniqueSlotClassDataArray.Add_GetRef(FLobbyTeamUniqueSlotClassData(SampleSlotData.TeamName));
		
		for (const FLobbyUniqueSlot& SampleUniqueSlot : SampleSlotData.UniqueSlotArray)
		{
			NewClassData.PlayerCharacterClassArray.Add(SampleUniqueSlot.PlayerCharacterClass);
		}
	}
}
//~ End Lobby

//~ Begin GameMode
void UIDGameInstance::ReturnToMainMenu() // UGameInstance
{
	Super::ReturnToMainMenu();


}
//~ End GameMode
