// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/DelegateTypes.h"
#include "Framework/FrameworkTypes.h"

#include "IDGameState_Menu.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAssetTypeLoadStartSignature, const FPrimaryAssetType&, InPrimaryAssetType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAssetTypeLoadFinishSignature, const FPrimaryAssetType&, InPrimaryAssetType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAddonsLoadFinishSignature, const bool, bSuccess);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDGameState_Menu : public AGameStateBase
{
	GENERATED_BODY()

public:

	AIDGameState_Menu();
	
//~ Begin Initialize
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	void PostInitializeComponents() override; // AActor
	void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Lobby
public:
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	bool IsInLobby() const { return CurrentLobbyType != ELobbyType::None; }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	bool IsInSingleplayerLobby() const { return CurrentLobbyType == ELobbyType::SingleplayerNew; }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	bool IsInMultiplayerLobby() const { return CurrentLobbyType == ELobbyType::MultiplayerNew; }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	bool IsInFindSessions() const { return CurrentLobbyType == ELobbyType::MultiplayerFind; }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	ELobbyType GetCurrentLobbyType() const { return CurrentLobbyType; }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	bool LobbyGameModeHasTeamData(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (GetByRef))
	const FLobbySettings& GetLobbySettings() const { return LobbySettings; }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (GetByRef))
	const TArray<FLobbyTeamSlotData>& GetLobbyTeamSlotDataArray() const { return LobbyTeamSlotDataArray; }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (GetByRef))
	TArray<FLobbyTeamSlotData>& GetLobbyTeamSlotDataArrayEditable() { return LobbyTeamSlotDataArray; }
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (GetByRef, AutoCreateRefTerm = "InTeamName"))
	const FLobbyTeamData& GetLobbyTeamData(const FName& InTeamName) const;

	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (GetByRef, AutoCreateRefTerm = "InTeamName"))
	const FLobbyTeamSlotData& GetLobbyTeamSlotData(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	FLobbyTeamSlotData& GetLobbyTeamSlotDataEditable(const FName& InTeamName);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void GetLobbyTeamUniqueSlotClassArray(const FName& InTeamName, TArray<TSubclassOf<class APlayableCharacter>>& OutArray);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void GetLobbyTeamFreeUniqueSlotClassArray(const FName& InTeamName, TArray<TSubclassOf<class APlayableCharacter>>& OutArray);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	int32 GetLobbyTeamFreeUniqueSlotIndex(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	int32 GetLobbyTeamFreeCommonSlotIndex(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	FLobbySlot& GetLobbyTeamFreeCommonSlotEditable(const FName& InTeamName);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	FLobbySlot& GetLobbyPlayerCommonSlotEditable(AIDPlayerState* InIDPlayerState);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	void GetTeamNonePlayerArray(TArray<class AIDPlayerState*>& OutArray);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	bool IsTeamJoinable(const FTeamIdentity& InTeamIdentity) const;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintAuthorityOnly)
	void SetSelectedGameMode(class UGameModeDataAsset* InGameModeDataAsset);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintAuthorityOnly)
	void SetSelectedMap(class UMapDataAsset* InMapDataAsset);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintAuthorityOnly)
	void SetSelectedConfig(class UConfigDataAsset* InConfigDataAsset);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintAuthorityOnly)
	void OpenLobby(ELobbyType InType);
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintAuthorityOnly)
	void CloseLobby();
	
	UFUNCTION(Category = "Lobby", BlueprintCallable)
	void SaveLobbySettings();
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintAuthorityOnly)
	void LoadLobbySettings();

	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintAuthorityOnly)
	void AutoFillLobbyTeamUniqueSlotClassData();
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintAuthorityOnly)
	void StartGameFromLobby();
	
	UPROPERTY(Category = "Lobby", BlueprintAssignable)
	FDefaultEventSignature OnLobbySettingsChanged;
	
	UPROPERTY(Category = "Lobby", BlueprintAssignable)
	FDefaultEventSignature OnLobbyTeamSlotDataArrayChanged;
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintAuthorityOnly)
	void CloseLobbyOptionList();
	
	UPROPERTY(Category = "Lobby", BlueprintAssignable)
	FDefaultEventSignature OnCloseLobbyOptionList;
	
protected:
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, BlueprintAuthorityOnly)
	void UpdateTeamData();
	
	UPROPERTY(ReplicatedUsing = "OnRep_CurrentLobbyType")
	ELobbyType CurrentLobbyType;

	UPROPERTY(ReplicatedUsing = "OnRep_LobbySettings")
	FLobbySettings LobbySettings;

	UPROPERTY(ReplicatedUsing = "OnRep_LobbyTeamSlotDataArray")
	TArray<FLobbyTeamSlotData> LobbyTeamSlotDataArray;
	
	UFUNCTION()
	virtual void OnRep_CurrentLobbyType();

	UFUNCTION()
	virtual void OnRep_LobbySettings();

	UFUNCTION()
	virtual void OnRep_LobbyTeamSlotDataArray();
//~ End Lobby

//~ Begin Addons
public:

	UFUNCTION(Category = "Addons", BlueprintCallable)
	void ReloadAddons();

	UFUNCTION(Category = "Addons", BlueprintImplementableEvent, meta = (DisplayName = "ReloadAddons"))
	void K2_ReloadAddons();

	UFUNCTION(Category = "Addons", BlueprintCallable)
	void ReloadAddonsFinish(const bool bSuccess);
	
	UFUNCTION(Category = "Addons", BlueprintCallable, meta = (AutoCreateRefTerm = "InPrimaryAssetType"))
	void StartPrimaryAssetLoad(const FPrimaryAssetType& InPrimaryAssetType);
	
	UFUNCTION(Category = "Addons", BlueprintImplementableEvent, meta = (AutoCreateRefTerm = "InPrimaryAssetType", DisplayName = "OnAssetTypeLoadStart"))
	void K2_OnAssetTypeLoadStart(const FPrimaryAssetType& InPrimaryAssetType);
	
	UFUNCTION(Category = "Addons", BlueprintImplementableEvent, meta = (AutoCreateRefTerm = "InPrimaryAssetType", DisplayName = "OnAssetTypeLoadFinish"))
	void K2_OnAssetTypeLoadFinish(const FPrimaryAssetType& InPrimaryAssetType);
	
	UPROPERTY(Category = "Addons", BlueprintAssignable)
	FAssetTypeLoadStartSignature OnAssetTypeLoadStartDelegate;
	
	UPROPERTY(Category = "Addons", BlueprintAssignable)
	FAssetTypeLoadFinishSignature OnAssetTypeLoadFinishDelegate;
	
	UPROPERTY(Category = "Addons", BlueprintAssignable)
	FAddonsLoadFinishSignature OnAddonsLoadFinishDelegate;

protected:
	void OnPrimaryAssetLoadFinish(const FPrimaryAssetType& InPrimaryAssetType);
//~ End Addons

//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class UIDGameInstance> IDGameInstance;
//~ End Cached
};
