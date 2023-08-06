// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/IDGameState_Base.h"

#include "Framework/Types_Lobby.h"
#include "Framework/Types_Delegates.h"

#include "IDGameState_MainMenu.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAssetTypeLoadStartSignature, const FPrimaryAssetType&, InPrimaryAssetType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAssetTypeLoadFinishSignature, const FPrimaryAssetType&, InPrimaryAssetType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAddonsLoadFinishSignature, const bool, bSuccess);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDGameState_MainMenu : public AIDGameState_Base
{
	GENERATED_BODY()

public:

	AIDGameState_MainMenu();
	
//~ Begin Initialize
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	void PostInitializeComponents() override; // AActor
	void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Players
protected:
	virtual void AddPlayerState(APlayerState* InPlayerState) override; // AGameStateBase
	virtual void RemovePlayerState(APlayerState* InPlayerState) override; // AGameStateBase
//~ End Players

//~ Begin Lobby
public:
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	const TArray<FLobbyTeamSlotData>& GetLobbyTeamSlotDataArray() const { return LobbyTeamSlotDataArray; }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	TArray<FLobbyTeamSlotData>& GetLobbyTeamSlotDataArrayEditable() { return LobbyTeamSlotDataArray; }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	bool HasLobbyTeamSlotData(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	bool GameModeHasLobbyTeamData(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	const TArray<FLobbyTeamData>& GetLobbyTeamDataArray() const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const FLobbyTeamData& GetLobbyTeamData(const FName& InTeamName) const;

	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const FLobbyTeamSlotData& GetLobbyTeamSlotData(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	FLobbyTeamSlotData& GetLobbyTeamSlotDataEditable(const FName& InTeamName);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	int32 GetLobbyTeamFreeUniqueSlotIndex(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	int32 GetLobbyTeamFreeCommonSlotIndex(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	bool TeamHasFreeCommonSlotIndex(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	FLobbySlot& GetLobbyTeamFreeCommonSlotEditable(const FName& InTeamName);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	FLobbySlot& GetLobbyPlayerCommonSlotEditable(AIDPlayerState* InIDPlayerState);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void GetTeamPlayerArray(const FName& InTeamName, TArray<class AIDPlayerState*>& OutArray);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	bool IsTeamJoinable(const FTeamIdentity& InTeamIdentity) const;
	
	UPROPERTY(Category = "Lobby", BlueprintAssignable)
	FDefaultEventSignature OnLobbyTeamSlotDataArrayChanged;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintAuthorityOnly)
	void CloseLobbyOptionList();
	
	UPROPERTY(Category = "Lobby", BlueprintAssignable)
	FDefaultEventSignature OnCloseLobbyOptionList;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintCosmetic)
	void OpenLobby() { OnOpenLobby.Broadcast(); }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintCosmetic)
	void CloseLobby() { OnCloseLobby.Broadcast(); }
	
	UPROPERTY(Category = "Lobby", BlueprintAssignable)
	FDefaultEventSignature OnOpenLobby;
	
	UPROPERTY(Category = "Lobby", BlueprintAssignable)
	FDefaultEventSignature OnCloseLobby;
	
protected:
	void RebuildTeamSlotDataArray();
	void AssignPlayersToTeamSlotsByTeamIdentity();

	UPROPERTY(ReplicatedUsing = "OnRep_LobbyTeamSlotDataArray")
	TArray<FLobbyTeamSlotData> LobbyTeamSlotDataArray;
	
	UFUNCTION()
	virtual void OnRep_LobbyTeamSlotDataArray();
//~ End Lobby

//~ Begin ClassSelect
public:
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	bool CanSelectUniqueSlotClass(const FTeamIdentity& InTeamIdentity, int32 InClassArrayIndex) const;
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	TSubclassOf<class APlayerCharacter> GetTeamUniqueSlotClassByArrayIndex(const FName& InTeamName, int32 InClassArrayIndex) const;
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const TArray<TSubclassOf<class APlayerCharacter>>& GetTeamUniqueSlotAllowedClassArray(const FName& InTeamName) const;
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	TSubclassOf<class APlayerCharacter> GetUniqueSlotSelectedClass(const FTeamIdentity& InTeamIdentity) const;
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void GetLobbyTeamUniqueSlotClassArray(const FName& InTeamName, TArray<TSubclassOf<class APlayerCharacter>>& OutArray);
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void GetLobbyTeamFreeUniqueSlotClassArray(const FName& InTeamName, TArray<TSubclassOf<class APlayerCharacter>>& OutArray);
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable, BlueprintAuthorityOnly)
	void AutoFillLobbyTeamUniqueSlotClassData();
//~ End ClassSelect

//~ Begin Settings
public:
	
	UFUNCTION(Category = "Settings", BlueprintCallable)
	const FIDGameSettings& GetGameSettings() const { return GameSettings; }
	
	UFUNCTION(Category = "Settings", BlueprintCallable)
	const FIDSessionSettings& GetSessionSettings() const { return SessionSettings; }
	
	UFUNCTION(Category = "Settings", BlueprintCallable)
	int32 GetConnectionsNumForCurrentSettings() const;
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	void ResetGameSettings();
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	void ResetSessionSettings();
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	bool TrySetGameSettingsAsset(class UIDDataAsset_Base* InDataAsset);
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly, meta = (AutoCreateRefTerm = "InSessionSettings"))
	void SetSessionSettings(const FIDSessionSettings& InSessionSettings);

	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	void AutoSetGameSettings();
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	void LoadSessionSettings();
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	bool RequestCreateLobbyFromCurrentSettings(APlayerController* InPlayerController, bool bCheckAssets = false);
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	bool RequestStartGameFromLobby(bool bCheckAssets = true);
	
	UPROPERTY(Category = "Settings", BlueprintAssignable)
	FDefaultEventSignature OnGameSettingsChanged;
	
protected:
	void SetGameSettingsFromGameInstance();

	UPROPERTY(ReplicatedUsing = "OnRep_GameSettings")
	FIDGameSettings GameSettings;

	UPROPERTY()
	FIDSessionSettings SessionSettings;

	UFUNCTION()
	virtual void OnRep_GameSettings();
//~ End Settings

//~ Begin Addons
public:

	UFUNCTION(Category = "Addons", BlueprintCallable)
	void ReloadAddons();

	UFUNCTION(Category = "Addons", BlueprintImplementableEvent, meta = (DisplayName = "ReloadAddons"))
	void K2_ReloadAddons();

	UFUNCTION(Category = "Addons", BlueprintCallable)
	void ReloadAddonsFinish(const bool bSuccess);
	
	UFUNCTION(Category = "Addons", BlueprintCallable, meta = (AutoCreateRefTerm = "InPrimaryAssetType"))
	void StartPrimaryAssetTypeLoad(const FPrimaryAssetType& InPrimaryAssetType);
	
	UFUNCTION(Category = "Addons", BlueprintImplementableEvent, meta = (AutoCreateRefTerm = "InPrimaryAssetType", DisplayName = "OnAssetTypeLoadStart"))
	void K2_OnAssetTypeLoadStart(const FPrimaryAssetType& InPrimaryAssetType);
	
	UFUNCTION(Category = "Addons", BlueprintImplementableEvent, meta = (AutoCreateRefTerm = "InPrimaryAssetType", DisplayName = "OnAssetTypeLoadFinish"))
	void K2_OnAssetTypeLoadFinish(const FPrimaryAssetType& InPrimaryAssetType);
	
	UPROPERTY(Category = "Addons", BlueprintAssignable)
	FAssetTypeLoadStartSignature OnAssetTypeLoadStartDelegate;
	
	UPROPERTY(Category = "Addons", BlueprintAssignable)
	FAssetTypeLoadFinishSignature OnAssetTypeLoadFinishDelegate;
	
	UPROPERTY(Category = "Addons", BlueprintAssignable)
	FDefaultEventSignature OnAddonsLoadStartDelegate;

	UPROPERTY(Category = "Addons", BlueprintAssignable)
	FAddonsLoadFinishSignature OnAddonsLoadFinishDelegate;

protected:
	void OnPrimaryAssetTypeLoadFinish(const FPrimaryAssetType& InPrimaryAssetType);
//~ End Addons

//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly, Transient)
	TObjectPtr<class UIDGameInstance> IDGameInstance;
//~ End Cached
};
