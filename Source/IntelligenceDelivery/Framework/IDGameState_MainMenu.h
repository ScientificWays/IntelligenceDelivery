// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/IDGameState_Base.h"

#include "IDGameState_MainMenu.generated.h"

UENUM(BlueprintType)
enum class EAddonsReloadState : uint8
{
	None,
	Reloading,
	Success,
	Failed
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAssetTypeLoadStartSignature, const FPrimaryAssetType&, InPrimaryAssetType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAssetTypeLoadFinishSignature, const FPrimaryAssetType&, InPrimaryAssetType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAddonsReloadStateSignature, const EAddonsReloadState, InNewState);

/**
 * 
 */
UCLASS(Abstract, Blueprintable)
class INTELLIGENCEDELIVERY_API AIDGameState_MainMenu : public AIDGameState_Base
{
	GENERATED_BODY()

public:

	AIDGameState_MainMenu();
	
//~ Begin Replication
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Teams
//~ End Teams

//~ Begin Players
protected:
	virtual void AddPlayerState(APlayerState* InPlayerState) override; // AGameStateBase
	virtual void RemovePlayerState(APlayerState* InPlayerState) override; // AGameStateBase
//~ End Players

//~ Begin Lobby
public:

	UFUNCTION(Category = "Lobby", BlueprintCallable)
	class AIDGameModeLobbyProxy* GetLobbyProxyActor() const { return LobbyProxyActor; }

	UFUNCTION(Category = "Lobby", BlueprintCallable)
	void SetLobbyProxyActor(class AIDGameModeLobbyProxy* InLobbyProxyActor) { LobbyProxyActor = InLobbyProxyActor; }

	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintCosmetic)
	void OpenLobby() { OnOpenLobby.Broadcast(); }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintCosmetic)
	void CloseLobby() { OnCloseLobby.Broadcast(); }
	
	UPROPERTY(Category = "Lobby", BlueprintAssignable)
	FDefaultEventSignature OnOpenLobby;
	
	UPROPERTY(Category = "Lobby", BlueprintAssignable)
	FDefaultEventSignature OnCloseLobby;

	UPROPERTY(Category = "Lobby", BlueprintAssignable, BlueprintCallable)
	FDefaultEventSignature OnLobbyProxyActorDataChanged;

	void SpawnLobbyProxyActor();
	void DestroyLobbyProxyActor();
protected:

	UPROPERTY(Transient)
	TObjectPtr<class AIDGameModeLobbyProxy> LobbyProxyActor;
//~ End Lobby

//~ Begin Settings
public:

	UFUNCTION(Category = "Settings", BlueprintCallable)
	const FIDSessionSettings& GetSessionSettings() const { return SessionSettings; }
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	void ResetSessionSettings();
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly, meta = (AutoCreateRefTerm = "InSessionSettings"))
	void SetSessionSettings(const FIDSessionSettings& InSessionSettings);

	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	void AutoSetGameSettings(const bool bInSetGameModeData = true, const bool bInSetMapData = true, const bool bInSetSaveGameSlot = true);
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	void LoadSessionSettings();
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	bool RequestCreateLobbyFromCurrentSettings(APlayerController* InPlayerController, bool bCheckAssets = false);
	
	UFUNCTION(Category = "Settings", BlueprintCallable, BlueprintAuthorityOnly)
	bool RequestStartGameFromLobby(bool bCheckAssets = true);
	
protected:
	virtual void HandleGameModeDataAssetChanged() override; // AIDGameState_Base

	UPROPERTY()
	FIDSessionSettings SessionSettings;
//~ End Settings

//~ Begin Addons
public:

	UFUNCTION(Category = "Addons", BlueprintCallable)
	EAddonsReloadState GetAddonsReloadState() const { return AddonsReloadState; }

	UFUNCTION(Category = "Addons", BlueprintCallable)
	void ReloadAddons();

	UFUNCTION(Category = "Addons", BlueprintImplementableEvent, meta = (DisplayName = "ReloadAddons"))
	void K2_ReloadAddons();

	UFUNCTION(Category = "Addons", BlueprintCallable)
	void HandleReloadAddonsFinish(const bool bInSuccess);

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
	FAddonsReloadStateSignature OnAddonsReloadStateChanged;

protected:
	void OnPrimaryAssetTypeLoadFinish(FPrimaryAssetType InPrimaryAssetType);

	UPROPERTY()
	EAddonsReloadState AddonsReloadState;
//~ End Addons
};
