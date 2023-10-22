// Scientific Ways

#include "Framework/IDPlayerController.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDCheatManager.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/PlayerCharacter.h"

#include "Camera/IDPlayerCameraManager.h"

#include "Interfaces/InteractInterface.h"

#include "Mapping/MapPointSpawn.h"

#include "Widgets/IDWidget_HUD.h"
#include "Widgets/IDWidget_Game.h"
#include "Widgets/IDWidget_Menu.h"
#include "Widgets/IDWidgetSubsystem.h"

AIDPlayerController::AIDPlayerController()
{
	//bAttachToPawn = true;

	CheatClass = UIDCheatManager::StaticClass();
	PlayerCameraManagerClass = AIDPlayerCameraManager::StaticClass();

	bHUDWidgetVisible = true;
	//SpectatingMode = ESpectatingMode::ThirdPerson;
}

//~ Begin Replication
void AIDPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

//~ Begin Widgets
	DOREPLIFETIME(ThisClass, bHUDWidgetVisible);
//~ End Widgets

//~ Begin ClassSelect
	DOREPLIFETIME(ThisClass, ClassSelectArray);
//~ End ClassSelect
}

void AIDPlayerController::NotifyGameStateReplicated()
{
	if (PlayerState) // Game state and player state are valid
	{
		UpdateWidgetSetAsGameSet();
	}
}

void AIDPlayerController::NotifyPlayerStateReplicated()
{
	if (GetWorld() && GetWorld()->GetGameState()) // Game state and player state are valid
	{
		UpdateWidgetSetAsGameSet();
	}
}
//~ End Replication

//~ Begin Initialize
void AIDPlayerController::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
}

void AIDPlayerController::BeginPlay() // AActor
{
	AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);

	if (IsLocalController())
	{
		IDGameState->AddLocalPlayerController(this);
		
		FTimerManager& TimerManager = GetWorldTimerManager();
		TimerManager.SetTimer(InteractFocusUpdateHandle, this, &AIDPlayerController::InteractFocusUpdate, 0.228f, true);

		OnCursorShowWidgetNumUpdate();
		UpdateSpectatorInputContext();
		UpdateGameCommonInputContext();
		UpdateCharacterInputContext();

		if (IsInState(NAME_Spectating))
		{
			ServerCamera(AIDPlayerCameraManager::NAME_SpectatingThirdPerson);
		}
	}
	Super::BeginPlay();
}

void AIDPlayerController::NotifyLoadedWorld(FName InWorldPackageName, bool bInFinalDest) // APlayerController
{
	Super::NotifyLoadedWorld(InWorldPackageName, bInFinalDest);


}
//~ End Initialize

//~ Begin Travel
void AIDPlayerController::PreClientTravel(const FString& InPendingURL, ETravelType InTravelType, bool bInIsSeamlessTravel) // APlayerController
{
	Super::PreClientTravel(InPendingURL, InTravelType, bInIsSeamlessTravel);


}

void AIDPlayerController::ClientTravelInternal_Implementation(const FString& InURL, ETravelType InTravelType, bool bInSeamless, FGuid InMapPackageGuid) // APlayerController
{
	UE_LOG(LogServer, Verbose, TEXT("%s AIDPlayerController::ClientTravelInternal_Implementation(InURL = %s, InTravelType = %i, bInSeamless = %b, InMapPackageGuid = %s)"), *GetName(), *InURL, static_cast<int32>(InTravelType), bInSeamless, *InMapPackageGuid.ToString());
	Super::ClientTravelInternal_Implementation(InURL, InTravelType, bInSeamless, InMapPackageGuid);
}
//~ End Travel

//~ Begin Player
void AIDPlayerController::ReceivedPlayer() // APlayerController
{
	Super::ReceivedPlayer();

	// Initialization only for local players
	if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player))
	{
		IDLocalPlayer = Cast<UIDLocalPlayer>(LocalPlayer);
		check(IDLocalPlayer);

		IDLocalPlayer->LoadInputSettings();
		//IDLocalPlayer->ApplyInputSettings();
	}
}

void AIDPlayerController::OnRep_PlayerState() // AController
{
	Super::OnRep_PlayerState();
	NotifyPlayerStateReplicated();
}
//~ End Player

//~ Begin View
bool AIDPlayerController::IsInDefaultCameraMode() const
{
	return PlayerCameraManager && PlayerCameraManager->CameraStyle == AIDPlayerCameraManager::NAME_Default;
}

bool AIDPlayerController::IsInSpectatingThirdPersonCameraMode() const
{
	return PlayerCameraManager && PlayerCameraManager->CameraStyle == AIDPlayerCameraManager::NAME_SpectatingThirdPerson;
}

bool AIDPlayerController::IsInSpectatingFreeCameraMode() const
{
	return PlayerCameraManager && PlayerCameraManager->CameraStyle == AIDPlayerCameraManager::NAME_SpectatingFree;
}

void AIDPlayerController::ClientSetViewTarget_Implementation(AActor* InViewTarget, FViewTargetTransitionParams InParams) // APlayerController
{
	if (InViewTarget && IsInSpectatingFreeCameraMode())
	{
		check(GetSpectatorPawn());
		FVector ViewTargetLocation;
		FRotator ViewTargetRotation;
		InViewTarget->GetActorEyesViewPoint(ViewTargetLocation, ViewTargetRotation);
		GetSpectatorPawn()->TeleportTo(ViewTargetLocation, ViewTargetRotation, false, true);
	}
	else
	{
		Super::ClientSetViewTarget_Implementation(InViewTarget, InParams);
	}
}

void AIDPlayerController::ClientSetCameraMode_Implementation(FName InMode) // APlayerController
{
	Super::ClientSetCameraMode_Implementation(InMode);

	if (PlayerCameraManager)
	{
		if (IsInSpectatingFreeCameraMode())
		{
			if (AActor* ViewTarget = GetViewTarget())
			{
				check(GetSpectatorPawn());
				FVector ViewTargetLocation;
				FRotator ViewTargetRotation;
				ViewTarget->GetActorEyesViewPoint(ViewTargetLocation, ViewTargetRotation);
				GetSpectatorPawn()->TeleportTo(ViewTargetLocation, ViewTargetRotation, false, true);
			}
		}
		if (APlayerCharacter* ViewPlayerCharacter = Cast<APlayerCharacter>(GetViewTarget()))
		{
			ViewPlayerCharacter->HandleThirdPersonViewChanged(true);
		}
	}
}

void AIDPlayerController::SetCameraMode(FName InMode) // APlayerController
{
	if (PlayerCameraManager)
	{
		PlayerCameraManager->CameraStyle = InMode;

		if (!IsInSpectatingFreeCameraMode())
		{
			if (AActor* ViewTarget = GetViewTarget())
			{
				ClientSetViewTarget(ViewTarget);
			}
			else
			{
				ViewAPlayer(1);
			}
		}
		if (!IsLocalController())
		{
			ClientSetCameraMode(InMode);
		}
	}
}
//~ End View

//~ Begin Pawn
void AIDPlayerController::SetControlRotation(const FRotator& InRotation) // AController
{
	Super::SetControlRotation(InRotation);
}

bool AIDPlayerController::Client_SetControlRotation_Validate(const FRotator& InRotation)
{
	return !ControlRotation.Equals(InRotation, 1e-3f);
}

void AIDPlayerController::Client_SetControlRotation_Implementation(const FRotator& InRotation)
{
	check(IsLocalController());
	SetControlRotation(InRotation);
}

void AIDPlayerController::OnPossess(APawn* InPawn) // AController
{
	if (InPawn == GetPawn())
	{
		UE_LOG(LogServer, Log, TEXT("%s AIDPlayerController::OnPossess() Trying to possess pawn %s twice! Ignoring."), *GetName(), *InPawn->GetName());
		return;
	}
	Super::OnPossess(InPawn);
	ResetClassSelectArray();
}

void AIDPlayerController::OnUnPossess() // AController
{
	APawn* UnPossessedPawn = GetPawn();
	Super::OnUnPossess();

	if (UnPossessedPawn != nullptr)
	{
		if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
		{
			if (IDGameMode->K2_ShouldDestroyUnPossessedPawn(this, UnPossessedPawn))
			{
				UE_LOG(LogServer, Log, TEXT("%s AIDPlayerController::OnUnPossess() IDGameMode->K2_ShouldDestroyUnPossessedPawn() == true, destroying pawn %s."), *GetName(), *UnPossessedPawn->GetName());
				UnPossessedPawn->Destroy();
			}
		}
	}
}

void AIDPlayerController::SetPawn(APawn* InPawn) // AController
{
	PlayerCharacter = Cast<APlayerCharacter>(InPawn);
	Super::SetPawn(InPawn);

	if (PlayerCharacter)
	{
		PlayerCharacter->HandleStateFullUpdate();
	}
}

void AIDPlayerController::PawnPendingDestroy(APawn* InPawn) // AController
{
	Super::PawnPendingDestroy(InPawn);

	//if (IsLocalController())
	{
		//ChangeState(NAME_Spectating);
		//ClientGotoState(NAME_Spectating);
	}
}

void AIDPlayerController::BeginPlayingState() // AController
{
	Super::BeginPlayingState();

	if (IsLocalController())
	{
		ServerCamera(AIDPlayerCameraManager::NAME_Default);
	}
}

void AIDPlayerController::EndPlayingState() // AController
{
	Super::EndPlayingState();

	
}

void AIDPlayerController::PawnLeavingGame() // APlayerController
{
	check(HasAuthority());
	check(PlayerCharacter);

	if (GetTeamIdentity() == FTeamIdentity::Spectators)
	{
		UE_LOG(LogServer, Verbose, TEXT("%s PawnLeavingGame() Spectator %s leaves the game"), *GetName(), *PlayerState->GetPlayerName());
		Super::PawnLeavingGame();
	}
	else
	{
		UE_LOG(LogServer, Verbose, TEXT("%s PawnLeavingGame() Non-spectator %s leaves the game"), *GetName(), *PlayerState->GetPlayerName());
	}
}

void AIDPlayerController::OnRep_Pawn() // AController
{
	Super::OnRep_Pawn();

	if (PlayerCharacter)
	{
		SetControlRotation(PlayerCharacter->GetActorRotation());
		PlayerCharacter->NotifyControllerChanged();
	}
}
//~ End Pawn

//~ Begin Spectating
void AIDPlayerController::TogglePersonSpectatingMode()
{
	if (PlayerCameraManager == nullptr)
	{
		return;
	}
	if (PlayerCameraManager->CameraStyle == AIDPlayerCameraManager::NAME_Default)
	{
		ServerCamera(AIDPlayerCameraManager::NAME_SpectatingThirdPerson);
	}
	else
	{
		ServerCamera(AIDPlayerCameraManager::NAME_Default);
	}
}

void AIDPlayerController::ToggleFreeSpectatingMode()
{
	if (PlayerCameraManager == nullptr)
	{
		return;
	}
	if (IsInSpectatingFreeCameraMode())
	{
		ServerCamera(AIDPlayerCameraManager::NAME_SpectatingThirdPerson);
	}
	else
	{
		ServerCamera(AIDPlayerCameraManager::NAME_SpectatingFree);
	}
}

void AIDPlayerController::SpectateNextTarget()
{
	ServerViewNextPlayer();
}

void AIDPlayerController::SpectatePreviousTarget()
{
	ServerViewPrevPlayer();
}

APawn* AIDPlayerController::GetNextSpectatingPlayerPawn(int32 InSwitchDirection)
{
	APlayerState* NextPlayer = GetNextViewablePlayer(InSwitchDirection);
	return NextPlayer == PlayerState ? nullptr : NextPlayer->GetPawn();
}

void AIDPlayerController::ViewAPlayer(int32 InSwitchDirection)
{
	check(HasAuthority());

	AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState && PlayerCameraManager);
	
	if (AActor* NextViewTarget = IDGameState->K2_GetNextSpectatingViewTargetFor(this, InSwitchDirection))
	{
		FViewTargetTransitionParams Params;
		IDGameState->K2_GetSpectatingViewTargetBlendParams(this, NextViewTarget, Params);

		if (!IsLocalController())
		{
			SetViewTarget(NextViewTarget, Params); // Server needs to remember player's viewtarget for later
		}
		ClientSetViewTarget(NextViewTarget, Params);

	}
	else if (!IsInSpectatingFreeCameraMode())
	{
		ServerCamera_Implementation(AIDPlayerCameraManager::NAME_SpectatingFree);
	}
}

void AIDPlayerController::BeginSpectatingState() // APlayerController
{
	Super::BeginSpectatingState(); // UnPossess() and respawn spectator pawn

	if (IsLocalController() && GetSpectatorPawn())
	{
		ServerViewNextPlayer();
		ServerCamera(AIDPlayerCameraManager::NAME_SpectatingThirdPerson);
	}
}

void AIDPlayerController::EndSpectatingState() // APlayerController
{
	Super::EndSpectatingState();

	
}
//~ End Spectating

//~ Begin Aim
void AIDPlayerController::EnableCameraAimModifier(const FFirearmData& InFirearmData)
{
	IDPlayerCameraManager->EnableAimModifier(InFirearmData.AimToggleTime, InFirearmData.AimZoomMagnification, InFirearmData.AimZoomRoll);
}

void AIDPlayerController::DisableCameraAimModifier(const FFirearmData& InFirearmData)
{
	IDPlayerCameraManager->DisableAimModifier(InFirearmData.AimToggleTime);
}
//~ End Aim

//~ Begin Widgets
bool AIDPlayerController::IsHUDWidgetVisible() const
{
	return bHUDWidgetVisible && !bHUDWidgetHiddenFromCinematicMode;
}

void AIDPlayerController::SetHUDWidgetVisibility(const bool bVisible)
{
	if (bHUDWidgetVisible != bVisible)
	{
		bHUDWidgetVisible = bVisible;
		TryUpdateHUDWidgetVisibility();
	}
}

void AIDPlayerController::UpdateWidgetSetAsGameSet()
{
	check(IDLocalPlayer);
	IDLocalPlayer->UpdateWidgetSet(true);
}

void AIDPlayerController::TryUpdateHUDWidgetVisibility()
{
	if (UIDWidget_HUD* HUDWidget = IDLocalPlayer->GetHUDWidget())
	{
		HUDWidget->K2_UpdateHUDVisibility(IsHUDWidgetVisible());
	}
}

void AIDPlayerController::OnRep_HUDWidgetVisible()
{
	TryUpdateHUDWidgetVisibility();
}

void AIDPlayerController::ShowHint(const FText& InHintText, UTexture2D* InOverrideImage, USoundBase* InOverrideSound)
{
	if (UIDWidget_Game* IDWidget_Game = IDLocalPlayer->GetGameWidget())
	{
		IDWidget_Game->K2_ShowHint(InHintText, InOverrideImage, InOverrideSound);
	}
}

void AIDPlayerController::OpenMenuWidget()
{
	if (UIDWidget_Menu* IDWidget_Menu = IDLocalPlayer->GetMenuWidget())
	{
		CloseGameExtraWidget();

		AddCursorShowWidget(IDWidget_Menu);
		AddGameCommonInputBlockWidget(IDWidget_Menu);
		AddCharacterInputBlockWidget(IDWidget_Menu);

		IDLocalPlayer->OnMenuWidgetOpen.Broadcast();

		if (IsNetMode(ENetMode::NM_Standalone))
		{
			SetPause(true);
		}
	}
}

void AIDPlayerController::CloseMenuWidget()
{
	if (UIDWidget_Menu* IDWidget_Menu = IDLocalPlayer->GetMenuWidget())
	{
		CloseGameExtraWidget();

		RemoveCursorShowWidget(IDWidget_Menu);
		RemoveGameCommonInputBlockWidget(IDWidget_Menu);
		RemoveCharacterInputBlockWidget(IDWidget_Menu);

		IDLocalPlayer->OnMenuWidgetClose.Broadcast();

		if (IsNetMode(ENetMode::NM_Standalone))
		{
			SetPause(false);
		}
	}
}

void AIDPlayerController::OpenGameInfo()
{
	if (UIDWidget_Game* IDWidget_Game = IDLocalPlayer->GetGameWidget())
	{
		IDWidget_Game->K2_SetExtraWidget(EExtraWidgetType::GameInfo);
	}
}

void AIDPlayerController::CloseGameExtraWidget()
{
	if (UIDWidget_Game* IDWidget_Game = IDLocalPlayer->GetGameWidget())
	{
		IDWidget_Game->K2_SetExtraWidget(EExtraWidgetType::None);
	}
}

void AIDPlayerController::OpenChangeTeam()
{
	//if (!GameWidget->IsInGameMenu())
	{
		IDLocalPlayer->GetGameWidget()->K2_SetExtraWidget(EExtraWidgetType::ChangeTeam);
	}
}

void AIDPlayerController::AddCursorShowWidget(UUserWidget* InWidget)
{
	if (InWidget == nullptr)
	{
		return;
	}
	CursorShowWidgetSet.Add(InWidget);
	OnCursorShowWidgetNumUpdate();
}

void AIDPlayerController::RemoveCursorShowWidget(UUserWidget* InWidget)
{
	if (InWidget == nullptr)
	{
		return;
	}
	CursorShowWidgetSet.Remove(InWidget);
	OnCursorShowWidgetNumUpdate();
}

void AIDPlayerController::AddGameCommonInputBlockWidget(UUserWidget* InWidget)
{
	if (InWidget == nullptr)
	{
		return;
	}
	GameCommonInputBlockWidgetSet.Add(InWidget);
	UpdateGameCommonInputContext();
}

void AIDPlayerController::RemoveGameCommonInputBlockWidget(UUserWidget* InWidget)
{
	if (InWidget == nullptr)
	{
		return;
	}
	GameCommonInputBlockWidgetSet.Remove(InWidget);
	UpdateGameCommonInputContext();
}

void AIDPlayerController::AddCharacterInputBlockWidget(UUserWidget* InWidget)
{
	if (InWidget == nullptr)
	{
		return;
	}
	CharacterInputBlockWidgetSet.Add(InWidget);
	UpdateCharacterInputContext();
}

void AIDPlayerController::RemoveCharacterInputBlockWidget(UUserWidget* InWidget)
{
	if (InWidget == nullptr)
	{
		return;
	}
	CharacterInputBlockWidgetSet.Remove(InWidget);
	UpdateCharacterInputContext();
}

void AIDPlayerController::OnCursorShowWidgetNumUpdate()
{
	if (CursorShowWidgetSet.IsEmpty())
	{
		FInputModeGameOnly InputMode;
		SetInputMode(InputMode);
		SetShowMouseCursor(false);
	}
	else
	{
		FInputModeGameAndUI InputMode;
		SetInputMode(InputMode);
		SetShowMouseCursor(true);
	}
}
//~ End Widgets

//~ Begin Input
void AIDPlayerController::AddPitchInput(float InValue) // APlayerController
{
	Super::AddPitchInput(InValue);

	
}

void AIDPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	check(EnhancedInputComponent);

	if (OpenMenuAction)
	{
		EnhancedInputComponent->BindAction(OpenMenuAction, ETriggerEvent::Started, this, &AIDPlayerController::OpenMenuWidget);
	}
	if (ToggleGameInfoAction)
	{
		EnhancedInputComponent->BindAction(ToggleGameInfoAction, ETriggerEvent::Started, this, &AIDPlayerController::OpenGameInfo);
		EnhancedInputComponent->BindAction(ToggleGameInfoAction, ETriggerEvent::Completed, this, &AIDPlayerController::CloseGameExtraWidget);
	}
	if (OpenChangeTeamAction)
	{
		EnhancedInputComponent->BindAction(OpenChangeTeamAction, ETriggerEvent::Started, this, &AIDPlayerController::OpenChangeTeam);
	}
	if (PopUpAcceptAction)
	{
		EnhancedInputComponent->BindAction(PopUpAcceptAction, ETriggerEvent::Started, this, &AIDPlayerController::PopUpAccept);
	}
	if (PopUpDenyAction)
	{
		EnhancedInputComponent->BindAction(PopUpDenyAction, ETriggerEvent::Started, this, &AIDPlayerController::PopUpDeny);
	}
	if (PopUpSkipAction)
	{
		EnhancedInputComponent->BindAction(PopUpSkipAction, ETriggerEvent::Started, this, &AIDPlayerController::PopUpSkip);
	}
	if (OpenChatAction)
	{
		EnhancedInputComponent->BindAction(OpenChatAction, ETriggerEvent::Started, this, &AIDPlayerController::OpenChat);
	}
	if (OpenChatTeamAction)
	{
		EnhancedInputComponent->BindAction(OpenChatTeamAction, ETriggerEvent::Started, this, &AIDPlayerController::OpenChatTeam);
	}
	if (SpectatingTogglePersonModeAction)
	{
		EnhancedInputComponent->BindAction(SpectatingTogglePersonModeAction, ETriggerEvent::Started, this, &AIDPlayerController::TogglePersonSpectatingMode);
	}
	if (SpectatingToggleFreeModeAction)
	{
		EnhancedInputComponent->BindAction(SpectatingToggleFreeModeAction, ETriggerEvent::Started, this, &AIDPlayerController::ToggleFreeSpectatingMode);
	}
	if (SpectateNextTargetAction)
	{
		EnhancedInputComponent->BindAction(SpectateNextTargetAction, ETriggerEvent::Started, this, &AIDPlayerController::SpectateNextTarget);
	}
	if (SpectatePreviousTargetAction)
	{
		EnhancedInputComponent->BindAction(SpectatePreviousTargetAction, ETriggerEvent::Started, this, &AIDPlayerController::SpectatePreviousTarget);
	}
}

void AIDPlayerController::UpdateStateInputComponents() // APlayerController
{
	Super::UpdateStateInputComponents(); // Handle InactiveStateInputComponent (do we need it?)

	if (IsLocalController())
	{
		UpdateSpectatorInputContext();
		UpdateCharacterInputContext();
	}
}

void AIDPlayerController::UpdateSpectatorInputContext()
{
	if (IsInState(NAME_Spectating))
	{
		UGameplayFunctionLibrary::AddEnhancedInputMappingContextTo(this, SpectatorInputContext, 0);
	}
	else
	{
		UGameplayFunctionLibrary::RemoveEnhancedInputMappingContextFrom(this, SpectatorInputContext);
	}
}

void AIDPlayerController::UpdateGameCommonInputContext()
{
	if (GameCommonInputBlockWidgetSet.IsEmpty())
	{
		UGameplayFunctionLibrary::AddEnhancedInputMappingContextTo(this, GameCommonInputContext, 0);
	}
	else
	{
		UGameplayFunctionLibrary::RemoveEnhancedInputMappingContextFrom(this, GameCommonInputContext);
	}
}

void AIDPlayerController::UpdateCharacterInputContext()
{
	if (CharacterInputBlockWidgetSet.IsEmpty() && IsInState(NAME_Playing))
	{
		UGameplayFunctionLibrary::AddEnhancedInputMappingContextTo(this, CharacterInputContext, 0);
	}
	else
	{
		UGameplayFunctionLibrary::RemoveEnhancedInputMappingContextFrom(this, CharacterInputContext);
	}
}
//~ End Input

//~ Begin Camera
void AIDPlayerController::SpawnPlayerCameraManager()
{
	Super::SpawnPlayerCameraManager();

	IDPlayerCameraManager = Cast<AIDPlayerCameraManager>(PlayerCameraManager);
	check(IDPlayerCameraManager);
}

void AIDPlayerController::ClientSetCinematicMode_Implementation(bool bInCinematicMode, bool bAffectsMovement, bool bAffectsTurning, bool bAffectsHUD) // APlayerController
{
	Super::ClientSetCinematicMode_Implementation(bInCinematicMode, bAffectsMovement, bAffectsTurning, bAffectsHUD);
	
	if (bAffectsHUD)
	{
		bHUDWidgetHiddenFromCinematicMode = bCinematicMode;
		TryUpdateHUDWidgetVisibility();
	}
}
//~ End Camera

//~ Begin Interact
void AIDPlayerController::InteractFocusUpdate()
{
	if (TScriptInterface<IInteractInterface> InteractInterface = GetPawn())
	{
		AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
		check(IDGameState);

		FVector TraceStart = GetPawn()->GetPawnViewLocation();
		FVector TraceEnd = TraceStart + GetControlRotation().Vector() * (IDGameState->K2_GetInteractMaxDistance(InteractInterface) - 32.0f);

		//EDrawDebugTrace::Type DrawDebugTraceType = EDrawDebugTrace::ForDuration;
		EDrawDebugTrace::Type DrawDebugTraceType = EDrawDebugTrace::None;

		FHitResult TraceHitResult;
		const bool bWasHit = UKismetSystemLibrary::LineTraceSingle(this, TraceStart, TraceEnd, TraceTypeQuery_Interact, false, { GetPawn() }, DrawDebugTraceType, TraceHitResult, false, FLinearColor::Red, FLinearColor::Green, 10.0f);

		if (bWasHit)
		{
			if (TScriptInterface<IInteractInterface> InteractTarget = UGameplayFunctionLibrary::TryGetInteractTargetInLocation(this, TraceHitResult.Location, 32.0f, FTraceDebugData(), TArray<AActor*>()))
			{
				float InteractDuration = 0.0f;
				if (InteractTarget->CanHaveLocalFocus() && InteractTarget->CanReceiveInteractFrom(InteractInterface, InteractDuration))
				{
					if (InteractTarget != InteractLocalFocusTarget)
					{
						if (InteractLocalFocusTarget)
						{
							InteractLocalFocusTarget->SetHasLocalFocus(false);
							InteractLocalFocusTarget->OnLostLocalFocus();
						}
						InteractTarget->SetHasLocalFocus(true);
						InteractTarget->OnReceiveLocalFocus();

						InteractLocalFocusTarget = InteractTarget;
						return; // Focus target changed
					}
					return; // Focus target still the same, do not do anything
				}
			}
		}
	}
	if (InteractLocalFocusTarget)
	{
		InteractLocalFocusTarget->OnLostLocalFocus();
		InteractLocalFocusTarget = nullptr;
		return; // Reset focus target
	}
}
//~ End Interact

//~ Begin AI
/*UAIPerceptionComponent* AIDPlayerController::GetPerceptionComponent() // IAIPerceptionListenerInterface
{
	return IDAIPerceptionComponent;
}*/
//~ End AI

//~ Begin Restart
bool AIDPlayerController::CanRestartPlayer()
{
	return Super::CanRestartPlayer();
}
//~ End Restart

//~ Begin Team
const FTeamIdentity& AIDPlayerController::GetTeamIdentity() const // ITeamInterface
{
	AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();
	return IDPlayerState ? IDPlayerState->GetTeamIdentity() : FTeamIdentity::None;
}

void AIDPlayerController::SetTeamIdentity(const FTeamIdentity& InTeamIdentity) // ITeamInderface
{
	if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
	{
		IDPlayerState->SetTeamIdentity(InTeamIdentity);
	}
}

bool AIDPlayerController::TryJoinTeam_Request(const FTeamIdentity& InNewTeamIdentity)
{
	AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);

	const bool bCanJoin = IDGameState->CanPlayerJoinTeam(this, InNewTeamIdentity);
	if (bCanJoin)
	{
		Server_TryJoinTeam(InNewTeamIdentity);
	}
	OnTryJoinTeam.Broadcast(bCanJoin);
	return bCanJoin;
}

void AIDPlayerController::Server_TryJoinTeam_Implementation(const FTeamIdentity& InNewTeamIdentity)
{
	if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
	{
		if (IDGameState->CanPlayerJoinTeam(this, InNewTeamIdentity))
		{
			if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
			{
				if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
				{
					const FTeamIdentity& OldTeamIdentity = IDPlayerState->GetTeamIdentity();

					IDGameMode->OnPlayerLeaveTeam(this, OldTeamIdentity);
					IDGameMode->OnPlayerJoinTeam(this, InNewTeamIdentity);
					return;
				}
			}
		}
	}
}
//~ End Team

//~ Begin ClassSelect
const TArray<FName>& AIDPlayerController::GetClassSelectArray() const
{
	return ClassSelectArray;
}

void AIDPlayerController::SetClassSelectArray(const TArray<FName>& InArray)
{
	ClassSelectArray = InArray;

	OnClassSelectArrayChanged.Broadcast();

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnPlayerClassSelectArrayChanged.Broadcast(this);
	}
}

void AIDPlayerController::ResetClassSelectArray()
{
	SetSelectedCharacterClass_RespawnOverride(nullptr);
	SetClassSelectArray(TArray<FName>());
}

TSubclassOf<APlayerCharacter> AIDPlayerController::GetSelectedCharacterClass_RespawnOverride() const
{
	return SelectedCharacterClass_RespawnOverride;
}

void AIDPlayerController::SetSelectedCharacterClass_RespawnOverride(TSubclassOf<APlayerCharacter> InClass)
{
	SelectedCharacterClass_RespawnOverride = InClass;
}

void AIDPlayerController::TryRespawnAsClass(const FName& InClassName)
{
	if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
	{
		const FCharacterClassData& ClassData = UGameplayFunctionLibrary::GetCharacterClassData(this, InClassName);

		if (TSubclassOf<APlayerCharacter> PlayerCharacterClass = *ClassData.CharacterClass)
		{
			SetSelectedCharacterClass_RespawnOverride(PlayerCharacterClass);

			if (IDGameMode->TryRespawnPlayer(this))
			{
				ResetClassSelectArray();
			}
		}
		else
		{
			UE_LOG(LogGameplay, Error, TEXT("AIDPlayerController::TryRespawnAsClass() invalid or unknown class %s!"), *InClassName.ToString());
		}
	}
}

bool AIDPlayerController::TrySelectClass_Request(int32 InIndex)
{
	const bool bCanSelect = ClassSelectArray.IsValidIndex(InIndex);
	if (bCanSelect)
	{
		Server_TrySelectClass(InIndex);
	}
	return bCanSelect;
}

void AIDPlayerController::Server_TrySelectClass_Implementation(int32 InIndex)
{
	if (ClassSelectArray.IsValidIndex(InIndex))
	{
		TryRespawnAsClass(ClassSelectArray[InIndex]);
	}
}

void AIDPlayerController::OnRep_ClassSelectArray()
{
	SetClassSelectArray(ClassSelectArray);
}
//~ End ClassSelect

//~ Begin Flash
void AIDPlayerController::Client_ApplyFlash_Implementation(float InDuration)
{
	OnFlash.Broadcast(InDuration);
}
//~ End Flash

//~ Begin PopUp
void AIDPlayerController::PopUpAccept()
{
	AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();
	check(IDPlayerState);

	IDPlayerState->Server_SetCurrentPopUpInteractState(EPopUpInteract::Accept);
}

void AIDPlayerController::PopUpDeny()
{
	AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();
	check(IDPlayerState);

	IDPlayerState->Server_SetCurrentPopUpInteractState(EPopUpInteract::Deny);
}

void AIDPlayerController::PopUpSkip()
{
	AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();
	check(IDPlayerState);

	IDPlayerState->Server_SetCurrentPopUpInteractState(EPopUpInteract::Skip);
}
//~ End PopUp

//~ Begin Chat
void AIDPlayerController::OpenChat()
{
	if (UIDWidget_Game* IDWidget_Game = IDLocalPlayer->GetGameWidget())
	{
		IDWidget_Game->K2_OpenChat(false);
	}
}

void AIDPlayerController::OpenChatTeam()
{
	if (UIDWidget_Game* IDWidget_Game = IDLocalPlayer->GetGameWidget())
	{
		IDWidget_Game->K2_OpenChat(true);
	}
}
//~ End Chat

//~ Begin DirectionEvent
void AIDPlayerController::Client_NotifyDirectionEvent_Implementation(EDirectionEventType InType, float InMagnitude, float InDirectionYaw)
{
	OnDirectionEvent.Broadcast(InType, InMagnitude, InDirectionYaw);
}
//~ End DirectionEvent
