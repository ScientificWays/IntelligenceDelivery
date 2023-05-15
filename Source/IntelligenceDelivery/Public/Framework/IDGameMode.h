// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"
#include "Framework/Types_Delegates.h"

//#include "Gameplay/Types_Gameplay.h"
#include "Gameplay/AI/Tactics/IDTacticMeta.h"

#include "IDGameMode.generated.h"

DECLARE_DYNAMIC_DELEGATE_OneParam(FPopUpCloseSignature, const bool, bInteractAccept);

/**
* 
*/
UCLASS(Abstract, HideFunctions = "GetDefaultPawnClassForController, StartPlay, HasMatchStarted, HasMatchEnded, HandleStartingNewPlayer, MustSpectate, CanSpectate, ChoosePlayerStart, FindPlayerStart, PlayerCanRestart, SpawnDefaultPawnFor, SpawnDefaultPawnAtTransform, InitStartSpot, InitializeHUDForPlayer")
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
public:
	
	UFUNCTION(Category = "Initialize", BlueprintCallable)
	bool GameHasStarted() { return bGameHasStarted; }

	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, Category = "Initialize", meta = (DisplayName = "ApplyMapSetting"))
	void K2_ApplyMapSetting(const FName& InKey, const FString& InValue);

	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, Category = "Initialize", meta = (DisplayName = "RegisterSpawnActor"))
	void K2_RegisterSpawnActor(class AMapPointSpawn* InPointSpawnActor);

	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, Category = "Initialize", meta = (DisplayName = "RegisterSafeArea"))
	void K2_RegisterSafeArea(class ASafeAreaVolume* InSafeAreaActor);

protected:
	void PostSeamlessTravel() override; // AGameModeBase
	void StartToLeaveMap() override; // AGameModeBase
	void PostInitializeComponents() override; // AActor
	void InitGame(const FString& InMapName, const FString& InOptions, FString& InOutErrorMessage) override; // AGameModeBase
	void StartPlay() override; // AGameModeBase

	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, meta = (DisplayName = "PreGameSetup"))
	void K2_PreGameSetup();

	UFUNCTION(Category = "Initialize", BlueprintCallable)
	bool TryStartGame();

	UPROPERTY(Category = "Initialize", BlueprintReadOnly, EditDefaultsOnly)
	bool bDelayedGameStart;

	UPROPERTY(Category = "Initialize", BlueprintReadOnly)
	bool bGameHasStarted;
//~ End Initialize

//~ Begin Procedural
public:

	UFUNCTION(Category = "Procedural", BlueprintCallable)
	AArchitect* GetArchitect() const
	{
		return Architect;
	}
	
	UFUNCTION(Category = "Procedural", BlueprintCallable, meta = (GetByRef))
	const TArray<FName>& GetStageArray() const
	{
		return ProceduralData.StageOverrideList;
	}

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
	AArchitect* Architect;
//~ End Procedural
	
//~ Begin Phases
//~ End Phases
	
//~ Begin Spawning
public:
	
	UFUNCTION(Category = "Spawning", BlueprintCallable)
	bool TryRespawnPlayer(AController* InController);
	
	UFUNCTION(Category = "Spawning", BlueprintCallable)
	void TryRespawnAllPlayerCharacters(const bool bDeadOnly = false);
	
	UFUNCTION(Exec, Category = "Spawning", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", Keywords = "create"))
	void RespawnTeamPlayerCharacters(const FName& InTeamName, const bool bDeadOnly = false);
	
	UFUNCTION(Category = "Spawning", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", Keywords = "create"))
	void RespawnTeamUniqueSlotPlayerCharacters(const FName& InTeamName, const bool bDeadOnly = false);
	
	UFUNCTION(Category = "Spawning", BlueprintCallable, meta = (DisplayName = "SpawnNewPlayerCharacter", AutoCreateRefTerm = "InPlayerCharacterClass, InTeamIdentity", Keywords = "create"))
	class APlayableCharacter* K2_SpawnNewPlayerCharacter(const TSubclassOf<APlayableCharacter>& InPlayerCharacterClass, const FTeamIdentity& InTeamIdentity, FString InOverrideBotName = TEXT(""), const bool bOverrideTransform = false, FVector InOverrideLocation = FVector::ZeroVector, FRotator InOverrideRotation = FRotator::ZeroRotator);
	class APlayableCharacter* SpawnNewPlayerCharacter(const TSubclassOf<APlayableCharacter>& InPlayerCharacterClass, const FTeamIdentity& InTeamIdentity, FString InOverrideBotName = TEXT(""), const bool bOverrideTransform = false, FVector InOverrideLocation = FVector::ZeroVector, FRotator InOverrideRotation = FRotator::ZeroRotator);
	
protected:
	void HandleStartingNewPlayer_Implementation(APlayerController* InPlayerController) override; // AGameModeBase
	UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override; // AGameModeBase
	bool MustSpectate_Implementation(APlayerController* InPlayerController) const override; // AGameModeBase
	bool PlayerCanRestart_Implementation(APlayerController* InPlayerController) override; // AGameModeBase
	void RestartPlayer(AController* InController) override; // AGameModeBase
	bool ShouldSpawnAtStartSpot(AController* InController) override { return false; } // AGameModeBase
	AActor* ChoosePlayerStart_Implementation(AController* InController) override; // AGameModeBase
	APawn* SpawnDefaultPawnFor_Implementation(AController* InController, AActor* InStartSpot) override; // AGameModeBase
	
	UFUNCTION(Category = "Spawning", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetRespawnTypeForPlayer"))
	ERespawnType K2_GetRespawnTypeForPlayer(AController* InController) const;

	UFUNCTION(Category = "Spawning", BlueprintCallable, BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InTeamName", DisplayName = "GetBestTeamSpawnForPlayer"))
	AActor* K2_GetBestTeamSpawnForPlayer(AController* InController, const FName& InTeamName, const TArray<AMapPointSpawn*>& InTeamPointSpawnArray) const;

	UFUNCTION(Category = "Spawning", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetClassSelectArrayForRestartPlayer"))
	bool K2_GetClassSelectArrayForRestartPlayer(class AIDPlayerController* InPlayerController, TArray<FName>& OutClassSelectArray) const;

	UFUNCTION(Category = "Spawning", BlueprintImplementableEvent, meta = (DisplayName = "GetNewPawnClassForRestartPlayer"))
	TSubclassOf<APawn> K2_GetNewPawnClassForRestartPlayer(class AIDPlayerController* InPlayerController) const;

	UFUNCTION(Category = "Spawning", BlueprintImplementableEvent, meta = (DisplayName = "TryGetExistingPawnForRestartPlayer"))
	APawn* K2_TryGetExistingPawnForRestartPlayer(class AIDPlayerController* InPlayerController) const;

	UFUNCTION(Category = "Spawning", BlueprintCallable)
	void DelayedPlayerCharacterRespawn(AController* InController, float InRespawnDelay);
	
	UPROPERTY(Category = "Spawning", BlueprintReadOnly)
	TMap<AController*, FTimerHandle> RespawnDelayHandleMap;
	
	UFUNCTION(Exec, Category = "Spawning | Debug", BlueprintCallable)
	void DisableBlueprintCharacterSpawn(bool bPlayerCharacters, bool bNonPlayerCharacters);

protected:

	UPROPERTY(Category = "Spawning | Debug", EditDefaultsOnly)
	bool bDisableBlueprintCharacterSpawn_PlayerCharacters;

	UPROPERTY(Category = "Spawning | Debug", EditDefaultsOnly)
	bool bDisableBlueprintCharacterSpawn_NonPlayerCharacters;
//~ End Spawning

//~ Begin Teams
public:
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (GetByRef, AutoCreateRefTerm = "InTeamName"))
	const FLobbyTeamUniqueSlotClassData& GetTeamUniqueSlotClassData(const FName& InTeamName) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", Keywords = "Create, Initialize"))
	FTeamData& RegisterTeamData(const FName& InTeamName, int32 InUniqueSlotNum, const TArray<TSubclassOf<class APlayableCharacter>>& InUniqueSlotAllowedClassArray, int32 InMaxHumanPlayers);
	
	UFUNCTION(Category = "Teams", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "TryGetNewTeamForRestartPlayer"))
	bool K2_TryGetNewTeamForRestartPlayer(class AIDPlayerController* InPlayerController, FName& OutNewTeamName) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	void OnPlayerJoinTeam(class AIDPlayerController* InPlayerController, FTeamIdentity InNewTeamIdentity);
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	void OnPlayerLeaveTeam(class AIDPlayerController* InPlayerController, const FTeamIdentity& InOldTeamIdentity);
	
	UFUNCTION(Category = "Teams", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "ShouldDestroyUnPossessedPawn", AutoCreateRefTerm = "InTeamIdentity"))
	bool K2_ShouldDestroyUnPossessedPawn(class AIDPlayerController* InPlayerController, const FTeamIdentity& InTeamIdentity) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "TrySelectUniqueSlotForPlayerJoiningNewTeam", AutoCreateRefTerm = "InNewTeamName"))
	bool K2_TrySelectUniqueSlotForPlayerJoiningNewTeam(class AIDPlayerController* InPlayerController, const FName& InNewTeamName, const TArray<int32>& InFreeUniqueSlotArray, int32& OutNewUniqueSlotIndex) const;
	
protected:
	void RegisterTeams();

	// Default variable used in editor preview mode
	UPROPERTY(Category = "Teams", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FLobbyTeamUniqueSlotClassData> TeamUniqueSlotClassDataArray;
//~ End Teams
	
//~ Begin Characters
public:
	
	UFUNCTION(Category = "Characters", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnDieShouldRespawnPlayer"))
	bool K2_OnDieShouldRespawnPlayer(class APlayableCharacter* InPlayerCharacter, AController* InController, float& OutDelay) const;

	UFUNCTION(Category = "Characters", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerCharacterSpawn"))
	void K2_OnPlayerCharacterSpawn(class APlayableCharacter* InPlayerCharacter);
	
	UFUNCTION(Category = "Characters", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetGhostModeTeleportDestination"))
	bool K2_GetGhostModeTeleportDestination(class APlayableCharacter* InPlayerCharacter, FVector& OutLocation, FRotator& OutRotation) const;
	
	UFUNCTION(Category = "Characters", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "AdjustFallDamage"))
	float K2_AdjustFallDamage(class AIDCharacter_Base* InCharacter, float InDamage, float InFallVelocty, const FHitResult& InHitResult) const;
	
	UFUNCTION(Category = "Characters", BlueprintCallable)
	void SetAllCharactersFreeze(const bool bFreezed);
	
	UFUNCTION(Category = "Characters", BlueprintCallable)
	void UpdateAllCharactersSkinType();
	
	UFUNCTION(Category = "Characters", BlueprintCallable)
	void ReviveIncappedPlayerCharacters();
	
	UFUNCTION(Exec, Category = "Characters", BlueprintCallable)
	void UnGhostAllPlayerCharacters(const bool bBotsOnly);

	UFUNCTION(Category = "Characters", BlueprintCallable)
	void HandlePlayerCharacterDie(class APlayableCharacter* InPlayerCharacter);
//~ End Characters

//~ Begin Items
public:
	
	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "PlayerInitializeInventory"))
	void K2_PlayerInitializeInventory(class APlayableCharacter* InPlayerCharacter);
	
	UFUNCTION(Category = "Items", BlueprintNativeEvent, meta = (DisplayName = "ShouldSpawnItemDrop"))
	bool K2_ShouldSpawnItemDrop(const FVector& InLocation, const FInventoryItem& InItem) const;
	
	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanPickupItem"))
	bool K2_CanCharacterPickupItem(class AIDCharacter_Base* InCharacter, class AIDItem* InItem) const;
	
	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanUseSupplyBag"))
	bool K2_CanCharacterUseSupplyBag(class AIDCharacter_Base* InCharacter, class AIDSupplyBag* InSupplyBag) const;
	
	UFUNCTION(Category = "Items", BlueprintImplementableEvent, meta = (DisplayName = "OnItemSpawn"))
	bool K2_OnItemSpawn(class AIDItem* InItem);
	
	UFUNCTION(Category = "Items", BlueprintImplementableEvent, meta = (DisplayName = "OnItemDestroyed"))
	bool K2_OnItemDestroyed(class AIDItem* InItem);
//~ End Items
	
//~ Begin NPCs
public:

	UFUNCTION(Category = "NPCs", BlueprintCallable)
	int32 GetRegisteredNPCNum() const { return NPCSet.Num(); }

	UFUNCTION(Category = "NPCs", BlueprintCallable, meta = (DisplayName = "SpawnNPC"))
	bool K2_SpawnNPC(const FName& InNPCType, const FVector& InLocation, const FRotator& InRotation);
	bool SpawnNPC(const FName& InNPCType, const FVector& InLocation, const FRotator& InRotation);
	
	UFUNCTION(Category = "NPCs", BlueprintCallable, meta = (DisplayName = "SpawnNPCSquad", AutoCreateRefTerm = "InNPCType"))
	int32 K2_SpawnNPCSquad(const FName& InNPCType, const int32 InSquadSize, const TSet<FName>& InSpawnPointFilterTags, const int32 InMaxSpawnPoints = 10);
	int32 SpawnNPCSquad(const FName& InNPCType, const int32 InSquadSize, const TSet<FName>& InSpawnPointFilterTags, const int32 InMaxSpawnPoints = 10);
	
	UFUNCTION(Category = "NPCs", BlueprintCallable)
	bool IsNPCAssaultForced() const { return bNPCAssaultForced; }
	
	UFUNCTION(Category = "NPCs", BlueprintCallable)
	void BeginForcedNPCAssault();
	
	UFUNCTION(Category = "NPCs", BlueprintCallable)
	void EndForcedNPCAssault();

	UFUNCTION(Category = "NPCs", BlueprintCallable)
	void HandleNPCDie(class ANonPlayableCharacter* InCharacter);

	UPROPERTY(Category = "NPCs", BlueprintAssignable)
	FDefaultEventSignature OnForceNPCAssaultStateChangedDelegate;

protected:
	
	UFUNCTION(Category = "NPCs", BlueprintCallable, BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InNPCType", DisplayName = "FilterSquadSpawnPoints"))
	TArray<class AMappingActor_Base*> K2_FilterSquadSpawnPoints(const FName& InNPCType, const TArray<class AMappingActor_Base*>& InSpawnActorArray) const;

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
	TSet<class ANonPlayableCharacter*> NPCSet;
	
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
	float GetPlayerMoodValue(class APlayableCharacter* InPlayerCharacter) const;
	
protected:
	
	UFUNCTION(Category = "Mood", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "AdjustCurrentPlayerMoodValue"))
	float K2_AdjustPlayerMoodValue(class APlayableCharacter* InPlayerCharacter, float InCurrentValue) const;
	
	UPROPERTY()
	float CurrentPlayerMoodAdditive;
	
	UPROPERTY()
	float CurrentPlayerMoodOverride;
//~ End Mood

//~ Begin Vehicles
public:

	UFUNCTION(Category = "Vehicle", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanPlayerEnterVehicle"))
	bool K2_CanCharacterEnterVehicle(class AIDCharacter_Base* InCharacter, class AIDVehicle* InVehicle) const;
	
	UFUNCTION(Category = "Vehicle", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanPlayerLeaveVehicle"))
	bool K2_CanCharacterLeaveVehicle(class AIDCharacter_Base* InCharacter, class AIDVehicle* InVehicle) const;

	UFUNCTION(Category = "Vehicle", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerEnterVehicle"))
	bool K2_OnCharacterEnterVehicle(class AIDCharacter_Base* InCharacter, class AIDVehicle* InVehicle);

	UFUNCTION(Category = "Vehicle", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerLeaveVehicle"))
	bool K2_OnCharacterLeaveVehicle(class AIDCharacter_Base* InCharacter, class AIDVehicle* InVehicle);
//~ End Vehicles
	
//~ Begin Analyst
public:
	
	UFUNCTION(Category = "Analyst", BlueprintCallable)
	class AAnalyst* GetAnalyst() const { return Analyst; }

	UFUNCTION(Category = "Analyst", BlueprintCallable, meta = (GetByRef))
	const TMap<ELoudEventType, float>& GetLoudEventDefaultValues() const { return LoudEventDefaultValues; }

protected:
	
	UFUNCTION(Category = "Analyst", BlueprintNativeEvent)
	class AAnalyst* SpawnAnalyst();

	UPROPERTY(Category = "Analyst", BlueprintReadOnly)
	class AAnalyst* Analyst;

	UPROPERTY(Category = "Analyst", EditDefaultsOnly, BlueprintReadOnly)
	TMap<ELoudEventType, float> LoudEventDefaultValues;
//~ End Analyst

//~ Begin AI
public:

	UFUNCTION(Category = "AI", BlueprintCallable)
	const bool IsAIDisabled() const
	{
		return bAIDisabled;
	}

	UFUNCTION(Exec, Category = "AI | Debug", BlueprintCallable)
	void SetAIDisabled(bool bDisabled);

	UFUNCTION(Category = "AI", BlueprintCallable)
	const TArray<TSubclassOf<class AIDTacticMeta>>& GetTacticMetaSubclassArray() { return TacticMetaSubclassArray; };

protected:

	UPROPERTY(Category = "AI | Debug", EditDefaultsOnly)
	bool bAIDisabled;

	UPROPERTY(Category = "AI", EditDefaultsOnly)
	TArray<TSubclassOf<class AIDTacticMeta>> TacticMetaSubclassArray;
//~ End AI

//~ Begin UI
public:

	UFUNCTION(Category = "UI", BlueprintCallable)
	void SetAllPlayersHUDVisibility(const bool bVisible);
//~ End UI

//~ Begin PopUp
public:

	UFUNCTION(Category = "PopUp", BlueprintCallable, meta = (AutoCreateRefTerm = "InPopUpType"))
	void ShowPopUp(FPopUpCloseSignature InCallbackEvent, const FName& InPopUpType, TArray<FName> InAffectedTeamArray, const float InMaxTime);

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
	void CustomResetLevel(const bool bResetControllers = true, const bool bResetPawns = true, const bool bResetOtherActors = true, const bool bResetGameMode = true, const bool bCallLevelReset = true);
//~ End Reset

//~ Begin Miscellaneous
public:

	UFUNCTION(Category = "Miscellaneous", BlueprintCallable)
	void ReturnToLobby();

protected:

	UPROPERTY(Category = "Miscellaneous", EditDefaultsOnly, BlueprintReadOnly)
	FIntelligenceData IntelligenceData;

	UPROPERTY(Category = "Miscellaneous", EditDefaultsOnly)
	FProceduralData ProceduralData;
//~ Begin Miscellaneous

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	class AIDGameState* IDGameState;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	class AIDLevelScriptActor* IDLevelScriptActor;
//~ Begin Cached
};
