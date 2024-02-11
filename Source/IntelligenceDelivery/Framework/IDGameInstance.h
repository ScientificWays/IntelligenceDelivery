// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"
#include "Framework/Types_Lobby.h"
#include "Framework/Types_Delegates.h"

#include "Online/Types_Online.h"

#include "IDGameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAddonsReloadStateSignature, const EAddonsReloadState, InNewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnReceiveLogMessageSignature, FText, InMessage, FLinearColor, InColor);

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

//~ Begin Travel
public:
	
    UFUNCTION()
    virtual void OnSeamlessTravelStart(UWorld* InCurrentWorld, const FString& InMapName);

    UFUNCTION()
    virtual void OnPreLoadMap(const FString& InMapName);

    UFUNCTION()
    virtual void PostLoadMapWithWorld(UWorld* InNewWorld);

	void UpdateTravelGameSettings(const FIDGameSettings& InGameSettings);
	void UpdateTravelJoiningPlayerArray();
	void UpdateTravelTeamUniqueSlotClassOverrideData(const TArray<FTeamData>& InTeamDataArray);

	void MoveTravelGameSettingsTo(FIDGameSettings& InOutGameSettings);
	void MoveTravelJoiningPlayerArrayTo(TArray<FUniqueNetIdRepl>& InOutPlayerArray);
	void MoveTravelTeamUniqueSlotClassOverrideDataTo(TMap<FName, FTeamUniqueSlotClassOverrideData>& InOutDataMap);
protected:

	UPROPERTY(Transient)
	FIDGameSettings TravelGameSettings;

	UPROPERTY(Transient)
	TArray<FUniqueNetIdRepl> TravelJoiningPlayerArray;

	UPROPERTY(Transient)
	TMap<FName, FTeamUniqueSlotClassOverrideData> TravelTeamUniqueSlotClassOverrideDataMap;
//~ End Travel

//~ Begin Session
public:

	UFUNCTION(Category = "Session", BlueprintCallable)
	void CreateSession(APlayerController* InPlayerController, int32 PublicConnections, int32 PrivateConnections, const FIDSessionSettings& InSessionSettings);

protected:
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);
	void OnStartSessionComplete(FName SessionName, bool bWasSuccessful);

	UFUNCTION(Category = "Session", BlueprintImplementableEvent, meta = (DisplayName = "StartSessionCallback"))
	void BP_StartSessionCallback(const FString& InOwningUserName, bool bWasSuccessful);

	FOnCreateSessionCompleteDelegate OnCreateSessionCompleteDelegate;
	FOnStartSessionCompleteDelegate OnStartSessionCompleteDelegate;

	FDelegateHandle OnCreateSessionCompleteDelegateHandle;
	FDelegateHandle OnStartSessionCompleteDelegateHandle;

public:

	// Searches for advertised sessions with the default online subsystem and includes an array of filters
	UFUNCTION(Category = "Session", BlueprintCallable)
	void FindSessions(APlayerController* InPlayerController, int32 InMaxResults = 100, bool bIsLANMatch = false, bool bUsePresence = true, bool bEmptyServersOnly = false, bool bNonEmptyServersOnly = false, bool bSecureServersOnly = false, int32 InMinSlotsAvailable = 0);

protected:
	// Internal callback when the session search completes, calls out to the public success/failure callbacks
	void OnFindSessionsComplete(bool bWasSuccessful);

	UFUNCTION(Category = "Session", BlueprintImplementableEvent, meta = (DisplayName = "FindSessionsCallback"))
	void BP_FindSessionsCallback(const TArray<FBlueprintSessionResult>& InFindResult);

	bool bRunSecondSearch;
	bool bIsOnSecondSearch;

	// Object to track search results
	TSharedPtr<FOnlineSessionSearch> SearchObject;
	TSharedPtr<FOnlineSessionSearch> SearchObjectDedicated;

	FOnFindSessionsCompleteDelegate OnFindSessionsCompleteDelegate;
	FDelegateHandle OnFindSessionsCompleteDelegateHandle;

public:
	
	UFUNCTION(Category = "Session", BlueprintImplementableEvent, BlueprintCallable, meta = (DisplayName = "LeaveSession"))
	void BP_LeaveSession(APlayerController* InPlayerController);

protected:

	void OnSessionUserInviteAccepted(const bool bWasSuccessful, int32 InLocalPlayer, TSharedPtr<const FUniqueNetId> InPersonInviting, const FOnlineSessionSearchResult& InSessionToJoin);

	UFUNCTION(Category = "Session", BlueprintImplementableEvent, meta = (DisplayName = "OnSessionUserInviteAccepted"))
	void BP_OnSessionUserInviteAccepted(int32 InLocalPlayerIndex, const FBlueprintSessionResult& InSessionToJoin);

	FOnSessionUserInviteAcceptedDelegate OnSessionUserInviteAcceptedDelegate;
	FDelegateHandle OnSessionUserInviteAcceptedDelegateHandle;

	UPROPERTY()
	TObjectPtr<APlayerController> SessionPlayerController;
//~ End Session

//~ Begin Game
public:

	UFUNCTION(Category = "Game", BlueprintCallable)
	virtual void ReturnToMainMenu() override; // UGameInstance
//~ End Game

//~ Begin Addons
public:

	UFUNCTION(Category = "Addons", BlueprintCallable)
	bool GetShouldReloadAddons() const { return bShouldReloadAddons; }
	
	UFUNCTION(Category = "Addons", BlueprintCallable)
	void SetShouldReloadAddons(bool bInValue) { bShouldReloadAddons = bInValue; }

	UFUNCTION(Category = "Addons", BlueprintCallable)
	EAddonsReloadState GetAddonsReloadState() const { return AddonsReloadState; }

	UFUNCTION(Category = "Addons", BlueprintCallable)
	void SetAddonsReloadState(EAddonsReloadState InNewState);

	UPROPERTY(Category = "Addons", BlueprintAssignable)
	FAddonsReloadStateSignature OnAddonsReloadStateChanged;

protected:
	
	UPROPERTY()
	bool bShouldReloadAddons;

	UPROPERTY()
	EAddonsReloadState AddonsReloadState;
//~ End Addons
	
//~ Begun Log
public:

	UPROPERTY(Category = "Log", BlueprintCallable, BlueprintAssignable)
	FOnReceiveLogMessageSignature OnReceiveLogMessage;
//~ End Log

//~ Begin Online
public:
	UTexture2D** GetUserAvatarPtrFromCacheMap(int InDescriptor) { return UserAvatarCacheMap.Find(InDescriptor); }

	void AddUserAvatarToCacheMap(int InDescriptor, UTexture2D* InAvatar) { UserAvatarCacheMap.Add(InDescriptor, InAvatar); }
	void RemoveUserAvatarFromCacheMap(int InDescriptor) { UserAvatarCacheMap.Remove(InDescriptor); }

	void ResetUserAvatarCacheMap() { UserAvatarCacheMap.Empty(); }
protected:

	UPROPERTY()
	TMap<int, UTexture2D*> UserAvatarCacheMap; // Using raw pointer is more convenient with steam API
//~ End Online
	
//~ Begun Effects
public:

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> ThirdPersonViewEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> InvulnerableEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> NoTargetEffectClass = nullptr;
//~ End Effects
};
