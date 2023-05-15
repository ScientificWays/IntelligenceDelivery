// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

#include "Interfaces/TeamInterface.h"
#include "Interfaces/InteractInterface.h" // Included for struct FInteractData
#include "Interfaces/ControllerInterface.h"

#include "IDPlayerController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTryJoinTeamSignature, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFlashSignature, float, InDuration);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerCharacterChangedSignature, class APlayableCharacter*, InNewPlayerCharacter);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInventoryWidgetChangedSignature, int32, InSpecificSlotIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTeamHUDInfoChangedSignature, class AIDPlayerState*, InTargetPlayerState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractDataChangedSignature, const FInteractData&, InInteractData);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDPlayerController : public APlayerController, public IControllerInterface, public ITeamInterface
{
	GENERATED_BODY()

public:

	AIDPlayerController();

//~ Begin Initialize
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Player
public:
	UFUNCTION(Category = Player, BlueprintCallable)
	class UIDLocalPlayer* GetIDLocalPlayer() const { return IDLocalPlayer; }
protected:
	virtual void SetPlayer(UPlayer* InPlayer); // APlayerController

	UPROPERTY(Transient)
	TObjectPtr<class UIDLocalPlayer> IDLocalPlayer;
//~ End Player

//~ Begin Pawn
public:
	class UIDASC_Character* TryGetCharacterASC() const override; // IControllerInterface
protected:
	void OnPossess(APawn* InPawn) override; // AController
	void OnUnPossess() override; // AController
	void SetPawn(APawn* InPawn) override; // AController
	void BeginInactiveState() override; // AController
	void BeginSpectatingState() override; // APlayerController
	void PawnLeavingGame() override; // APlayerController
	void OnRep_Pawn() override; // AController
//~ End Pawn

//~ Begin Input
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
	
	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputMappingContext> GameCommonInputContext;
	
	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputMappingContext> CharacterInputContext;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> OpenMenuAction;
	
	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> ToggleGameInfoAction;
	
	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> OpenChangeTeamAction;
	
	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> PopUpAcceptAction;
	
	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> PopUpDenyAction;
	
	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> PopUpSkipAction;
	
protected:
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic)
	void OnCursorShowWidgetNumUpdate();
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic)
	void OnGameCommonInputBlockWidgetNumUpdate();
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic)
	void OnCharacterInputBlockWidgetNumUpdate();
	
	UPROPERTY(Category = "Input", Transient, BlueprintReadOnly)
	TSet<UUserWidget*> CursorShowWidgetSet;
	
	UPROPERTY(Category = "Input", Transient, BlueprintReadOnly)
	TSet<UUserWidget*> GameCommonInputBlockWidgetSet;
	
	UPROPERTY(Category = "Input", Transient, BlueprintReadOnly)
	TSet<UUserWidget*> CharacterInputBlockWidgetSet;
//~ End Input

//~ Begin UI
public:
	
	UFUNCTION(Category = "UI", BlueprintCallable)
	bool GetHUDWidgetVisibility() const { return bHUDVisible; }

	UFUNCTION(Category = "UI", BlueprintCallable)
	void SetHUDWidgetVisibility(const bool bVisible);

	void TryUpdateHUDWidgetVisibility();
protected:
	
	UPROPERTY(ReplicatedUsing = "OnRep_HUDVisible")
	bool bHUDVisible;

	UFUNCTION()
	virtual void OnRep_HUDVisible();
//~ End UI

//~ Begin Camera
public:

	UFUNCTION(Category = "Camera", BlueprintCallable)
	class AIDPlayerCameraManager* GetIDPlayerCameraManager() const { return IDPlayerCameraManager; }

protected:
	void SpawnPlayerCameraManager() override; // APlayerController

	UPROPERTY()
	class AIDPlayerCameraManager* IDPlayerCameraManager;
//~ End Camera

//~ Begin Interact
protected:
	void InteractFocusUpdate();

	UPROPERTY(Category = "Interact", BlueprintReadOnly)
	TScriptInterface<IInteractInterface> InteractLocalFocusTarget;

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
	const bool IsEnemy(AController* InController) const override; // ITeamInterface

	UFUNCTION(Category = Team, BlueprintCallable)
	bool TryJoinTeam(const FTeamIdentity& InNewTeamIdentity);
	
	UPROPERTY(Category = Team, BlueprintAssignable)
	FOnTryJoinTeamSignature OnTryJoinTeam;

protected:
	
	UFUNCTION(Server, Unreliable)
	void ServerTryJoinTeam(const FTeamIdentity& InNewTeamIdentity);
//~ End Team
	
//~ Begin Events
public:

	UPROPERTY(Category = "Events", BlueprintAssignable)
	FOnPlayerCharacterChangedSignature OnPlayerCharacterChanged;

	UPROPERTY(Category = "Events", BlueprintAssignable)
	FOnInventoryWidgetChangedSignature OnInventoryWidgetChanged;

	UPROPERTY(Category = "Events", BlueprintAssignable)
	FOnTeamHUDInfoChangedSignature OnTeamHUDInfoChanged;

	UPROPERTY(Category = "Events", BlueprintAssignable)
	FOnInteractDataChangedSignature OnInteractDataChanged;
//~ End Events
	
//~ Begin AI
public:
	UIDAIPerceptionComponent* GetIDPerceptionComponent() const override { return IDAIPerceptionComponent; } // IControllerInterface
protected:

	UPROPERTY(Category = "AI", VisibleAnywhere, BlueprintReadOnly)
	class UIDAIPerceptionComponent* IDAIPerceptionComponent;
//~ End AI

//~ Begin Cached
public:

	UPROPERTY(Category = "Cached", Transient, VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UAISenseConfig_Sight> SightConfig;
	
	//UPROPERTY(Category = "Cached", Transient, BlueprintReadOnly)
	//class UIDGameInstance* IDGameInstance;
	
	UPROPERTY(Category = "Cached", Transient, BlueprintReadOnly)
	TObjectPtr<class APlayableCharacter> PlayerCharacter;
//~ End Cached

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
	TSubclassOf<class APlayableCharacter> GetSelectedCharacterClass_RespawnOverride() const;
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable)
	void SetSelectedCharacterClass_RespawnOverride(TSubclassOf<class APlayableCharacter> InClass);
	
	UFUNCTION(Exec, Category = "ClassSelect", BlueprintCallable)
	void TryRespawnAsClass(const FName& InClassName);
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable)
	bool TrySelectClass(int32 InIndex);
	
	UPROPERTY(Category = "ClassSelect", BlueprintAssignable)
	FDefaultEventSignature OnClassSelectArrayChanged;

protected:
	
	UFUNCTION(Server, Unreliable)
	void ServerSelectClass(int32 InIndex);

	UPROPERTY(ReplicatedUsing = "OnRep_ClassSelectArray", Transient)
	TArray<FName> ClassSelectArray;

	UPROPERTY(Transient)
	TSubclassOf<class APlayableCharacter> SelectedCharacterClass_RespawnOverride;

	UFUNCTION()
	virtual void OnRep_ClassSelectArray();
//~ End ClassSelect

//~ Begin Flash
public:
	
	UFUNCTION(Category = Flash, Client, Unreliable, BlueprintCallable)
	void ClientApplyFlash(float InDuration);
	
	UPROPERTY(Category = Flash, BlueprintAssignable)
	FOnFlashSignature OnFlash;
//~ End Flash
	
//~ Begin PopUp
protected:

	UFUNCTION(Category = PopUp, BlueprintCallable)
	void PopUpAccept();

	UFUNCTION(Category = PopUp, BlueprintCallable)
	void PopUpDeny();

	UFUNCTION(Category = PopUp, BlueprintCallable)
	void PopUpSkip();
//~ End PopUp
};
