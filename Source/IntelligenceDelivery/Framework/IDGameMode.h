// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"
#include "Framework/Types_Delegates.h"

#include "AI/Tactics/IDTactic.h"

#include "IDGameMode.generated.h"

DECLARE_DYNAMIC_DELEGATE_OneParam(FPopUpCloseSignature, const bool, bInteractAccept);

/**
* 
*/
UCLASS(Abstract, HideCategories = ("Collision", "Rendering", "Transformation"), meta = (KismetHideOverrides = "ReceiveAnyDamage, ReceivePointDamage, ReceiveRadialDamage, ReceiveActorBeginOverlap, ReceiveActorEndOverlap, ReceiveHit, ReceiveDestroyed, ReceiveActorBeginCursorOver, ReceiveActorEndCursorOver, ReceiveActorOnClicked, ReceiveActorOnReleased, ReceiveActorOnInputTouchBegin, ReceiveActorOnInputTouchEnd, ReceiveActorOnInputTouchEnter, ReceiveActorOnInputTouchLeave"))
class INTELLIGENCEDELIVERY_API AIDGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	AIDGameMode();
	
//~ Begin Editor
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
protected:
	virtual void PostSeamlessTravel() override; // AGameModeBase
	virtual void StartToLeaveMap() override; // AGameModeBase
	virtual void PreInitializeComponents() override; // AActor
	virtual void InitGame(const FString& InMapName, const FString& InOptions, FString& InOutErrorMessage) override; // AGameModeBase
	virtual void InitGameState() override; // AGameModeBase
	virtual void StartPlay() override; // AGameModeBase
	
	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, meta = (DisplayName = "Init Options"))
	void K2_InitOptions(const FString& InOptions);
	
	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, meta = (DisplayName = "On Init Game State"))
	void K2_OnInitGameState();
//~ End Initialize

//~ Begin Game
public:
	
	UFUNCTION(Category = "Game", BlueprintNativeEvent, meta = (DisplayName = "Can Start Game "))
	bool K2_CanStartGame() const;
	
	UFUNCTION(Exec, Category = "Game", BlueprintCallable, meta = (KeyWords = "GameStart"))
	bool TryStartGame();
	
	UFUNCTION(Exec, Category = "Game", BlueprintCallable, meta = (KeyWords = "GameEnd"))
	bool TryEndGame();
	
	UFUNCTION(Exec, Category = "Game", BlueprintCallable, meta = (AutoCreateRefTerm = "InOptions"))
	void RestartGame(const bool bAbsolute, const FString& InOptions);

	UFUNCTION(Category = "Game", BlueprintCallable)
	bool HasGameStarted() const { return HasMatchStarted(); }

	UFUNCTION(Category = "Game", BlueprintCallable)
	bool HasGameEnded() const { return HasMatchEnded(); }

	/**
	 *	Collect data for Gameplay Debugger's GameMode category.
	 *	Default implementation shows game mode's and analyst's common info.
	 *	Add call to parent function in BP if you want to show common info.
	 *	@param InPlayerController		Observing player
	 *	@param InDebugActor				Optional debug target
	 *	@param OutDebugDataArray		Output array with debug data to draw
	 */
	UFUNCTION(Category = "Game", BlueprintNativeEvent, meta = (DisplayName = "Collect data for Gameplay Debugger"))
	void K2_CollectDataForGameplayDebugger(APlayerController* InPlayerController, AActor* InDebugActor, TArray<struct FGameModeGameplayDebugData>& OutDebugDataArray) const;

protected:
	
	UFUNCTION(Category = "Game", BlueprintImplementableEvent, meta = (DisplayName = "Handle PreGame Setup"))
	void K2_HandlePreGameSetup();

	UFUNCTION(Category = "Game", BlueprintImplementableEvent, meta = (DisplayName = "Post BeginPlay"))
	void K2_PostBeginPlay();
	
	UFUNCTION(Category = "Game", BlueprintImplementableEvent, meta = (DisplayName = "On Game Ended"))
	void K2_OnGameEnded();

	UPROPERTY(Category = "Game", BlueprintReadOnly)
	bool bPreGameSetupHandled;
	
	UPROPERTY(Category = "Game", BlueprintReadOnly, EditDefaultsOnly)
	bool bDelayedGameStart;
//~ End Game

//~ Begin Requests
public:

	UFUNCTION(Category = "Requests", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "HandleCustomRequest (GameMode)", AutoCreateRefTerm = "InRequestType"))
	int32 K2_HandleCustomRequest(const FName& InRequestType, UObject* InOptionalObject = nullptr);
//~ End Requests

//~ Begin Session
public:

	UFUNCTION(Category = "Session", BlueprintCallable)
	int32 GetSessionSeed() const { return SessionSeed; }

protected:

	UFUNCTION(Category = "Session", BlueprintNativeEvent, meta = (DisplayName = "Init Session Seed"))
	int32 K2_InitSessionSeed() const;

	UPROPERTY()
	int32 SessionSeed;
//~ End Session
	
//~ Begin Mapping
public:
	
	UFUNCTION(Category = "Mapping", BlueprintImplementableEvent, meta = (DisplayName = "Receive Map Setting"))
	void K2_ReceiveMapSetting(const FName& InKey, const FString& InValue);
//~ End Mapping

//~ Begin Procedural
public:

	UFUNCTION(Category = "Procedural", BlueprintCallable)
	AArchitect* GetArchitect() const { return Architect; }
	
	UFUNCTION(Category = "Procedural", BlueprintCallable)
	const TArray<FName>& GetStageArray() const { return ProceduralData.StageOverrideList; }

	UFUNCTION(Category = "Procedural", BlueprintCallable)
	int32 GetCurrentProceduralStageIndex() const;

	UFUNCTION(Category = "Procedural", BlueprintCallable)
	bool IsLastProceduralStage() const;

protected:
	
	UFUNCTION(Category = "Procedural", BlueprintNativeEvent)
	AArchitect* SpawnArchitect();

	UPROPERTY(Category = "Procedural", BlueprintReadOnly)
	bool bProcedural;

	UPROPERTY(Category = "Procedural", BlueprintReadOnly)
	TObjectPtr<AArchitect> Architect;
//~ End Procedural
	
//~ Begin Phases
public:

	// Call order: Ended->Started, AIDGameMode->AIDLevelScriptActor->AIDGameState
	UFUNCTION(Category = "Phases", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseStarted"))
	void K2_OnPhaseStarted(const FName& InPhase);

	// Call order: Ended->Started, AIDGameMode->AIDLevelScriptActor->AIDGameState
	UFUNCTION(Category = "Phases", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseEnded"))
	void K2_OnPhaseEnded(const FName& InPhase);
//~ End Phases

//~ Begin Lobby
public:
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	void ReturnToLobby();
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (DisplayName = "HasAllLobbyPlayersJoined"))
	bool HasAllLobbyPlayersJoined() const;

protected:
	void RemovePlayerFromLobbyJoiningArray(AController* InController);
	
	UFUNCTION(Category = "Lobby", BlueprintImplementableEvent, meta = (DisplayName = "OnLobbyJoiningPlayerArraySet"))
	void K2_OnLobbyJoiningPlayerArraySet();
	
	UFUNCTION(Category = "Lobby", BlueprintNativeEvent, meta = (DisplayName = "OnAllLobbyPlayersJoined"))
	void K2_OnAllLobbyPlayersJoined();

	UPROPERTY()
	TArray<FUniqueNetIdRepl> LobbyJoiningPlayerArray;
//~ End Lobby

//~ Begin Login
protected:
	virtual void Logout(AController* InController) override; // AGameModeBase
//~ Begin Login
	
//~ Begin Respawn
public:
	
	UFUNCTION(Category = "Respawn", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerCharacterSpawn"))
	void K2_OnPlayerCharacterSpawn(class APlayerCharacter* InPlayerCharacter);
	
	UFUNCTION(Category = "Respawn", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnDiedShouldRespawnPlayer"))
	bool K2_OnDiedShouldRespawnPlayer(class APlayerCharacter* InPlayerCharacter, AController* InController, float& OutDelay) const;
	
	UFUNCTION(Category = "Respawn", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "ShouldDestroyUnPossessedPawn"))
	bool K2_ShouldDestroyUnPossessedPawn(class AIDPlayerController* InPlayerController, APawn* InPawn) const;

	UFUNCTION(Category = "Respawn", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "ShouldDestroyAIControllerWhenPawnDestroyed"))
	bool K2_ShouldDestroyAIControllerWhenPawnDestroyed(class AIDAIController* InAIController, APawn* InPawn) const;

	UFUNCTION(Category = "Respawn", BlueprintCallable)
	bool TryRespawnPlayer(AController* InController);
	
	UFUNCTION(Category = "Respawn", BlueprintCallable)
	void RespawnAllHumanPlayers(const bool bDeadOnly = false);
	
	UFUNCTION(Category = "Respawn", Exec, BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", KeyWords = "Create"))
	void RespawnTeamHumanPlayers(const FName& InTeamName, const bool bDeadOnly = false);
	
	UFUNCTION(Category = "Respawn", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", KeyWords = "Create"))
	void RespawnTeamUniqueSlotPlayerCharacters(const FName& InTeamName, const bool bDeadOnly = false);

	/**
	 *	Kills all characters of specific team. If bDestroyImmediately is set to true, delayed respawn will not trigger!
	 *	@param	InItemName				Target team name
	 *	@param	bDestroyImmediately		Call Destroy() directly instead of normal Kill() path, this means delayed respawn will not trigger!
	 *	@param	bBotsOnly				Skip human players
	 *	@param	bSkipUniqueSlots		Skip characters from unique slots
	 */
	UFUNCTION(Category = "Respawn", Exec, BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", KeyWords = "Destroy"))
	void KillTeamCharacters(const FName& InTeamName, const bool bDestroyImmediately = false, const bool bBotsOnly = false, const bool bSkipUniqueSlots = false);
	
	UFUNCTION(Category = "Respawn", BlueprintCallable, meta = (DisplayName = "SpawnNewPlayerCharacter", AutoCreateRefTerm = "InPlayerCharacterClass, InTeamIdentity", KeyWords = "Create, SpawnPlayerCharacter"))
	class APlayerCharacter* K2_SpawnNewPlayerCharacter(const TSubclassOf<class APlayerCharacter>& InPlayerCharacterClass, const FTeamIdentity& InTeamIdentity, FString InOverrideBotName = TEXT(""), const bool bOverrideTransform = false, FVector InOverrideLocation = FVector::ZeroVector, FRotator InOverrideRotation = FRotator::ZeroRotator);
	class APlayerCharacter* SpawnNewPlayerCharacter(const TSubclassOf<class APlayerCharacter>& InPlayerCharacterClass, const FTeamIdentity& InTeamIdentity, FString InOverrideBotName = TEXT(""), const bool bOverrideTransform = false, FVector InOverrideLocation = FVector::ZeroVector, FRotator InOverrideRotation = FRotator::ZeroRotator);
protected:
	virtual bool UpdatePlayerStartSpot(AController* InController, const FString& InPortalString, FString& OutErrorMessage); // AGameModeBase
	virtual void HandleStartingNewPlayer_Implementation(APlayerController* InPlayerController) override; // AGameModeBase
	virtual bool MustSpectate_Implementation(APlayerController* InPlayerController) const override; // AGameModeBase
	virtual bool PlayerCanRestart_Implementation(APlayerController* InPlayerController) override; // AGameModeBase
	virtual void RestartPlayer(AController* InController) override; // AGameModeBase
	virtual bool ShouldSpawnAtStartSpot(AController* InController) override { return false; } // AGameModeBase
	virtual AActor* ChoosePlayerStart_Implementation(AController* InController) override; // AGameModeBase
	virtual APawn* SpawnDefaultPawnFor_Implementation(AController* InController, AActor* InStartSpot) override; // AGameModeBase
	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override; // AGameModeBase
	virtual void FailedToRestartPlayer(AController* InController) override; // AGameModeBase
	virtual void FinishRestartPlayer(AController* InController, const FRotator& InStartRotation) override; // AGameModeBase

	UFUNCTION(Category = "Respawn", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetRespawnTypeForPlayer"))
	ERespawnType K2_GetRespawnTypeForPlayer(AController* InController) const;
	
	UFUNCTION(Category = "Respawn", BlueprintCallable, BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InTeamName", DisplayName = "GetBestTeamSpawnForPlayer"))
	AActor* K2_GetBestTeamSpawnForPlayer(AController* InController, const FName& InTeamName, const TArray<AMapPointSpawn*>& InTeamSpawnPointArray) const;

	UFUNCTION(Category = "Respawn", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetClassSelectArrayForRestartPlayer"))
	bool K2_GetClassSelectArrayForRestartPlayer(class AIDPlayerController* InPlayerController, TArray<FName>& OutClassSelectArray) const;

	UFUNCTION(Category = "Respawn", BlueprintImplementableEvent, meta = (DisplayName = "GetNewPawnClassForRestartPlayer"))
	TSubclassOf<APawn> K2_GetNewPawnClassForRestartPlayer(class AIDPlayerController* InPlayerController) const;

	UFUNCTION(Category = "Respawn", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "TryGetExistingPawnForRestartPlayer"))
	APawn* K2_TryGetExistingPawnForRestartPlayer(class AIDPlayerController* InPlayerController) const;

public:

	UFUNCTION(Category = "Respawn", BlueprintCallable)
	void TryStartDelayedPlayerCharacterRespawn(class APlayerCharacter* InPlayerCharacter, AController* InController);

	UFUNCTION(Category = "Respawn", BlueprintCallable)
	void DelayedPlayerCharacterRespawn(AController* InController, float InRespawnDelay);
	
	UFUNCTION(Category = "Respawn | Debug", Exec, BlueprintCallable)
	void DisableBlueprintCharacterSpawn(bool bPlayerCharacters, bool bNonPlayerCharacters);
	
protected:

	UPROPERTY(Category = "Respawn", EditDefaultsOnly)
	float DiedPlayerInactiveStateMaxDuration;

	UPROPERTY(/*Category = "Respawn", BlueprintReadOnly*/)
	TMap<AController*, FTimerHandle> RespawnDelayHandleMap;

	UPROPERTY(Category = "Respawn | Debug", EditDefaultsOnly)
	bool bDisableBlueprintCharacterSpawn_PlayerCharacters;

	UPROPERTY(Category = "Respawn | Debug", EditDefaultsOnly)
	bool bDisableBlueprintCharacterSpawn_NonPlayerCharacters;
//~ End Respawn

//~ Begin Spectating
public:

	UFUNCTION(Category = "Spectating", BlueprintCallable, meta = (AutoCreateRefTerm = "InNewMode"))
	void UpdateAllPlayersSpectatingTargets(const FName& InNewMode, const bool bInSkipSpectatorsWithValidTargets);
//~ End Spectating

//~ Begin Teams
public:
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void AddTeamScore(const FName& InTeamName, int32 InScore);
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InFirstTeamName, InSecondTeamName"))
	void SwapTeams(const FName& InFirstTeamName, const FName& InSecondTeamName, const bool bSwapScore = true);
	
	UFUNCTION(Category = "Teams", BlueprintImplementableEvent, meta = (DisplayName = "OnTeamsSwapped"))
	void K2_OnTeamsSwapped(const FName& InFirstTeamName, const FName& InSecondTeamName, const bool bScoreSwapped);

	//UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	void OnPlayerJoinTeam(class AIDPlayerController* InPlayerController, const FTeamIdentity& InNewTeamIdentity);
	
	//UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	void OnPlayerLeaveTeam(class AIDPlayerController* InPlayerController, const FTeamIdentity& InOldTeamIdentity);
	
protected:
	
	UFUNCTION(Category = "Teams", BlueprintPure, BlueprintNativeEvent, meta = (DisplayName = "TryGetNewTeamForNewPlayer"))
	bool K2_TryGetNewTeamForNewPlayer(class AIDPlayerController* InPlayerController, FName& OutNewTeamName) const;
	
	UFUNCTION(Category = "Teams", BlueprintPure, BlueprintNativeEvent, meta = (DisplayName = "TrySelectUniqueSlotForPlayerJoiningNewTeam", AutoCreateRefTerm = "InNewTeamName"))
	bool K2_TrySelectUniqueSlotForPlayerJoiningNewTeam(class AIDPlayerController* InPlayerController, const FName& InNewTeamName, const TArray<int32>& InFreeUniqueSlotArray, int32& OutNewUniqueSlotIndex) const;
//~ End Teams
	
//~ Begin GhostMode
public:
	
	UFUNCTION(Category = "GhostMode", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetGhostModeTeleportDestination"))
	bool K2_GetGhostModeTeleportDestination(class APlayerCharacter* InPlayerCharacter, FVector& OutLocation, FRotator& OutRotation) const;
	
	UFUNCTION(Category = "GhostMode", Exec, BlueprintCallable)
	void UnGhostAllPlayerCharacters(const bool bBotsOnly);
//~ End GhostMode

//~ Begin Skin
/*public:

	UFUNCTION(Category = "Skin", BlueprintCallable)
	void UpdateAllCharactersSkinType();*/
//~ End Skin

//~ Begin Incap
public:

	UFUNCTION(Category = "Incap", BlueprintCallable)
	void ReviveIncappedPlayerCharacters();
//~ End Incap

//~ Begin Items
public:
	
	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "PostCharacterInitializeInventory"))
	void K2_PostCharacterInitializeInventory(class AIDCharacter_Base* InCharacter);
	
	UFUNCTION(Category = "Items", BlueprintNativeEvent, meta = (DisplayName = "ShouldSpawnItemDrop"))
	bool K2_ShouldSpawnItemDrop(const FInventoryItem& InItem, const FVector& InLocation, class AIDCharacter_Base* InSpawnInstigator) const;
	
	UFUNCTION(Category = "Items", BlueprintNativeEvent, meta = (DisplayName = "ItemActor: OnSpawn"))
	void K2_ItemActorOnSpawn(class AIDItem* InItem);
	
	UFUNCTION(Category = "Items", BlueprintImplementableEvent, meta = (DisplayName = "ItemActor: PreEndPlay"))
	void K2_ItemActorPreEndPlay(class AIDItem* InItem);
//~ End Items

//~ Begin NPCs
public:

	UFUNCTION(Category = "NPCs", BlueprintCallable)
	int32 GetRegisteredNPCNum() const { return NPCSet.Num(); }

	UFUNCTION(Category = "NPCs", BlueprintCallable, meta = (DisplayName = "SpawnNPC"))
	bool K2_SpawnNPC(const TSubclassOf<class ANonPlayerCharacter>& InNPCClass, const FVector& InLocation, const FRotator& InRotation);
	bool SpawnNPC(const TSubclassOf<class ANonPlayerCharacter>& InNPCClass, const FVector& InLocation, const FRotator& InRotation);
	
	UFUNCTION(Category = "NPCs", BlueprintCallable, meta = (DisplayName = "SpawnNPCSquad", AutoCreateRefTerm = "InNPCClass, InSpawnPointTag", KeyWords = "SpawnSquad"))
	int32 K2_SpawnNPCSquad(const FName& InNPCClass, const int32 InSquadSize, const FName& InSpawnPointTag, const int32 InMaxSpawnPoints = 10, const bool bDisableFilters = false);
	int32 SpawnNPCSquad(const FName& InNPCClass, const int32 InSquadSize, const FName& InSpawnPointTag, const int32 InMaxSpawnPoints = 10, const bool bDisableFilters = false);
	
	UFUNCTION(Category = "NPCs", BlueprintCallable)
	bool IsNPCAssaultForced() const { return bNPCAssaultForced; }
	
	UFUNCTION(Category = "NPCs", BlueprintCallable)
	void BeginForcedNPCAssault();
	
	UFUNCTION(Category = "NPCs", BlueprintCallable)
	void EndForcedNPCAssault();

	UFUNCTION(Category = "NPCs", BlueprintCallable)
	void OnNPCDied(class ANonPlayerCharacter* InCharacter);

	UPROPERTY(Category = "NPCs", BlueprintAssignable)
	FDefaultEventSignature OnForceNPCAssaultStateChangedDelegate;

protected:
	
	UFUNCTION(Category = "NPCs", BlueprintCallable, BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InNPCClass", DisplayName = "FilterSquadSpawnPoints"))
	TArray<AActor*> K2_FilterSquadSpawnPoints(const FName& InNPCClass, const TArray<class AActor*>& InSpawnActorArray) const;

	UPROPERTY(Category = "NPCs", EditDefaultsOnly, BlueprintReadWrite, meta = (ClampMin = "0", UIMax = "999"))
	int32 MaxNPCs;
	
	UPROPERTY(Category = "NPCs", EditDefaultsOnly, BlueprintReadWrite, meta = (ClampMin = "0", UIMax = "999"))
	int32 NPCSpawnLimitShortPeriod;
	
	UPROPERTY(Category = "NPCs", EditDefaultsOnly, BlueprintReadWrite, meta = (ClampMin = "0.0", UIMax = "999.0"))
	float NPCSpawnLimitShortPeriodSeconds;
	
	UPROPERTY(Category = "NPCs", EditDefaultsOnly, BlueprintReadWrite, meta = (ClampMin = "0", UIMax = "999"))
	int32 NPCSpawnLimitLongPeriod;
	
	UPROPERTY(Category = "NPCs", EditDefaultsOnly, BlueprintReadWrite, meta = (ClampMin = "0.0", UIMax = "999.0"))
	float NPCSpawnLimitLongPeriodSeconds;
	
	UPROPERTY()
	TSet<class ANonPlayerCharacter*> NPCSet;
	
	UPROPERTY()
	bool bNPCAssaultForced;
//~ End NPCs
	
//~ Begin Mood
public:
	
	UFUNCTION(Category = "Mood", BlueprintCallable)
	float GetCurrentPlayerMoodAdditive() const { return CurrentPlayerMoodAdditive; }
	
	UFUNCTION(Category = "Mood", BlueprintCallable)
	void SetCurrentPlayerMoodAdditive(float InAdditive);
	
	UFUNCTION(Category = "Mood", BlueprintCallable)
	float GetCurrentPlayerMoodOverride() const { return CurrentPlayerMoodOverride; }
	
	UFUNCTION(Category = "Mood", BlueprintCallable)
	void SetCurrentPlayerMoodOverride(float InOverride = -1.0f);
	
	UFUNCTION(Category = "Mood", BlueprintCallable)
	float GetPlayerMoodValue(class APlayerCharacter* InPlayerCharacter) const;
	
protected:
	
	UFUNCTION(Category = "Mood", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "AdjustCurrentPlayerMoodValue"))
	float K2_AdjustPlayerMoodValue(class APlayerCharacter* InPlayerCharacter, float InCurrentValue) const;
	
	UPROPERTY()
	float CurrentPlayerMoodAdditive;
	
	UPROPERTY()
	float CurrentPlayerMoodOverride;
//~ End Mood

//~ Begin Vehicles
public:

	UFUNCTION(Category = "Vehicles", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerEnterVehicle"))
	bool K2_PostCharacterEnterVehicle(class AIDCharacter_Base* InCharacter, class AIDVehicle* InVehicle);

	UFUNCTION(Category = "Vehicles", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerLeaveVehicle"))
	bool K2_PostCharacterLeaveVehicle(class AIDCharacter_Base* InCharacter, class AIDVehicle* InVehicle);
//~ End Vehicles
	
//~ Begin Analyst
public:
	
	UFUNCTION(Category = "Analyst", BlueprintCallable)
	FORCEINLINE class AAnalyst* GetAnalyst() const { return Analyst; }

	UFUNCTION(Category = "Analyst", BlueprintCallable)
	const TMap<ELoudEventType, float>& GetLoudEventDefaultValues() const { return LoudEventDefaultValues; }

protected:
	class AAnalyst* SpawnAnalyst();

	UPROPERTY(Category = "Analyst", BlueprintReadOnly)
	TObjectPtr<class AAnalyst> Analyst;

	UPROPERTY(Category = "Analyst", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<AAnalyst> AnalystClass;

	UPROPERTY(Category = "Analyst", BlueprintReadOnly, EditDefaultsOnly)
	TMap<ELoudEventType, float> LoudEventDefaultValues;
//~ End Analyst

//~ Begin AI
public:

	UFUNCTION(Category = "AI", BlueprintCallable)
	const bool IsAIDisabled() const { return bAIDisabled; }

	UFUNCTION(Category = "AI | Debug", Exec, BlueprintCallable)
	void SetAIDisabled(bool bDisabled);

	UFUNCTION(Category = "AI", BlueprintCallable)
	const TArray<TSubclassOf<class AIDTactic>>& GetTacticSubclassArray() { return TacticSubclassArray; }

protected:

	UPROPERTY(Category = "AI | Debug", EditDefaultsOnly)
	bool bAIDisabled;

	UPROPERTY(Category = "AI", EditDefaultsOnly)
	TArray<TSubclassOf<class AIDTactic>> TacticSubclassArray;
//~ End AI

//~ Begin Widgets
public:

	UFUNCTION(Category = "Widgets", BlueprintCallable)
	void SetAllPlayersHUDVisibility(const bool bVisible);
//~ End Widgets

//~ Begin PopUp
public:

	UFUNCTION(Category = "PopUp", BlueprintCallable, meta = (AutoCreateRefTerm = "InPopUpType"))
	void ShowPopUp(FPopUpCloseSignature InCallbackEvent, const FName& InPopUpType, TArray<FName> InShowToTeamArray, const float InMaxShowTime = 40.0f);

	UFUNCTION(Category = "PopUp", BlueprintCallable)
	void TryClosePopUp(const bool bForceClose);
	
	UFUNCTION(Category = "PopUp", BlueprintCallable)
	void ResetPopUpState();

protected:
	FPopUpCloseSignature OnPopUpClose;
	FTimerHandle PopUpCloseHandle;
//~ End PopUp

//~ Begin Reset
public:

	UFUNCTION(Category = "Reset", BlueprintCallable)
	void ResetLevelAdvanced(const bool bResetControllers = true, const bool bResetPlayerStates = true, const bool bResetPawns = true, const bool bResetGameMode = true, const bool bResetOtherActors = true, const bool bCallLevelScriptActorLevelReset = true);

	UFUNCTION(Category = "Reset", BlueprintCallable)
	void CleanUpActors(const bool bSkipIfInfoActor = true, const bool bSkipIfNotMovableRoot = true, const bool bSkipIfNoPrimitiveComponents = true);
//~ End Reset

//~ Begin Miscellaneous
public:

protected:

	//UPROPERTY(Category = "Miscellaneous", BlueprintReadOnly, EditDefaultsOnly)
	//FIntelligenceData IntelligenceData;

	UPROPERTY(Category = "Miscellaneous", EditDefaultsOnly)
	FProceduralData ProceduralData;
//~ Begin Miscellaneous

//~ Begin Cached
public:
	class AIDLevelScriptActor* GetIDLevelScriptActor() const { return IDLevelScriptActor; }
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly, Transient)
	TObjectPtr<class AIDGameState> IDGameState;

	UPROPERTY(Category = "Cached", BlueprintReadOnly, Transient)
	TObjectPtr<class AIDLevelScriptActor> IDLevelScriptActor;
//~ Begin Cached
};
