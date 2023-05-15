// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Lobby.h"
#include "Framework/Types_Delegates.h"

#include "Network/Types_Network.h"

#include "IDGameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnReceiveLogMessageSignature, FText, InMessage, FLinearColor, InColor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCurrentLobbyTypeChangedSignature, ELobbyType, InType);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:

	UIDGameInstance();

//~ Begin Initialize
protected:
	virtual void Init() override; // UGameInstance
	virtual void Shutdown() override; // UGameInstance
//~ End Initialize

//~ Begin Session
public:

	UFUNCTION(Category = "Session", BlueprintCallable)
	void CreateSession(APlayerController* InPlayerController, int32 PublicConnections = 100, int32 PrivateConnections = 0, bool bUseLAN = false, bool bDedicatedServer = false, bool bAllowInvites = true, bool bAllowJoinInProgress = true, bool bIsDedicatedServer = false, bool bUsesPresence = true, bool bAllowJoinViaPresence = true, bool bAllowJoinViaPresenceFriendsOnly = false, bool bAntiCheatProtected = false, bool bUsesStats = false, bool bShouldAdvertise = true);

protected:
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);
	void OnStartSessionComplete(FName SessionName, bool bWasSuccessful);

	UFUNCTION(Category = "Session", BlueprintImplementableEvent, meta = (DisplayName = "CreateSessionCallback"))
	void K2_CreateSessionCallback(const FString& InOwningUserName, bool bWasSuccessful);

	FOnCreateSessionCompleteDelegate OnCreateSessionCompleteDelegate;
	FOnStartSessionCompleteDelegate OnStartSessionCompleteDelegate;

	FDelegateHandle OnCreateSessionCompleteDelegateHandle;
	FDelegateHandle OnStartSessionCompleteDelegateHandle;

public:

	// Searches for advertised sessions with the default online subsystem and includes an array of filters
	UFUNCTION(Category = "Session", BlueprintCallable)
	void FindSessions(APlayerController* InPlayerController, int32 InMaxResults = 100, bool bUseLAN = false, bool bUsePresence = true, bool bEmptyServersOnly = false, bool bNonEmptyServersOnly = false, bool bSecureServersOnly = false, int32 InMinSlotsAvailable = 0);

protected:
	// Internal callback when the session search completes, calls out to the public success/failure callbacks
	void OnFindSessionsComplete(bool bWasSuccessful);

	UFUNCTION(Category = "Session", BlueprintImplementableEvent, meta = (DisplayName = "FindSessionsCallback"))
	void K2_FindSessionsCallback(const TArray<FBlueprintSessionResult>& InFindResult);

	bool bRunSecondSearch;
	bool bIsOnSecondSearch;

	// Object to track search results
	TSharedPtr<FOnlineSessionSearch> SearchObject;
	TSharedPtr<FOnlineSessionSearch> SearchObjectDedicated;

	FOnFindSessionsCompleteDelegate OnFindSessionsCompleteDelegate;
	FDelegateHandle OnFindSessionsCompleteDelegateHandle;

	void OnSessionUserInviteAccepted(const bool bWasSuccessful, int32 InLocalPlayer, TSharedPtr<const FUniqueNetId> InPersonInviting, const FOnlineSessionSearchResult& InSessionToJoin);

	UFUNCTION(Category = "Session", BlueprintImplementableEvent, meta = (DisplayName = "OnSessionUserInviteAccepted"))
	void K2_OnSessionUserInviteAccepted(int32 InLocalPlayerNum, const FBlueprintSessionResult& InSessionToJoin);

	FOnSessionUserInviteAcceptedDelegate OnSessionUserInviteAcceptedDelegate;
	FDelegateHandle OnSessionUserInviteAcceptedDelegateHandle;

	UPROPERTY()
	TObjectPtr<APlayerController> SessionPlayerController;
//~ End Session
	
//~ Begin GameMode
public:

	UFUNCTION(Category = "GameMode", BlueprintCallable)
	virtual void ReturnToMainMenu() override; // UGameInstance

	UPROPERTY(Category = "GameMode", BlueprintAssignable)
	FDefaultEventSignature OnLoadMenu;

	UPROPERTY(Category = "GameMode", BlueprintAssignable)
	FDefaultEventSignature OnLoadGame;
//~ End GameMode

//~ Begin Lobby
public:
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	bool IsInLobby() const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	void UpdateRelevantTeamUniqueSlotClassDataArray(const TArray<FLobbyTeamSlotData>& LobbyTeamSlotDataArray);
	
	UPROPERTY(Category = "Lobby", BlueprintAssignable)
	FOnCurrentLobbyTypeChangedSignature OnCurrentLobbyTypeChanged;
	
	UPROPERTY()
	TArray<FLobbyTeamUniqueSlotClassData> RelevantTeamUniqueSlotClassDataArray;
//~ End Lobby

//~ Begin Addons
public:

	UFUNCTION(Category = "Addons", BlueprintCallable)
	bool GetShouldReloadAddons() const { return bShouldReloadAddons; }
	
	UFUNCTION(Category = "Addons", BlueprintCallable)
	void SetShouldReloadAddons(bool InValue) { bShouldReloadAddons = InValue; }

protected:
	
	UPROPERTY()
	bool bShouldReloadAddons;
//~ End Addons
	
//~ Begun Log
public:

	UPROPERTY(Category = "Log", BlueprintCallable, BlueprintAssignable)
	FOnReceiveLogMessageSignature OnReceiveLogMessage;
//~ End Log
};
