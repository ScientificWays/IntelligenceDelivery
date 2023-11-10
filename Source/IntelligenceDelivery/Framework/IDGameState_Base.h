// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Lobby.h"
#include "Framework/Types_Teams.h"
#include "Framework/Types_Delegates.h"

#include "IDGameState_Base.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FSendChatMessageSignature, class AIDPlayerState*, InSenderPlayerState, const FString&, InMessageString, const bool, bTeamOnly);

/**
 * 
 */
UCLASS(Abstract, NotBlueprintable)
class INTELLIGENCEDELIVERY_API AIDGameState_Base : public AGameStateBase
{
	GENERATED_BODY()

	friend class AIDGameMode_Base;

public:

	AIDGameState_Base();
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Replication
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void InitGameSettings();
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Travel
public:

	UFUNCTION(Category = "Settings", BlueprintCallable)
	void UpdateGameInstanceTravelData() const;

	UFUNCTION(Category = "Settings", BlueprintNativeEvent, meta = (DisplayName = "ModifyChatMessage", AutoCreateRefTerm = "InTeamName, InUniqueSlot"))
	bool K2_ShouldRememberTravelTeamUniqueSlotClassOverrideData(const FName& InTeamName, const FUniqueSlot& InUniqueSlot, int32 InSlotIndex) const;
//~ End Travel
	
//~ Begin Players
protected:
	virtual void AddPlayerState(APlayerState* InPlayerState) override; // AGameStateBase
	virtual void RemovePlayerState(APlayerState* InPlayerState) override; // AGameStateBase
//~ End Players

//~ Begin Teams | Classes
public:

	UFUNCTION(Category = "Teams | Classes", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	TSubclassOf<class APlayerCharacter> GetTeamUniqueSlotClassByArrayIndex(const FName& InTeamName, int32 InClassArrayIndex) const;

	UFUNCTION(Category = "Teams | Classes", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity", KeyWords = "CanSelectUniqueSlotClass, CanSelectTeamUniqueSlotClass"))
	bool CanSetTeamUniqueSlotClassTo(const FTeamIdentity& InTeamIdentity, int32 InClassArrayIndex) const;

	UFUNCTION(Category = "Teams | Classes", BlueprintCallable, BlueprintAuthorityOnly, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	bool TrySetTeamUniqueSlotClassTo(const FTeamIdentity& InTeamIdentity, int32 InClassArrayIndex);

	UFUNCTION(Category = "Teams | Classes", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	TSubclassOf<class APlayerCharacter> GetTeamUniqueSlotSelectedClass(const FTeamIdentity& InTeamIdentity) const;

	UFUNCTION(Category = "Teams | Classes", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void GetTeamFreeUniqueSlotClassArray(const FName& InTeamName, TArray<TSubclassOf<class APlayerCharacter>>& OutArray);

	UFUNCTION(Category = "Teams | Classes", BlueprintCallable, BlueprintAuthorityOnly)
	void AutoFillTeamUniqueSlotClassData();
//~ End Teams | Classes

//~ Begin Teams
public:

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (KeyWords = "GetTeamDescriptionArray"))
	const TArray<struct FTeamDefinition>& GetTeamDefinitionArray() const;

	UFUNCTION(Category = "Teams | Definition", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", KeyWords = "GetTeamDescription"))
	const struct FTeamDefinition& GetTeamDefinition(const FName& InTeamName) const;

	UFUNCTION(Category = "Teams", BlueprintCallable)
	const TArray<FTeamData>& GetTeamDataArray() const { return TeamDataArray; }

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	bool HasTeamData(const FName& InTeamName) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const FTeamData& GetTeamData(const FName& InTeamName) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	FTeamData& GetTeamDataEditable(const FName& InTeamName);

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const TArray<FUniqueSlot>& GetTeamUniqueSlotArray(const FName& InTeamName) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void GetTeamFreeUniqueSlotIndexArray(const FName& InTeamName, TArray<int32>& OutArray) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	int32 GetTeamUniqueSlotNum(const FName& InTeamName) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	const FUniqueSlot& GetTeamUniqueSlot(const FTeamIdentity& InTeamIdentity) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	FUniqueSlot& GetTeamUniqueSlotEditable(const FTeamIdentity& InTeamIdentity);

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	int32 GetTeamScore(const FName& InTeamName) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", AdvancedDisplay = "bHumansOnly, bSkipBotsWithoutPawn, bSkipUniqueSlots"))
	void GetTeamPlayerStateArray(const FName& InTeamName, TArray<class AIDPlayerState*>& OutArray, const bool bHumansOnly = false, const bool bSkipBotsWithoutPawn = true, const bool bSkipUniqueSlots = false) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", AdvancedDisplay = "bHumansOnly"))
	void GetTeamUniqueSlotPlayerStateArray(const FName& InTeamName, TArray<class AIDPlayerState*>& OutArray, const bool bHumansOnly = false) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	int32 GetTeamHumanPlayerNum(const FName& InTeamName) const;

	UFUNCTION(Category = "Teams", BlueprintCallable)
	void GetTeamWithLeastHumanPlayers(FName& OutTeamName, const bool bNoSpectatorTeam = true);

	UFUNCTION(Category = "Teams", BlueprintCallable)
	void FilterTeamsHumanPlayers(TArray<FName>& OutTeamNameArray, const bool bNoSpectatorTeam = true);

	UFUNCTION(Category = "Teams", BlueprintCallable)
	void FilterTeamsFillPercentage(TArray<FName>& OutTeamNameArray, const bool bNoSpectatorTeam = true);

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName, InPlayerCharacterClass"))
	const FUniqueSlot& TryFindTeamUniqueSlotWithCharacterClass(const FName& InTeamName, const TSubclassOf<class APlayerCharacter>& InPlayerCharacterClass, int32& OutUniqueSlotIndex) const;

	UFUNCTION(Category = "Teams", BlueprintCallable)
	bool CanPlayerJoinTeam(const class AIDPlayerState* InPlayerState, const FTeamIdentity& InTeamIdentity) const;

	UFUNCTION(Category = "Teams", BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InTeamIdentity", DisplayName = "CanPlayerJoinTeam"))
	bool K2_CanPlayerJoinTeam(const class AIDPlayerState* InPlayerState, const FTeamIdentity& InTeamIdentity) const;

	UPROPERTY(Category = "Teams", BlueprintAssignable)
	FDefaultEventSignature OnTeamDataChanged;

protected:

	UPROPERTY(ReplicatedUsing = "OnRep_TeamDataArray")
	TArray<FTeamData> TeamDataArray;

	UFUNCTION()
	virtual void OnRep_TeamDataArray();

public:

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const FTeamUniqueSlotClassOverrideData& GetTeamUniqueSlotClassOverrideData(const FName& InTeamName) const;

	UFUNCTION(Category = "Teams", BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InTeamName"))
	TSubclassOf<APlayerCharacter> K2_GetNewTeamUniqueSlotFallbackClass(const FName& InTeamName, int32 InUniqueSlotIndex) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, BlueprintAuthorityOnly, meta = (KeyWords = "Create, Initialize"))
	FTeamData& AddNewTeam(const FName& InTeamName, int32 InUniqueSlotNum, const TArray<TSubclassOf<class APlayerCharacter>>& InUniqueSlotAllowedClassArray, int32 InMaxHumanPlayers);

	UFUNCTION(Category = "Teams", BlueprintCallable, BlueprintAuthorityOnly, meta = (KeyWords = "Create, Initialize"))
	void RemoveTeam(const FName& InTeamName);

protected:
	void UpdateTeamDataFromGameModeDataAsset();

	// Default value used in PIE
	UPROPERTY(Category = "Teams", BlueprintReadOnly, EditDefaultsOnly)
	TMap<FName, FTeamUniqueSlotClassOverrideData> TeamUniqueSlotClassOverrideDataMap;
//~ End Teams

//~ Begin Chat
public:

	/**
	 * Use this to clear and moderate user messages. It is called both on sender client and server,
	 * consider this when making changes that should not be applied twice by checking authority.
	 * @param	InMessageString		sent message string
	 * @param	bTeamOnly			desired to be shown only for team members, by default check happens only in UMG widget
	 * @return	Modified message string
	 */
	UFUNCTION(Category = "Chat", BlueprintNativeEvent, meta = (DisplayName = "ModifyChatMessage"))
	FString K2_ModifyChatMessage(class AIDPlayerState* InSenderPlayerState, const FString& InMessageString, const bool bTeamOnly) const;
	
	UFUNCTION(NetMulticast, UnReliable)
	void NetMulticast_OnSendChatMessage(class AIDPlayerState* InSenderPlayerState, const FString& InMessageString, const bool bTeamOnly);
	
	UPROPERTY(Category = "Chat", BlueprintAssignable, meta = (DisplayName = "OnSendChatMessage"))
	FSendChatMessageSignature OnSendChatMessageDelegate;
	
	UPROPERTY(Category = "Chat", BlueprintReadWrite, EditDefaultsOnly)
	int32 ChatMessageLengthLimit;
//~ End Chat

//~ Begin Settings
public:

	UFUNCTION(Category = "Settings", BlueprintCallable)
	const FIDGameSettings& GetGameSettings() const { return GameSettings; }

	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	bool TrySetDataAssetByClass(class UIDDataAsset_Base* InAsset);

	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	bool TrySetGameModeDataAsset(class UGameModeDataAsset* InAsset);

	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	bool TrySetMapDataAsset(class UMapDataAsset* InAsset);

	UFUNCTION(Category = "Settings", BlueprintCallable)
	int32 GetConnectionsNumForCurrentSettings() const;

	UFUNCTION(Category = "Settings", BlueprintCallable)
	TSubclassOf<class UIDSaveGame_Base> GetSaveGameClass() const;

	UPROPERTY(Category = "Settings", BlueprintAssignable)
	FDefaultEventSignature OnGameSettingsChanged;

	void SetGameSettingsSaveGameData(const FString& InSlot, int32 InUserIndex);
protected:
	virtual void HandleGameModeDataAssetChanged();

	// Default settings used in PIE
	UPROPERTY(Category = "Settings", BlueprintReadOnly, EditDefaultsOnly, ReplicatedUsing = "OnRep_GameSettings")
	FIDGameSettings GameSettings;

	UFUNCTION()
	virtual void OnRep_GameSettings();
//~ End Settings

//~ Begin DataTables
public:

	UFUNCTION(Category = "Settings", BlueprintCallable)
	const UDataTable* GetItemDataTable() const;
//~ End DataTables

//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly, Transient)
	TObjectPtr<class UIDGameInstance> IDGameInstance;
//~ End Cached
};
