// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Audio/Types_Audio.h"

#include "Framework/Types_Delegates.h"

#include "Gameplay/Types_Interact.h"

#include "Perception/AIPerceptionListenerInterface.h"

#include "Framework/IDPlayerController_Base.h"

#include "IDPlayerController.generated.h"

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

/** Same data structure as FInputModeGameAndUI, but EMouseCaptureMode can be changed. */
struct FInputModeGameAndUI_WithMouseCaptureMode : public FInputModeGameAndUI
{
	FInputModeGameAndUI_WithMouseCaptureMode()
		: FInputModeGameAndUI()
		, MouseCaptureMode(EMouseCaptureMode::CapturePermanently) { MouseLockMode = EMouseLockMode::LockOnCapture; }

	FInputModeGameAndUI_WithMouseCaptureMode& SetMouseCaptureMode(EMouseCaptureMode InMode);

#if UE_ENABLE_DEBUG_DRAWING
	virtual const FString& GetDebugDisplayName() const override; // FInputModeDataBase
#endif	// UE_ENABLE_DEBUG_DRAWING

protected:
	EMouseCaptureMode MouseCaptureMode;
	virtual void ApplyInputMode(FReply& InSlateOperations, UGameViewportClient& InGameViewportClient) const override; // FInputModeDataBase
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FFlashSignature, float, InDuration);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDirectionEventSignature, EDirectionEventType, InType, float, InMagnitude, const float&, InDirectionYaw);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDPlayerController : public AIDPlayerController_Base
{
	GENERATED_BODY()

public:

	AIDPlayerController();

//~ Begin Replication
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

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
	virtual void OnCameraModeOrViewTargetChanged();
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
	virtual void PawnLeavingGame() override; // APlayerController
	virtual void OnRep_Pawn() override; // AController
//~ End Pawn

//~ Begin State
protected:
	virtual void BeginPlayingState() override; // AController
	virtual void EndPlayingState() override; // AController
	virtual void BeginSpectatingState() override; // APlayerController
	virtual void EndSpectatingState() override; // APlayerController
//~ End State

//~ Begin Spectating
public:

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
//~ End Spectating
	
//~ Begin Aim
public:

	UFUNCTION(Category = "Aim", BlueprintCallable)
	void EnableCameraAimModifier(const class UFirearmDataAsset* InFirearmAsset);

	UFUNCTION(Category = "Aim", BlueprintCallable)
	void DisableCameraAimModifier(const class UFirearmDataAsset* InFirearmAsset);
//~ End Aim
	
//~ Begin Widgets
public:
	
	UFUNCTION(Category = "Widgets", BlueprintCallable)
	bool IsHUDWidgetVisible() const;

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void SetHUDWidgetVisibility(const bool bVisible);
	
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

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	bool HasPauseWidget(UUserWidget* InWidget) const { return PauseWidgetSet.Contains(InWidget); }

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void AddPauseWidget(UUserWidget* InWidget);

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void RemovePauseWidget(UUserWidget* InWidget);

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget", KeyWords = "HasMouse, HasCursor"))
	bool HasShowMouseCursorWidget(UUserWidget* InWidget) const { return ShowMouseCursorWidgetSet.Contains(InWidget); }

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget", KeyWords = "AddMouse, AddCursor"))
	void AddShowMouseCursorWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget", KeyWords = "RemoveMouse, RemoveCursor"))
	void RemoveShowMouseCursorWidget(UUserWidget* InWidget);

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	bool HasGameCommonInputBlockWidget(UUserWidget* InWidget) const { return GameCommonInputBlockWidgetSet.Contains(InWidget); }

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void AddGameCommonInputBlockWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void RemoveGameCommonInputBlockWidget(UUserWidget* InWidget);

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	bool HasCharacterInputBlockWidget(UUserWidget* InWidget) const { return CharacterInputBlockWidgetSet.Contains(InWidget); }

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void AddCharacterInputBlockWidget(UUserWidget* InWidget);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic, meta = (DefaultToSelf = "InWidget"))
	void RemoveCharacterInputBlockWidget(UUserWidget* InWidget);

protected:
	void OnPauseWidgetNumUpdate();
	void OnShowMouseCursorWidgetNumUpdate();

	UPROPERTY(Transient)
	TSet<TObjectPtr<UUserWidget>> PauseWidgetSet;

	UPROPERTY(Transient)
	TSet<TObjectPtr<UUserWidget>> ShowMouseCursorWidgetSet;
	
	UPROPERTY(Transient)
	TSet<TObjectPtr<UUserWidget>> GameCommonInputBlockWidgetSet;
	
	UPROPERTY(Transient)
	TSet<TObjectPtr<UUserWidget>> CharacterInputBlockWidgetSet;
//~ End Widgets

//~ Begin Input
public:
	virtual void AddPitchInput(float InValue) override; // APlayerController
protected:
	virtual void SetupInputComponent() override; // APlayerController
	virtual void UpdateStateInputComponents() override; // APlayerController
	void UpdateCharacterInputContext();
	void UpdateGameCommonInputContext();
	void UpdateSpectatorInputContext();

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputMappingContext> CharacterInputContext;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputMappingContext> GameCommonInputContext;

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

	/*UFUNCTION(Category = "Chat", BlueprintCallable)
	void OpenChat();

	UFUNCTION(Category = "Chat", BlueprintCallable)
	void OpenChatTeam();*/
//~ End Chat

//~ Begin DirectionEvent
public:

	UFUNCTION(Client, UnReliable)
	void Client_NotifyDirectionEvent(EDirectionEventType InType, float InMagnitude, float InDirectionYaw);
	
	UPROPERTY(Category = "DirectionEvent", BlueprintAssignable)
	FDirectionEventSignature OnDirectionEvent;
//~ End DirectionEvent

//~ Begin Mood
public:

	void HandleMoodValueChanged(float InOldValue, float InNewValue);
protected:

	UFUNCTION(Category = "Mood", BlueprintImplementableEvent, meta = (DisplayName = "OnMoodValueChanged"))
	void BP_OnMoodValueChanged(float InOldValue, float InNewValue);

	UPROPERTY(Category = "Mood", BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<class UMoodAudioComponent> MoodAudioComponent;

	UPROPERTY(Category = "Mood", BlueprintReadOnly, EditDefaultsOnly)
	TMap<float, FMoodSoundData> MoodSoundDataMap;

	TSortedMap<float, const FMoodSoundData*, FDefaultAllocator, TGreater<float>> SortedMoodSoundDataMap;
//~ End Mood

//~ Begin Cached
public:

	UPROPERTY(Category = "Cached", Transient, VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UAISenseConfig_Sight> SightConfig;
	
	UPROPERTY(Category = "Cached", Transient, BlueprintReadOnly)
	TObjectPtr<class APlayerCharacter> PlayerCharacter;
//~ End Cached
};
