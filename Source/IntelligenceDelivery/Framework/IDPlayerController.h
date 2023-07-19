// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Interact.h"

#include "Framework/Types_Delegates.h"

#include "Interfaces/TeamInterface.h"
#include "Interfaces/ControllerInterface.h"

#include "IDPlayerController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTryJoinTeamSignature, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FFlashSignature, float, InDuration);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDPlayerController : public APlayerController, public IControllerInterface, public ITeamInterface
{
	GENERATED_BODY()

public:

	AIDPlayerController();

//~ Begin Replication
public:
	void NotifyGameStateReplicated();
	void NotifyPlayerStateReplicated();
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Travel
protected:
	virtual void PreClientTravel(const FString& InPendingURL, ETravelType InTravelType, bool bIsSeamlessTravel); // APlayerController
	virtual void ClientTravelInternal_Implementation(const FString& InURL, ETravelType InTravelType, bool bSeamless, FGuid InMapPackageGuid) override; // APlayerController
//~ End Travel

//~ Begin Player
public:
	UFUNCTION(Category = Player, BlueprintCallable)
	class UIDLocalPlayer* GetIDLocalPlayer() const { return IDLocalPlayer; }
protected:
	virtual void ReceivedPlayer() override; // APlayerController

	UPROPERTY(Transient)
	TObjectPtr<class UIDLocalPlayer> IDLocalPlayer;

	virtual void OnRep_PlayerState() override; // AController
//~ End Player

//~ Begin Pawn
public:
	virtual class UIDASC_Character* TryGetCharacterASC() const override; // IControllerInterface
protected:
	virtual void OnPossess(APawn* InPawn) override; // AController
	virtual void OnUnPossess() override; // AController
	virtual void SetPawn(APawn* InPawn) override; // AController
	virtual void PawnPendingDestroy(APawn* InPawn) override; // AController
	virtual void BeginInactiveState() override; // AController
	virtual void BeginSpectatingState() override; // APlayerController
	virtual void PawnLeavingGame() override; // APlayerController
	virtual void OnRep_Pawn() override; // AController
//~ End Pawn
	
//~ Begin Aim
public:

	UFUNCTION(Category = "Aim", BlueprintCallable)
	void EnableCameraAimModifier(const FFirearmData& InFirearmData);

	UFUNCTION(Category = "Aim", BlueprintCallable)
	void DisableCameraAimModifier(const FFirearmData& InFirearmData);
//~ End Aim
	
//~ Begin Widgets
public:
	
	UFUNCTION(Category = "Widgets", BlueprintCallable)
	bool IsHUDWidgetVisible() const;

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void SetHUDWidgetVisibility(const bool bVisible);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void ShowPawnDiedMessage(TSubclassOf<APawn> InDiedPawnClass, TSubclassOf<UDamageType> InLastHitByDamageType, class AIDPlayerState* InDiedPlayerState, APawn* InInstigatorPawn);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void ShowPlayerCharacterIncappedMessage(class APlayerCharacter* InIncappedCharacter, TSubclassOf<UDamageType> InLastHitByDamageType, APawn* InInstigatorPawn);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void ShowPlayerCharacterRevivedMessage(class APlayerCharacter* InRevivedPlayerCharacter, class APlayerCharacter* InInstigatorPlayerCharacter);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void UpdateWidgetSetAsGameSet(); // Should be called only when player state and game state are valid

	void TryUpdateHUDWidgetVisibility();
protected:
	
	UPROPERTY(ReplicatedUsing = "OnRep_HUDWidgetVisible")
	bool bHUDWidgetVisible;
	
	UPROPERTY()
	bool bHUDWidgetHiddenFromCinematicMode;

	UFUNCTION()
	virtual void OnRep_HUDWidgetVisible();
//~ End Widgets

//~ Begin Input
public:
	virtual void AddPitchInput(float InValue) override; // APlayerController
protected:
	void SetupInputComponent() override; // APlayerController
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic)
	void OpenMenuWidget();
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic)
	void CloseMenuWidget();
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic)
	void OpenGameInfo();

	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic)
	void CloseGameExtraWidget();

	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic)
	void OpenChangeTeam();
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void AddCursorShowWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void RemoveCursorShowWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void AddGameCommonInputBlockWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void RemoveGameCommonInputBlockWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void AddCharacterInputBlockWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void RemoveCharacterInputBlockWidget(UUserWidget* InWidget);
	
	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputMappingContext> GameCommonInputContext;
	
	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputMappingContext> CharacterInputContext;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> OpenMenuAction;
	
	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> ToggleGameInfoAction;
	
	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> OpenChangeTeamAction;
	
	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> PopUpAcceptAction;
	
	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> PopUpDenyAction;
	
	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> PopUpSkipAction;
	
	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> OpenChatAction;
	
	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> OpenChatTeamAction;
	
protected:
	void OnCursorShowWidgetNumUpdate();
	void OnGameCommonInputBlockWidgetNumUpdate();
	void OnCharacterInputBlockWidgetNumUpdate();
	
	UPROPERTY(Category = "Input", Transient, BlueprintReadOnly)
	TSet<TObjectPtr<UUserWidget>> CursorShowWidgetSet;
	
	UPROPERTY(Category = "Input", Transient, BlueprintReadOnly)
	TSet<TObjectPtr<UUserWidget>> GameCommonInputBlockWidgetSet;
	
	UPROPERTY(Category = "Input", Transient, BlueprintReadOnly)
	TSet<TObjectPtr<UUserWidget>> CharacterInputBlockWidgetSet;
//~ End Input

//~ Begin Camera
public:

	UFUNCTION(Category = "Camera", BlueprintCallable)
	class AIDPlayerCameraManager* GetIDPlayerCameraManager() const { return IDPlayerCameraManager; }

protected:
	virtual void SpawnPlayerCameraManager() override; // APlayerController
	virtual void ClientSetCinematicMode_Implementation(bool bInCinematicMode, bool bAffectsMovement, bool bAffectsTurning, bool bAffectsHUD) override; // APlayerController

	UPROPERTY(Transient)
	TObjectPtr<class AIDPlayerCameraManager> IDPlayerCameraManager;
//~ End Camera

//~ Begin Interact
protected:
	void InteractFocusUpdate();

	UPROPERTY(Category = "Interact", BlueprintReadOnly)
	TScriptInterface<class IInteractInterface> InteractLocalFocusTarget;

	FTimerHandle InteractFocusUpdateHandle;
//~ End Interact

//~ Begin Info
public:
	bool IsAlive() const override; // IControllerInterface
//~ End Info

//~ Begin Team
public:
	const FTeamIdentity& GetControllerTeamIdentity() const override { return GetTeamIdentity(); } // IControllerInterface
	const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface

	UFUNCTION(Category = "Team", BlueprintCallable)
	bool TryJoinTeam(const FTeamIdentity& InNewTeamIdentity);
	
	UPROPERTY(Category = "Team", BlueprintAssignable)
	FTryJoinTeamSignature OnTryJoinTeam;

protected:
	
	UFUNCTION(Server, UnReliable)
	void Server_TryJoinTeam(const FTeamIdentity& InNewTeamIdentity);
//~ End Team
	
//~ Begin Character
public:

	//UPROPERTY(Category = "Character", BlueprintAssignable)
	//FDefaultEventSignature OnCharacterChanged;
//~ End Character
	
//~ Begin AI
public:
	UIDAIPerceptionComponent* GetIDPerceptionComponent() const override { return IDAIPerceptionComponent; } // IControllerInterface
protected:

	UPROPERTY(Category = "AI", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UIDAIPerceptionComponent> IDAIPerceptionComponent;
//~ End AI

//~ Begin Restart
protected:
	bool CanRestartPlayer() override;
//~ End Restart

//~ Begin ClassSelect
public:
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable)
	const TArray<FName>& GetClassSelectArray() const;
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable)
	void SetClassSelectArray(const TArray<FName>& InArray);
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable)
	void ResetClassSelectArray();
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable)
	TSubclassOf<class APlayerCharacter> GetSelectedCharacterClass_RespawnOverride() const;
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable)
	void SetSelectedCharacterClass_RespawnOverride(TSubclassOf<class APlayerCharacter> InClass);
	
	UFUNCTION(Exec, Category = "ClassSelect", BlueprintCallable)
	void TryRespawnAsClass(const FName& InClassName);
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable)
	bool TrySelectClass(int32 InIndex);
	
	UPROPERTY(Category = "ClassSelect", BlueprintAssignable)
	FDefaultEventSignature OnClassSelectArrayChanged;

protected:
	
	UFUNCTION(Server, UnReliable)
	void Server_SelectClass(int32 InIndex);

	UPROPERTY(ReplicatedUsing = "OnRep_ClassSelectArray", Transient)
	TArray<FName> ClassSelectArray;

	UPROPERTY(Transient)
	TSubclassOf<class APlayerCharacter> SelectedCharacterClass_RespawnOverride;

	UFUNCTION()
	virtual void OnRep_ClassSelectArray();
//~ End ClassSelect

//~ Begin Flash
public:
	
	UFUNCTION(Category = Flash, Client, UnReliable, BlueprintCallable)
	void ClientApplyFlash(float InDuration);
	
	UPROPERTY(Category = Flash, BlueprintAssignable)
	FFlashSignature OnFlash;
//~ End Flash
	
//~ Begin PopUp
public:

	UFUNCTION(Category = "PopUp", BlueprintCallable)
	void PopUpAccept();

	UFUNCTION(Category = "PopUp", BlueprintCallable)
	void PopUpDeny();

	UFUNCTION(Category = "PopUp", BlueprintCallable)
	void PopUpSkip();
//~ End PopUp

//~ Begin Chat
public:

	UFUNCTION(Category = "Chat", BlueprintCallable)
	void OpenChat();

	UFUNCTION(Category = "Chat", BlueprintCallable)
	void OpenChatTeam();
//~ End Chat

//~ Begin Cached
public:

	UPROPERTY(Category = "Cached", Transient, VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UAISenseConfig_Sight> SightConfig;
	
	UPROPERTY(Category = "Cached", Transient, BlueprintReadOnly)
	TObjectPtr<class APlayerCharacter> PlayerCharacter;
//~ End Cached
};
