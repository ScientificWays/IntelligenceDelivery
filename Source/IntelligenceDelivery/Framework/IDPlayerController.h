// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Interact.h"

#include "Framework/Types_Delegates.h"

#include "Interfaces/TeamInterface.h"

#include "Perception/AIPerceptionListenerInterface.h"

#include "IDPlayerController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FFlashSignature, float, InDuration);

UENUM(BlueprintType)
enum class EDirectionEventType : uint8
{
	TakeDamage,
	BlockDamage,
	EvadeDamage,
	TakeShove,
	BlockShove,
	EvadeShove,
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDirectionEventSignature, EDirectionEventType, InType, float, InMagnitude, const float&, InDirectionYaw);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDPlayerController : public APlayerController, public ITeamInterface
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
	virtual void NotifyLoadedWorld(FName InWorldPackageName, bool bInFinalDest) override; // APlayerController
//~ End Initialize

//~ Begin Travel
protected:
	virtual void PreClientTravel(const FString& InPendingURL, ETravelType InTravelType, bool bInIsSeamlessTravel) override; // APlayerController
	virtual void ClientTravelInternal_Implementation(const FString& InURL, ETravelType InTravelType, bool bInSeamless, FGuid InMapPackageGuid) override; // APlayerController
//~ End Travel

//~ Begin Player
public:

	UFUNCTION(Category = "Player", BlueprintCallable)
	class UIDLocalPlayer* GetIDLocalPlayer() const { return IDLocalPlayer; }

protected:
	virtual void ReceivedPlayer() override; // APlayerController

	UPROPERTY(Transient)
	TObjectPtr<class UIDLocalPlayer> IDLocalPlayer;

	virtual void OnRep_PlayerState() override; // AController
//~ End Player

//~ Begin View
public:

	UFUNCTION(Category = "View", BlueprintCallable)
	bool IsInDefaultCameraMode() const;

	UFUNCTION(Category = "View", BlueprintCallable)
	bool IsInSpectatingThirdPersonCameraMode() const;

	UFUNCTION(Category = "View", BlueprintCallable)
	bool IsInSpectatingFreeCameraMode() const;

protected:
	virtual void ClientSetViewTarget_Implementation(AActor* InViewTarget, FViewTargetTransitionParams InParams) override; // APlayerController
	virtual void ClientSetCameraMode_Implementation(FName InMode) override; // APlayerController
	virtual void SetCameraMode(FName InMode); // APlayerController
//~ End View

//~ Begin Pawn
public:
	virtual void SetControlRotation(const FRotator& InRotation) override; // AController

	UFUNCTION(Category = "Pawn", BlueprintCallable, Client, UnReliable, WithValidation)
	void Client_SetControlRotation(const FRotator& InRotation);

protected:
	virtual void OnPossess(APawn* InPawn) override; // AController
	virtual void OnUnPossess() override; // AController
	virtual void SetPawn(APawn* InPawn) override; // AController
	virtual void PawnPendingDestroy(APawn* InPawn) override; // AController
	virtual void BeginPlayingState() override; // AController
	virtual void EndPlayingState() override; // AController
	virtual void PawnLeavingGame() override; // APlayerController
	virtual void OnRep_Pawn() override; // AController
//~ End Pawn

//~ Begin Spectating
public:

	//UFUNCTION(Category = "Spectating", BlueprintCallable)
	//ESpectatingMode GetSpectatingMode() const { return SpectatingMode; }

	//UFUNCTION(Category = "Spectating", Server, UnReliable, BlueprintCallable)
	//void Server_SetSpectatingMode(ESpectatingMode InMode);
	
	//UFUNCTION(Category = "Spectating", Client, Reliable, BlueprintCallable)
	//void Client_SetSpectatingMode(ESpectatingMode InMode);

	UFUNCTION(Category = "Spectating", BlueprintCallable, BlueprintCosmetic)
	void TogglePersonSpectatingMode();

	UFUNCTION(Category = "Spectating", BlueprintCallable, BlueprintCosmetic)
	void ToggleFreeSpectatingMode();

	UFUNCTION(Category = "Spectating", BlueprintCallable, BlueprintCosmetic)
	void SpectateNextTarget();

	UFUNCTION(Category = "Spectating", BlueprintCallable, BlueprintCosmetic)
	void SpectatePreviousTarget();

	/**
	 *	Gets next spectating player's pawn, considering switch direction.
	 *	Will return nullptr if no valid pawn found.
	 *	@param	InSwitchDirection		If positive, will try to find next player, if negative - previous
	 *	@return	Viewable pawn, or nullptr if not found
	 */
	UFUNCTION(Category = "Spectating", BlueprintCallable, BlueprintCosmetic)
	APawn* GetNextSpectatingPlayerPawn(int32 InSwitchDirection);

protected:
	virtual void ViewAPlayer(int32 InSwitchDirection) override; // APlayerController
	virtual void BeginSpectatingState() override; // APlayerController
	virtual void EndSpectatingState() override; // APlayerController

	//UPROPERTY(Category = "Spectating", EditDefaultsOnly, meta = (DisplayName = "Initial SpectatingMode"))
	//ESpectatingMode SpectatingMode;
//~ End Spectating
	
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
	void UpdateWidgetSetAsGameSet(); // Should be called only when player state and game state are valid

	void TryUpdateHUDWidgetVisibility();
protected:

	UPROPERTY(ReplicatedUsing = "OnRep_HUDWidgetVisible")
	bool bHUDWidgetVisible;
	
	UPROPERTY()
	bool bHUDWidgetHiddenFromCinematicMode;

	UFUNCTION()
	virtual void OnRep_HUDWidgetVisible();

public:

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (AutoCreateRefTerm = "InHintText"))
	void ShowHint(const FText& InHintText, UTexture2D* InOverrideImage, USoundBase* InOverrideSound);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void OpenMenuWidget();
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void CloseMenuWidget();
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void OpenGameInfo();

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void CloseGameExtraWidget();

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void OpenChangeTeam();
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void AddCursorShowWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void RemoveCursorShowWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void AddGameCommonInputBlockWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void RemoveGameCommonInputBlockWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void AddCharacterInputBlockWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void RemoveCharacterInputBlockWidget(UUserWidget* InWidget);

protected:
	void OnCursorShowWidgetNumUpdate();

	UPROPERTY(Category = "Widgets", Transient, BlueprintReadOnly)
	TSet<TObjectPtr<UUserWidget>> CursorShowWidgetSet;
	
	UPROPERTY(Category = "Widgets", Transient, BlueprintReadOnly)
	TSet<TObjectPtr<UUserWidget>> GameCommonInputBlockWidgetSet;
	
	UPROPERTY(Category = "Widgets", Transient, BlueprintReadOnly)
	TSet<TObjectPtr<UUserWidget>> CharacterInputBlockWidgetSet;
//~ End Widgets

//~ Begin Input
public:
	virtual void AddPitchInput(float InValue) override; // APlayerController
protected:
	virtual void SetupInputComponent() override; // APlayerController
	virtual void UpdateStateInputComponents() override; // APlayerController
	void UpdateSpectatorInputContext();
	void UpdateGameCommonInputContext();
	void UpdateCharacterInputContext();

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

	UPROPERTY(Category = "Input | Spectating", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputMappingContext> SpectatorInputContext;

	UPROPERTY(Category = "Input | Spectating", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> SpectatingTogglePersonModeAction;

	UPROPERTY(Category = "Input | Spectating", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> SpectatingToggleFreeModeAction;

	UPROPERTY(Category = "Input | Spectating", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> SpectateNextTargetAction;

	UPROPERTY(Category = "Input | Spectating", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> SpectatePreviousTargetAction;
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

//~ Begin Restart
protected:
	bool CanRestartPlayer() override;
//~ End Restart

//~ Begin Team
public:
	virtual const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface
	virtual void SetTeamIdentity(const FTeamIdentity& InTeamIdentity) override; // ITeamInderface
	
	UFUNCTION(Category = "Team", BlueprintCallable)
	bool TryJoinTeam_Request(const FTeamIdentity& InNewTeamIdentity);
	
	UPROPERTY(Category = "Team", BlueprintAssignable)
	FTrySignature OnTryJoinTeam;

protected:
	
	UFUNCTION(Server, UnReliable)
	void Server_TryJoinTeam(const FTeamIdentity& InNewTeamIdentity);
//~ End Team
	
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
	bool TrySelectClass_Request(int32 InIndex);
	
	UPROPERTY(Category = "ClassSelect", BlueprintAssignable)
	FTrySignature OnTrySelectClass;
	
	UPROPERTY(Category = "ClassSelect", BlueprintAssignable)
	FDefaultEventSignature OnClassSelectArrayChanged;

protected:
	
	UFUNCTION(Server, UnReliable)
	void Server_TrySelectClass(int32 InClassArrayIndex);
	
	UPROPERTY(ReplicatedUsing = "OnRep_ClassSelectArray", Transient)
	TArray<FName> ClassSelectArray;

	UPROPERTY(Transient)
	TSubclassOf<class APlayerCharacter> SelectedCharacterClass_RespawnOverride;

	UFUNCTION()
	virtual void OnRep_ClassSelectArray();
//~ End ClassSelect

//~ Begin Flash
public:
	
	UFUNCTION(Category = "Flash", Client, UnReliable, BlueprintCallable)
	void Client_ApplyFlash(float InDuration);
	
	UPROPERTY(Category = "Flash", BlueprintAssignable)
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

//~ Begin DirectionEvent
public:

	UFUNCTION(Client, UnReliable)
	void Client_NotifyDirectionEvent(EDirectionEventType InType, float InMagnitude, float InDirectionYaw);
	
	UPROPERTY(Category = "DirectionEvent", BlueprintAssignable)
	FDirectionEventSignature OnDirectionEvent;
//~ End DirectionEvent

//~ Begin Cached
public:

	UPROPERTY(Category = "Cached", Transient, VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UAISenseConfig_Sight> SightConfig;
	
	UPROPERTY(Category = "Cached", Transient, BlueprintReadOnly)
	TObjectPtr<class APlayerCharacter> PlayerCharacter;
//~ End Cached
};
