// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDGameMode_Base.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDGameMode_Base : public AGameModeBase
{
	GENERATED_BODY()

public:

	AIDGameMode_Base();

//~ Begin Initialize
protected:
	virtual void InitGame(const FString& InMapName, const FString& InOptions, FString& InOutErrorMessage) override; // AGameModeBase
	virtual void InitGameState() override; // AGameModeBase
	virtual void StartPlay() override; // AGameModeBase
	
	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, meta = (DisplayName = "Init Options"))
	void BP_InitOptions(const FString& InOptions);

	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, meta = (DisplayName = "On Init Game State"))
	void BP_OnInitGameState();
//~ End Initialize

//~ Begin Game
protected:

	UPROPERTY(Category = "Game", EditDefaultsOnly)
	bool bDestroyAIControllersOnStartToLeaveMap;
//~ End Game

//~ Begin Travel
public:
	virtual void ProcessServerTravel(const FString& InURL, bool bInAbsolute = false) override; // AGameModeBase
protected:
	virtual void PostSeamlessTravel() override; // AGameModeBase
	virtual void StartToLeaveMap() override; // AGameModeBase
//~ End Travel
	
//~ Begin Session
public:

	UFUNCTION(Category = "Session", BlueprintCallable)
	int32 GetSessionSeed() const { return SessionSeed; }

protected:

	UFUNCTION(Category = "Session", BlueprintNativeEvent, meta = (DisplayName = "Init Session Seed"))
	int32 BP_InitSessionSeed() const;

	UPROPERTY()
	int32 SessionSeed;
//~ End Session
	
//~ Begin Login
public:

	UFUNCTION(Category = "Login", BlueprintCallable, meta = (DisplayName = "HasAllLobbyPlayersJoined"))
	bool HasAllLobbyPlayersJoined() const;

protected:
	virtual void PostLogin(APlayerController* InPlayerController) override; // AGameModeBase
	virtual void Logout(AController* InController) override; // AGameModeBase
	virtual void HandleStartingNewPlayer_Implementation(APlayerController* InPlayerController) override; // AGameModeBase
	virtual bool MustSpectate_Implementation(APlayerController* InPlayerController) const override; // AGameModeBase

	void RemovePlayerFromLobbyJoiningArray(AController* InController);
	
	UFUNCTION(Category = "Login", BlueprintImplementableEvent, meta = (DisplayName = "OnLobbyJoiningPlayerArrayInitialized"))
	void BP_OnLobbyJoiningPlayerArrayInitialized();
	
	UFUNCTION(Category = "Login", BlueprintNativeEvent, meta = (DisplayName = "OnAllLobbyPlayersJoined"))
	void BP_OnAllLobbyPlayersJoined();

	UPROPERTY()
	TArray<FUniqueNetIdRepl> LobbyJoiningPlayerArray;
//~ End Login

//~ Begin Restart
public:

	UFUNCTION(Category = "Restart", BlueprintCallable)
	void RestartAllPlayerControllers();

protected:
	void HandlePlayerNoTeam(class AIDPlayerState* InPlayerState);
	virtual void RestartPlayer(AController* InController) override; // AGameModeBase
//~ End Restart

//~ Begin Teams
public:
	virtual void OnPlayerJoinTeam(class AIDPlayerState* InPlayerState, const struct FTeamIdentity& InTeamIdentity);
	virtual void OnPlayerLeaveTeam(class AIDPlayerState* InPlayerState, const struct FTeamIdentity& InTeamIdentity);
	virtual void HandleTeamUniqueSlotClassChanged(const FTeamIdentity& InTeamIdentity) {}

	/* TODO: Maybe move it to IDGameState_Base? */
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", KeyWords = "SetTeamScore"))
	void AddTeamScore(const FName& InTeamName, int32 InScore, const bool bInOverride = false);
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InFirstTeamName, InSecondTeamName"))
	void SwapTeams(const FName& InFirstTeamName, const FName& InSecondTeamName, const bool bInSwapScore = true);

	UFUNCTION(Category = "Teams", BlueprintImplementableEvent, meta = (DisplayName = "OnTeamsWereSwapped"))
	void BP_OnTeamsWereSwapped(const FName& InFirstTeamName, const FName& InSecondTeamName, const bool bInScoreSwapped);

protected:

	UFUNCTION(Category = "Teams", BlueprintNativeEvent, meta = (DisplayName = "TryGetPreferredTeamIdentityForNewPlayer"))
	bool BP_TryGetPreferredTeamIdentityForNewPlayer(class AIDPlayerState* InPlayerState, FTeamIdentity& OutTeamIdentity) const;

	UFUNCTION(Category = "Teams", BlueprintNativeEvent, meta = (DisplayName = "TryGetNewTeamForNewPlayer"))
	bool BP_TryGetNewTeamForNewPlayer(class AIDPlayerState* InPlayerState, FName& OutNewTeamName) const;
	
	UFUNCTION(Category = "Teams", BlueprintNativeEvent, meta = (DisplayName = "TrySelectUniqueSlotForPlayerJoiningNewTeam", AutoCreateRefTerm = "InNewTeamName"))
	bool BP_TrySelectUniqueSlotForPlayerJoiningNewTeam(class AIDPlayerState* InPlayerState, const FName& InNewTeamName, const TArray<int32>& InFreeUniqueSlotArray, int32& OutNewUniqueSlotIndex) const;

	UFUNCTION(Category = "Teams", BlueprintNativeEvent, meta = (DisplayName = "HandlePlayerLeaveTeam"))
	void BP_HandlePlayerLeaveTeam(class AIDPlayerState* InPlayerState, const FTeamIdentity& InTeamIdentity);
//~ End Teams
	
//~ Begin SaveGame
public:

	UFUNCTION(Category = "SaveGame", BlueprintCallable)
	FString GetLocalSaveGameSlotsPath() const;

	UFUNCTION(Category = "SaveGame", BlueprintCallable)
	void GetAllSaveGameSlotsArray(TArray<FString>& OutArray) const;

	UFUNCTION(Category = "SaveGame", BlueprintCallable)
	class UIDSaveGame_Base* GetCurrentSaveGameData(FString& OutSlot, int32& OutUserIndex) const;

	UFUNCTION(Category = "SaveGame", BlueprintCallable, meta = (AutoCreateRefTerm = "InSaveGameSlot", AdvancedDisplay = "bInSyncCreateIfNotFound, bInUpdateGameSettings"))
	void SetCurrentSaveGameSlotAndLoad(const FString& InSaveGameSlot, const int32 InUserIndex = 0, const bool bInAsync = false, const bool bInSyncCreateIfNotFound = true, const bool bInUpdateGameSettings = true);

	UFUNCTION(Category = "SaveGame", BlueprintCallable, meta = (AutoCreateRefTerm = "InSaveGameSlot", AdvancedDisplay = "bInUpdateGameSettings"))
	void ClearCurrentSaveGameSlot(const bool bInUpdateGameSettings = true);

	UFUNCTION(Category = "SaveGame", BlueprintCallable, meta = (AutoCreateRefTerm = "InSaveGameSlot"))
	void SaveGameToCurrentSlot(const bool bInAsync);

	UFUNCTION(Category = "SaveGame", BlueprintCallable, meta = (AutoCreateRefTerm = "InSaveGameSlot", AdvancedDisplay = "bInSyncCreateIfNotFound"))
	void LoadSaveGameFromCurrentSlot(const bool bInAsync, const bool bInSyncCreateIfNotFound);

protected:
	virtual void HandleSaveGameSlotChanged(const FString& InSaveGameSlot, const int32 InUserIndex, USaveGame* InSaveGameObject);

	UFUNCTION(Category = "SaveGame", BlueprintImplementableEvent, meta = (DisplayName = "OnAsyncSaveGameToSlotFinished"))
	void BP_OnAsyncSaveGameToSlotFinishedSaving(const FString& InSaveGameSlot, const int32 InUserIndex, bool bInSuccess);

	/**
	 *	Recommended place to apply save data.
	 *	This event wiil also be called if save slot became empty (e.g. clearing save game slot)
	 *	@param InSaveGameSlot			Save game slot, can be empty
	 *	@param InUserIndex				Save game user index
	 *	@param InSaveGameObject			Save game object, can be null
	 */
	UFUNCTION(Category = "SaveGame", BlueprintImplementableEvent, meta = (DisplayName = "HandleSaveGameSlotChanged"))
	void BP_HandleSaveGameSlotChanged(const FString& InSaveGameSlot, const int32 InUserIndex, class UIDSaveGame_Base* InSaveGameObject);
	
	UPROPERTY(Transient)
	TObjectPtr<class UIDSaveGame_Base> CurrentSaveGameObject;

	UPROPERTY(Transient)
	FString CurrentSaveGameSlot;

	UPROPERTY(Transient)
	int32 CurrentSaveGameUserIndex;
//~ End SaveGame
};
