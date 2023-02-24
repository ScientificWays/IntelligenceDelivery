// Scientific Ways

#include "Gameplay/Characters/PlayableCharacter.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDPlayerController.h"
#include "Framework/IDLevelScriptActor.h"

#include "Gameplay/IDVehicle.h"
#include "Gameplay/GameplayTypes.h"
#include "Gameplay/AI/IDCrowdManager.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/Characters/IDCMC_Base.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"
#include "Gameplay/Characters/FirstPersonMeshComponent.h"
#include "Gameplay/AbilitySystem/IDAttributeSet_Character.h"
#include "Gameplay/Characters/FirstPersonSpringArmComponent.h"

#include "Mapping/LadderActor.h"

#include "Animation/IDAnimInstance_FirstPerson.h"

#include "Assets/MapDataAsset.h"

#include "Camera/IDPlayerCameraManager.h"

#include "Procedural/GeneratedDetailActor.h"

#include "Interfaces/ControllerInterface.h"

#define PP_GHOST_MODE_INDEX		0

APlayableCharacter::APlayableCharacter(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.SetDefaultSubobjectClass<UIDCMC_Base>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;
	
	AIControllerClass = AIDAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	MovementComponent = Cast<UIDCMC_Base>(GetCharacterMovement());

	GetMesh()->bCastHiddenShadow = true;
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->bRenderCustomDepth = true;
	OcclusionOutlineID = 1;
	GetMesh()->CustomDepthStencilValue = OcclusionOutlineID;

	DefaultCapsuleCollisionProfile = TEXT("Pawn");
	GhostModeCapsuleCollisionProfile = TEXT("PawnGhost");
	CapturingCapsuleCollisionProfile = TEXT("PawnCapturing");
	DriverCapsuleCollisionProfile = TEXT("Driver");

	GetCapsuleComponent()->InitCapsuleSize(30.0f, 90.0f);
	GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	CameraComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 70.0f));
	CameraComponent->bUsePawnControlRotation = true;
	CameraComponent->SetupAttachment(GetCapsuleComponent());

	FirstPersonSpringArm = CreateDefaultSubobject<UFirstPersonSpringArmComponent>(TEXT("FirstPersonSpringArm"));
	FirstPersonSpringArm->TargetArmLength = 0.0f;
	FirstPersonSpringArm->bDoCollisionTest = false;
	FirstPersonSpringArm->bEnableCameraLag = true;
	FirstPersonSpringArm->bEnableCameraRotationLag = true;
	FirstPersonSpringArm->bUseCameraLagSubstepping = false;
	FirstPersonSpringArm->AimLagSpeed = 70.0f;
	FirstPersonSpringArm->AimRotationLagSpeed = 50.0f;
	FirstPersonSpringArm->AimLagMaxDistance = 0.2f;
	FirstPersonSpringArm->CameraLagSpeed = 50.0f;
	FirstPersonSpringArm->CameraRotationLagSpeed = 30.0f;
	FirstPersonSpringArm->CameraLagMaxDistance = 1.0f;
	FirstPersonSpringArm->SetupAttachment(CameraComponent);

	FirstPersonArms = CreateDefaultSubobject<UFirstPersonMeshComponent>(TEXT("FirstPersonArms"));
	FirstPersonArms->SetOnlyOwnerSee(true);
	FirstPersonArms->bCastDynamicShadow = false;
	FirstPersonArms->CastShadow = false;
	FirstPersonArms->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	FirstPersonArms->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
	FirstPersonArms->SetupAttachment(FirstPersonSpringArm);

	FlashlightComponent = CreateDefaultSubobject<USpotLightComponent>(TEXT("FlashlightComponent"));
	FlashlightComponent->SetVisibility(false);
	FlashlightComponent->InnerConeAngle = 5.0f;
	FlashlightComponent->OuterConeAngle = 20.0f;
	FlashlightComponent->bUseTemperature = true;
	FlashlightComponent->Temperature = 12000.0f;
	FlashlightComponent->Intensity = 8.0f;
	FlashlightComponent->AttenuationRadius = 3000.0f;
	FlashlightComponent->bUseInverseSquaredFalloff = false;
	FlashlightComponent->LightFalloffExponent = 4.0f;
	FlashlightComponent->SetupAttachment(GetCharacterMesh(), TEXT("FlashlightAttachment"));

	NavigationInvokerComponent = CreateDefaultSubobject<UNavigationInvokerComponent>(TEXT("NavigationInvokerComponent"));
	NavigationInvokerComponent->SetGenerationRadii(10000.0f, 12000.0f);

	bSpawnInGhostMode = false;

	AbilitySystemComponent = CreateDefaultSubobject<UIDASC_Character>(TEXT("AbilitySystemComponent"));

	AbilitySystemComponent->SetIsReplicated(true);

	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	MouseInputScale = 1.0f;

	bTeamBasedOcclusionOutline = true;

	IncapMaxNum = 0;
	ReviveTime = 5.0f;
	IncappedEyeHeight = 16.0f;

	/*SwaySpeed = 15.0f;

	SwayRollSpeedMul = 0.2f;

	SwaySpeedRotationMul = 0.2f;

	SwaySpeedRollClamp = 10.0f;

	SwaySpeedPitchDownMul = 1.5f;

	FirstPersonArms->SetUsingAbsoluteRotation(true);*/

	CharacterType = TEXT("GenericCharacter");

	FallShakeMinVelocity = 400.0f;
	FallShakeStartScale = 0.25f;
	FallShakeScaleMul = 2.0f;
	FallShakeMinScale = 0.0f;
	FallShakeMaxScale = 2.0f;

	FallDamageMinVelocity = 1200.0f;
	FallDamageInitial = 1.0f;

	LadderMovementVerticalSpeed = 400.0f;
	LadderMovementHorizontalSpeed = 300.0f;
	LadderJumpOffForceScale = 5000000.0f;
	EnterLadderCooldown = 0.3f;

	ClingedMovementHorizontalSpeed = 300.0f;
	WallJumpOffForceScale = 5000000.0f;

	OnShootScriptDelegate.BindUFunction(this, TEXT("OnShootCallback"));

	AbilitySystemComponent->OnShootDelegate.Add(OnShootScriptDelegate);
}

//~ Begin Editor
#if WITH_EDITOR
void APlayableCharacter::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(APlayableCharacter, GhostModeMeshMaterial))
		{
			
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void APlayableCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
//~ Begin Controller
	//DOREPLIFETIME(APlayableCharacter, ReplicatedControlPitch);
	//DOREPLIFETIME(APlayableCharacter, ReplicatedControlYaw);
//~ End Controller

//~ Begin Mood
	DOREPLIFETIME(APlayableCharacter, MoodValue);
//~ End Mood
	
//~ Begin GhostMode
	DOREPLIFETIME(APlayableCharacter, bGhostMode);
	DOREPLIFETIME(APlayableCharacter, bCanLeaveGhostMode);
//~ End GhostMode

//~ Begin Incap
	DOREPLIFETIME(APlayableCharacter, IncapCurrentNum);
	DOREPLIFETIME(APlayableCharacter, bIncapped);
//~ End Incap

//~ Begin Interact
	DOREPLIFETIME(APlayableCharacter, ReplicatedInteractData);
//~ Begin Interact

//~ Begin Vehicle
	DOREPLIFETIME(APlayableCharacter, ActiveVehicle);
//~ End Vehicle

//~ Begin Ladder
	DOREPLIFETIME(APlayableCharacter, ActiveLadder);
//~ End Ladder
	
//~ Begin Skin
	DOREPLIFETIME(APlayableCharacter, SkinType);
//~ End Skin
}

void APlayableCharacter::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	if (GhostModePostProcessMaterial)
	{
		CameraComponent->PostProcessSettings.AddBlendable(GhostModePostProcessMaterial.Get(), 0.0f);

		check(CameraComponent->PostProcessSettings.WeightedBlendables.Array[PP_GHOST_MODE_INDEX].Object == GhostModePostProcessMaterial);
	}
	if (OcclusionOutlinePostProcessMaterial)
	{
		CameraComponent->PostProcessSettings.AddBlendable(OcclusionOutlinePostProcessMaterial.Get(), 1.0f);
	}
	if (ForcedOutlinePostProcessMaterial)
	{
		CameraComponent->PostProcessSettings.AddBlendable(ForcedOutlinePostProcessMaterial.Get(), 1.0f);
	}
	AbilitySystemComponent->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag(FName("State.Stumbled")), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &APlayableCharacter::OnStumbledTagChanged);

	AbilitySystemComponent->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag(FName("State.Captured")), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &APlayableCharacter::OnCapturedTagChanged);
	AbilitySystemComponent->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag(FName("State.Capturing")), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &APlayableCharacter::OnCapturingTagChanged);

	AbilitySystemComponent->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag(FName("State.Aiming")), EGameplayTagEventType::NewOrRemoved).AddUObject<UFirstPersonSpringArmComponent>(FirstPersonSpringArm, &UFirstPersonSpringArmComponent::OnAimingTagChanged);
}

void APlayableCharacter::BeginPlay() // AActor
{
	Super::BeginPlay();

	check(GetCapsuleComponent()->GetCollisionProfileName() == DefaultCapsuleCollisionProfile);

	IDGameState = GetWorld()->GetGameState<AIDGameState>();

	check(IDGameState);
	
	if (HasAuthority())
	{
		CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));

		IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

		const FGameStateClassData& GameStateClassData = IDGameState->GetClassData();

		AbilitySystemComponent->SetInputAbilities(EIDAbilityInputID::Interact, { GameStateClassData.InteractAbilityClass });

		AbilitySystemComponent->SetInputAbilities(EIDAbilityInputID::Sprint, { GameStateClassData.SprintAbilityClass });

		AbilitySystemComponent->SetInputAbilities(EIDAbilityInputID::Jump, { GameStateClassData.JumpAbilityClass });

		AbilitySystemComponent->SetInputAbilities(EIDAbilityInputID::Crouch, { GameStateClassData.CrouchAbilityClass });

		AbilitySystemComponent->SetInputAbilities(EIDAbilityInputID::Drop, { GameStateClassData.DropAbilityClass });

		AbilitySystemComponent->SetInputAbilities(EIDAbilityInputID::Flashlight, { GameStateClassData.FlashlightAbilityClass });

		SetGhostMode(bSpawnInGhostMode);
	}
	else
	{
		//OnChangeSelectedItem();
	}
	SetupDefaultGameplayEffects();

	UpdateHealthBasedState();

	UpdateLocalTeamBasedData();

	IDGameState->UpdateLocalTeamHUDInfo();
}

void APlayableCharacter::Tick(float InDeltaTime) // AActor
{
	Super::Tick(InDeltaTime);

	if (HasAuthority())
	{
		//ReplicatedControlPitch = GetControlRotation().Pitch;

		//ReplicatedControlYaw = GetControlRotation().Yaw;
	}
	if (AbilitySystemComponent->IsFlashlightOn() && bFlashlightRotateToView)
	{
		FlashlightRotateToViewTick(InDeltaTime);
	}
	/*if (IsLocallyViewedFirstPerson())
	{
		FirstPersonSwayTick(InDeltaTime);
	}*/
	if (EnterLadderCooldownTimeLeft > 0)
	{
		EnterLadderCooldownTimeLeft -= InDeltaTime;
	}
}

void APlayableCharacter::Destroyed() // AActor
{
	//GetWorldTimerManager().ClearTimer(RespawnDelayHandle);

	Super::Destroyed();
}
//~ End Initialize

//~ Begin Info
FVector APlayableCharacter::GetPawnViewLocation() const // APawn
{
	return CameraComponent->GetComponentLocation();
}

bool APlayableCharacter::IsFullHealth() const // ICharacterInterface
{
	const UIDAttributeSet_Character* AttributeSet = AbilitySystemComponent->GetAttributeSet<UIDAttributeSet_Character>();

	check(AttributeSet);

	return AttributeSet->GetHealth() == AttributeSet->GetMaxHealth();
}

bool APlayableCharacter::IsZeroHealth() const // ICharacterInterface
{
	const UIDAttributeSet_Character* AttributeSet = AbilitySystemComponent->GetAttributeSet<UIDAttributeSet_Character>();

	check(AttributeSet);

	return AttributeSet->GetHealth() == 0.0f;
}
//~ End Info

//~ Begin Team
const FTeamIdentity& APlayableCharacter::GetTeamIdentity() const // ITeamInterface
{
	AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();

	return IDPlayerState ? IDPlayerState->GetTeamIdentity() : FDefaultTeamIdentity::None;
}

const bool APlayableCharacter::IsEnemy(AController* InController) const // ITeamInterface
{
	if (TScriptInterface<ITeamInterface> CheckedTeamInterface = InController)
	{
		const FTeamIdentity& CheckedTeamIdentity = CheckedTeamInterface->GetTeamIdentity();

		if (CheckedTeamIdentity.TeamName != FDefaultTeams::Spectator && CheckedTeamIdentity.TeamName != FDefaultTeams::None)
		{
			if (GetTeamIdentity().TeamName != CheckedTeamIdentity.TeamName)
			{
				return true;
			}
		}
	}
	return false;
}

void APlayableCharacter::UpdateLocalTeamBasedData()
{
	UpdateGhostModeVisibility();

	UpdateOcclusionOutlineVisibility();
}
//~ End Team

//~ Begin Pawn
void APlayableCharacter::RecalculateBaseEyeHeight() // APawn
{
	if (bIncapped)
	{
		BaseEyeHeight = IncappedEyeHeight;
	}
	else
	{
		Super::RecalculateBaseEyeHeight();
	}
}
//~ End Pawn

//~ Begin Controller
bool APlayableCharacter::IsPlayerControlled() const // APawn
{
	return Super::IsPlayerControlled();
}

bool APlayableCharacter::IsBotControlled() const // APawn
{
	return Super::IsBotControlled();
}

void APlayableCharacter::NotifyControllerChanged() // APawn
{
	Super::NotifyControllerChanged();

	AController* NewController = GetController();

	if (NewController)
	{
		//GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Green, TEXT("NotifyControllerChanged() with local controller"));

		ControllerInterface = NewController;

		check(ControllerInterface);

		AbilitySystemComponent->InitAbilityActorInfo(NewController, this);

		UpdateHealthBasedState();
	}
	else
	{
		//GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Green, TEXT("NotifyControllerChanged() with nullptr controller"));

		ControllerInterface = nullptr;
	}
	if (HasAuthority())
	{
		if (NewController && NewController->IsPlayerController())
		{
			AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
		}
		else
		{
			AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
		}
	}
}

void APlayableCharacter::PossessedBy(AController* InController) // APawn
{
	Super::PossessedBy(InController);

	if (AIDAIController* NewBotController = Cast<AIDAIController>(InController))
	{
		BotController = NewBotController;

		if (CrowdManager)
		{
			CrowdManager->UnregisterAgent(this);
		}
	}
	else
	{
		if (CrowdManager)
		{
			CrowdManager->RegisterAgent(this);
		}
	}
	UpdateSkinTypeFromLevelScriptActor();

	UpdateLocalTeamBasedData();
}

void APlayableCharacter::UnPossessed()
{
	AController* OldController = Controller;

	Super::UnPossessed();

	if (GetWorld()->bIsTearingDown)
	{
		return;
	}
	GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateLambda([this, OldController]
	{
		if (IsValid(this) && Controller == nullptr && OldController != BotController)
		{
			BotController->Possess(this);
		}
	}));
}

void APlayableCharacter::OnRep_PlayerState() // APawn
{
	Super::OnRep_PlayerState();

	UpdateLocalTeamBasedData();
}
//~ End Controller

//~ Begin View
void APlayableCharacter::BecomeViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::BecomeViewTarget(InPlayerController);

	if (InPlayerController->IsLocalController())
	{
		LocalViewingPlayerController = Cast<AIDPlayerController>(InPlayerController);

		//UGameplayFunctionLibrary::AddEnhancedInputMappingContextTo(InPlayerController, CharacterInputContext, 0);
	}
	check(AbilitySystemComponent);

	AbilitySystemComponent->NotifyBecomeViewTarget(InPlayerController);
}

void APlayableCharacter::EndViewTarget(APlayerController* InPlayerController) // AActor
{
	check(AbilitySystemComponent);

	if (InPlayerController == LocalViewingPlayerController)
	{
		//UGameplayFunctionLibrary::RemoveEnhancedInputMappingContextFrom(InPlayerController, CharacterInputContext);

		LocalViewingPlayerController = nullptr;
	}
	AbilitySystemComponent->NotifyEndViewTarget(InPlayerController);

	Super::EndViewTarget(InPlayerController);
}
//~ End View

//~ Begin Input
void APlayableCharacter::SetupPlayerInputComponent(UInputComponent* InInputComponent) // APawn
{
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InInputComponent);

	check(EnhancedInputComponent);

	if (ControllerPitchYawAction)
	{
		EnhancedInputComponent->BindAction(ControllerPitchYawAction, ETriggerEvent::Triggered, this, &APlayableCharacter::InputControllerPitchYaw);
	}
	if (HorizontalMovementAction)
	{
		EnhancedInputComponent->BindAction(HorizontalMovementAction, ETriggerEvent::Triggered, this, &APlayableCharacter::InputHorizontalMovement);
	}
	if (UsePrimaryAction)
	{
		EnhancedInputComponent->BindAction(UsePrimaryAction, ETriggerEvent::Started, this, &APlayableCharacter::InputUsePrimaryPressed);
		EnhancedInputComponent->BindAction(UsePrimaryAction, ETriggerEvent::Completed, this, &APlayableCharacter::InputUsePrimaryReleased);
	}
	if (UseSecondaryAction)
	{
		EnhancedInputComponent->BindAction(UseSecondaryAction, ETriggerEvent::Started, this, &APlayableCharacter::InputUseSecondaryPressed);
		EnhancedInputComponent->BindAction(UseSecondaryAction, ETriggerEvent::Completed, this, &APlayableCharacter::InputUseSecondaryReleased);
	}
	if (JumpAction)
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &APlayableCharacter::InputJumpPressed);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &APlayableCharacter::InputJumpReleased);
	}
	if (CrouchAction)
	{
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this, &APlayableCharacter::InputCrouchPressed);
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Completed, this, &APlayableCharacter::InputCrouchReleased);
	}
	if (InteractAction)
	{
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &APlayableCharacter::InputInteractPressed);
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Completed, this, &APlayableCharacter::InputInteractReleased);
	}
	if (ReloadAction)
	{
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &APlayableCharacter::InputReloadPressed);
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Completed, this, &APlayableCharacter::InputReloadReleased);
	}
	if (SprintAction)
	{
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &APlayableCharacter::InputSprintPressed);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &APlayableCharacter::InputSprintReleased);
	}
	if (WalkAction)
	{
		EnhancedInputComponent->BindAction(WalkAction, ETriggerEvent::Started, this, &APlayableCharacter::InputWalkPressed);
		EnhancedInputComponent->BindAction(WalkAction, ETriggerEvent::Completed, this, &APlayableCharacter::InputWalkReleased);
	}
	if (ShoveAction)
	{
		EnhancedInputComponent->BindAction(ShoveAction, ETriggerEvent::Started, this, &APlayableCharacter::InputShovePressed);
		EnhancedInputComponent->BindAction(ShoveAction, ETriggerEvent::Completed, this, &APlayableCharacter::InputShoveReleased);
	}
	if (DropAction)
	{
		EnhancedInputComponent->BindAction(DropAction, ETriggerEvent::Started, this, &APlayableCharacter::InputDropPressed);
		EnhancedInputComponent->BindAction(DropAction, ETriggerEvent::Completed, this, &APlayableCharacter::InputDropReleased);
	}
	if (FlashlightAction)
	{
		EnhancedInputComponent->BindAction(FlashlightAction, ETriggerEvent::Started, this, &APlayableCharacter::InputFlashlightPressed);
		EnhancedInputComponent->BindAction(FlashlightAction, ETriggerEvent::Completed, this, &APlayableCharacter::InputFlashlightReleased);
	}
	if (ItemSwitchScrollAction && AbilitySystemComponent)
	{
		EnhancedInputComponent->BindAction<UIDASC_Character>(ItemSwitchScrollAction, ETriggerEvent::Triggered, AbilitySystemComponent, &UIDASC_Character::InputItemSwitchScroll);
	}
	if (ItemSwitchDirectAction && AbilitySystemComponent)
	{
		EnhancedInputComponent->BindAction<UIDASC_Character>(ItemSwitchDirectAction, ETriggerEvent::Started, AbilitySystemComponent, &UIDASC_Character::InputItemSwitchDirect);
	}
	//InInputComponent->BindAxis("Turn", this, &APlayableCharacter::AddControllerYawInput);

	//InInputComponent->BindAxis("LookUp", this, &APlayableCharacter::AddControllerPitchInput);

	//InInputComponent->BindAxis("MoveForward", this, &APlayableCharacter::MoveForward);

	//InInputComponent->BindAxis("MoveRight", this, &APlayableCharacter::MoveRight);

	//FTopLevelAssetPath AbilityEnumAssetPath = FTopLevelAssetPath(FName("/Script/IntelligenceDelivery"), FName("EIDAbilityInputID"));

	//AbilitySystemComponent->BindAbilityActivationToInputComponent(InInputComponent, FGameplayAbilityInputBinds(FString("UsePrimary"), FString("UseSecondary"), AbilityEnumAssetPath));
}

void APlayableCharacter::InputControllerPitchYaw(const FInputActionInstance& InActionInstance)
{
	FVector2D InputValue = InActionInstance.GetValue().Get<FVector2D>();

	Super::AddControllerPitchInput(InputValue.Y * MouseInputScale);
	Super::AddControllerYawInput(InputValue.X * MouseInputScale);
}

void APlayableCharacter::InputHorizontalMovement(const FInputActionInstance& InActionInstance)
{
	FVector2D InputValue = InActionInstance.GetValue().Get<FVector2D>();

	float MoveForwardValue = InputValue.Y;
	float MoveRightValue = InputValue.X;

	if (ActiveVehicle && ActiveVehicle->GetVehicleMovement())
	{
		ActiveVehicle->GetVehicleMovement()->SetTargetGear(MoveForwardValue, true);

		ActiveVehicle->GetVehicleMovement()->SetThrottleInput(FMath::Abs(MoveForwardValue));

		ActiveVehicle->GetVehicleMovement()->SetSteeringInput(MoveRightValue);

		//ActiveVehicle->GetMesh()->WakeAllRigidBodies();
	}
	else if (ActiveLadder || MovementComponent->IsActiveCustomMovementMode(static_cast<uint32>(EIDCustomMovementMode::OnLadder)))
	{
		if (MoveForwardValue < 0.0f)
		{
			FVector CapsuleBottomLocation = FVector(0.0f, 0.0f, -GetCapsuleComponent()->GetScaledCapsuleHalfHeight()) + GetActorLocation();

			if (GetWorld()->LineTraceTestByChannel(CapsuleBottomLocation, CapsuleBottomLocation + FVector(0.0f, 0.0f, -10.f), ECC_OnlyCharacterIgnore))
			{
				OnLeaveLadder();

				return;
			}
		}
		SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, MoveForwardValue * LadderMovementVerticalSpeed / 60.0f) + GetCapsuleComponent()->GetRightVector() * MoveRightValue * LadderMovementHorizontalSpeed / 60.0f);
	}
	else if (bActiveCling || MovementComponent->IsActiveCustomMovementMode(static_cast<uint32>(EIDCustomMovementMode::Clinged)))
	{
		if (MoveForwardValue > 0.0f)
		{
			// Maybe swing
		}
		else if (MoveForwardValue < 0.0f)
		{
			UWorld* World = GetWorld();

			check(World);

			FVector CapsuleForwardVector = GetCapsuleComponent()->GetForwardVector();

			EndCling();

			if (World->LineTraceTestByChannel(GetActorLocation(), CapsuleForwardVector * 100.0f + GetActorLocation(), ECC_OnlyCharacterIgnore))
			{
				GetCapsuleComponent()->AddForce(CapsuleForwardVector * -1 * WallJumpOffForceScale);
			}
		}
		if (MoveRightValue != 0.0f)
		{
			UWorld* World = GetWorld();

			check(World);

			FVector OwnerLocation = GetActorLocation();

			UCapsuleComponent* Capsule = GetCapsuleComponent();

			FVector CapsuleForwardVector = Capsule->GetForwardVector();

			FVector CapsuleRightVector = Capsule->GetRightVector();

			float CapsuleRadius = Capsule->GetScaledCapsuleRadius();

			FHitResult HitResult;

			TArray<AActor*> ActorsToIgnore;

			FVector Start = OwnerLocation;

			FVector End = CapsuleForwardVector * (CapsuleRadius + 1.0f) + Start;

			FVector ClingedClawsLocation;

			bool bIsWallAhead = World->LineTraceSingleByChannel(HitResult, Start, End, ECC_OnlyCharacterIgnore);

			Start = End;

			End = Start + FVector(0.0f, 0.0f, 500.0f);

			if (!bIsWallAhead)
			{
				World->LineTraceSingleByChannel(HitResult, Start, End, ECC_OnlyCharacterIgnore);
			}
			ActorsToIgnore.Add(HitResult.GetActor());

		AnotherOne:

			if (UKismetSystemLibrary::LineTraceSingle(World, Start, End, TraceTypeQuery_OnlyCharacterIgnore, false, ActorsToIgnore, EDrawDebugTrace::None, HitResult, true))
			{
				if (World->LineTraceTestByChannel(HitResult.ImpactPoint, HitResult.ImpactPoint + FVector(0.0f, 0.0f, -10.0f), ECC_OnlyCharacterIgnore))
				{
					ActorsToIgnore.Add(HitResult.GetActor());

					goto AnotherOne;
				}
				else End = HitResult.ImpactPoint;
			}
			if (World->LineTraceSingleByChannel(HitResult, End, Start, ECC_OnlyCharacterIgnore))
			{
				ClingedClawsLocation = HitResult.ImpactPoint;
			}
			else
			{
				check(!HitResult.bBlockingHit); // Character clinged on air or some other bad

				return;
			}
			FVector NextOwnerLocation;

			FRotator NextCapsuleRotation = Capsule->GetComponentRotation();

			Start = FVector(OwnerLocation.X, OwnerLocation.Y, ClingedClawsLocation.Z - 1.0f);

			End = MoveRightValue * CapsuleRightVector * (CapsuleRadius + 10.0f) + Start;

			TArray<AActor*> EmptyArray;

			if (!UKismetSystemLibrary::CapsuleTraceSingle(World, Start, End, (CapsuleRadius - 5.0f), 0.05f, TraceTypeQuery_OnlyCharacterIgnore, false, EmptyArray, EDrawDebugTrace::None, HitResult, true, FLinearColor::Red, FLinearColor::Green, 15.0f))
			{
				Start = MoveRightValue * CapsuleRightVector * (CapsuleRadius + 1.0f) + ClingedClawsLocation + FVector(0.0f, 0.0f, 1.0f);

				End = Start + FVector(0.0f, 0.0f, -5.0f);

				if (World->LineTraceTestByChannel(Start, End, ECC_OnlyCharacterIgnore))
				{
					NextOwnerLocation = GetActorLocation() + CapsuleRightVector * MoveRightValue * ClingedMovementHorizontalSpeed / 60.0f;
				}
				else
				{
					End = ClingedClawsLocation + FVector(0.0f, 0.0f, -1.0f);

					Start = MoveRightValue * CapsuleRightVector * (CapsuleRadius * 2.5f) + End;

					if (UKismetSystemLibrary::CapsuleTraceSingle(World, Start, End, (CapsuleRadius * 0.5f), 0.05f, TraceTypeQuery_OnlyCharacterIgnore, false, EmptyArray, EDrawDebugTrace::None, HitResult, true, FLinearColor::Red, FLinearColor::Green, 15.0f))
					{
						HitResult.ImpactNormal.Z = 0.0f;

						HitResult.ImpactNormal.Normalize();

						NextOwnerLocation = HitResult.ImpactNormal * CapsuleRadius + HitResult.ImpactPoint;

						NextCapsuleRotation = (-HitResult.ImpactNormal).Rotation();

						FVector ParallelToNextLedgeVector = FRotator(0.0f, (-MoveRightValue * 90.0f), 0.0f).RotateVector(HitResult.ImpactNormal);

						NextOwnerLocation += ParallelToNextLedgeVector * CapsuleRadius;

						if (!World->LineTraceTestByChannel(NextOwnerLocation, -HitResult.ImpactNormal * (CapsuleRadius + 5.0f) + NextOwnerLocation, ECC_OnlyCharacterIgnore))
						{
							NextOwnerLocation += ParallelToNextLedgeVector * -CapsuleRadius;
						}
						NextOwnerLocation.Z = OwnerLocation.Z;
					}
				}
			}
			else
			{
				HitResult.ImpactNormal.Z = 0.0f;

				HitResult.ImpactNormal.Normalize();

				NextOwnerLocation = HitResult.ImpactNormal * CapsuleRadius + HitResult.ImpactPoint;

				NextCapsuleRotation = (-HitResult.ImpactNormal).Rotation();

				NextOwnerLocation.Z = OwnerLocation.Z;
			}
			SetActorLocation(NextOwnerLocation);

			Capsule->SetWorldRotation(NextCapsuleRotation);
		}
	}
	else
	{
		AddMovementInput(GetActorForwardVector(), MoveForwardValue);

		AddMovementInput(GetActorRightVector(), MoveRightValue);
	}
}

/*void APlayableCharacter::InputMoveRight(const FInputActionInstance& InActionInstance)
{
	float MoveRightValue = InActionInstance.GetValue().Get<float>();

	if (ActiveVehicle && ActiveVehicle->GetVehicleMovement())
	{
		ActiveVehicle->GetVehicleMovement()->SetSteeringInput(MoveRightValue);

		//ActiveVehicle->GetMesh()->WakeAllRigidBodies();
	}
	else if (bActiveCling && MoveRightValue != 0.0f && MovementComponent->IsActiveCustomMovementMode(static_cast<uint32>(EIDCustomMovementMode::Clinged)))
	{
		UWorld* World = GetWorld();

		FVector OwnerLocation = GetActorLocation();

		UCapsuleComponent* Capsule = GetCapsuleComponent();

		FVector CapsuleForwardVector = Capsule->GetForwardVector();

		FVector CapsuleRightVector = Capsule->GetRightVector();

		float CapsuleRadius = Capsule->GetScaledCapsuleRadius();

		FHitResult HitResult;

		TArray<AActor*> ActorsToIgnore;

		FVector Start = OwnerLocation;

		FVector End = CapsuleForwardVector * (CapsuleRadius + 1.0f) + Start;

		FVector ClingedClawsLocation;

		bool bIsWallAhead = World->LineTraceSingleByChannel(HitResult, Start, End, ECC_OnlyCharacterIgnore);

		Start = End;

		End = Start + FVector(0.0f, 0.0f, 500.0f);

		if (!bIsWallAhead)
		{
			World->LineTraceSingleByChannel(HitResult, Start, End, ECC_OnlyCharacterIgnore);
		}
		ActorsToIgnore.Add(HitResult.GetActor());

	AnotherOne:

		if (UKismetSystemLibrary::LineTraceSingle(World, Start, End, TraceTypeQuery_OnlyCharacterIgnore, false, ActorsToIgnore, EDrawDebugTrace::None, HitResult, true))
		{
			if (World->LineTraceTestByChannel(HitResult.ImpactPoint, HitResult.ImpactPoint + FVector(0.0f, 0.0f, -10.0f), ECC_OnlyCharacterIgnore))
			{
				ActorsToIgnore.Add(HitResult.GetActor());

				goto AnotherOne;
			}
			else End = HitResult.ImpactPoint;
		}
		if (World->LineTraceSingleByChannel(HitResult, End, Start, ECC_OnlyCharacterIgnore))
		{
			ClingedClawsLocation = HitResult.ImpactPoint;
		}
		else
		{
			check(!HitResult.bBlockingHit); // Character clinged on air or some other bad

			return;
		}
		FVector NextOwnerLocation;

		FRotator NextCapsuleRotation = Capsule->GetComponentRotation();

		Start = FVector(OwnerLocation.X, OwnerLocation.Y, ClingedClawsLocation.Z - 1.0f);

		End = MoveRightValue * CapsuleRightVector * (CapsuleRadius + 10.0f) + Start;

		TArray<AActor*> EmptyArray;

		if (!UKismetSystemLibrary::CapsuleTraceSingle(World, Start, End, (CapsuleRadius - 5.0f), 0.05f, TraceTypeQuery_OnlyCharacterIgnore, false, EmptyArray, EDrawDebugTrace::None, HitResult, true, FLinearColor::Red, FLinearColor::Green, 15.0f))
		{
			Start = MoveRightValue * CapsuleRightVector * (CapsuleRadius + 1.0f) + ClingedClawsLocation + FVector(0.0f, 0.0f, 1.0f);

			End = Start + FVector(0.0f, 0.0f, -5.0f);

			if (World->LineTraceTestByChannel(Start, End, ECC_OnlyCharacterIgnore))
			{
				NextOwnerLocation = GetActorLocation() + CapsuleRightVector * MoveRightValue * ClingedMovementHorizontalSpeed / 60.0f;
			}
			else
			{
				End = ClingedClawsLocation + FVector(0.0f, 0.0f, -1.0f);

				Start = MoveRightValue * CapsuleRightVector * (CapsuleRadius * 2.5f) + End;

				if (UKismetSystemLibrary::CapsuleTraceSingle(World, Start, End, (CapsuleRadius * 0.5f), 0.05f, TraceTypeQuery_OnlyCharacterIgnore, false, EmptyArray, EDrawDebugTrace::None, HitResult, true, FLinearColor::Red, FLinearColor::Green, 15.0f))
				{
					HitResult.ImpactNormal.Z = 0.0f;

					HitResult.ImpactNormal.Normalize();

					NextOwnerLocation = HitResult.ImpactNormal * CapsuleRadius + HitResult.ImpactPoint;

					NextCapsuleRotation = (-HitResult.ImpactNormal).Rotation();

					FVector ParallelToNextLedgeVector = FRotator(0.0f, (-MoveRightValue * 90.0f), 0.0f).RotateVector(HitResult.ImpactNormal);

					NextOwnerLocation += ParallelToNextLedgeVector * CapsuleRadius;

					if (!World->LineTraceTestByChannel(NextOwnerLocation, -HitResult.ImpactNormal * (CapsuleRadius + 5.0f) + NextOwnerLocation, ECC_OnlyCharacterIgnore))
					{
						NextOwnerLocation += ParallelToNextLedgeVector * -CapsuleRadius;
					}
					NextOwnerLocation.Z = OwnerLocation.Z;
				}
			}
		}
		else
		{
			HitResult.ImpactNormal.Z = 0.0f;

			HitResult.ImpactNormal.Normalize();

			NextOwnerLocation = HitResult.ImpactNormal * CapsuleRadius + HitResult.ImpactPoint;

			NextCapsuleRotation = (-HitResult.ImpactNormal).Rotation();

			NextOwnerLocation.Z = OwnerLocation.Z;
		}
		SetActorLocation(NextOwnerLocation);

		Capsule->SetWorldRotation(NextCapsuleRotation);
	}
	else if (ActiveLadder)
	{
		SetActorLocation(GetActorLocation() + GetCapsuleComponent()->GetRightVector() * MoveRightValue * LadderMovementHorizontalSpeed / 60.0f);
	}
	else
	{
		AddMovementInput(GetActorRightVector(), MoveRightValue);
	}
}*/

void APlayableCharacter::InputUsePrimaryPressed()
{
	AbilitySystemComponent->PressInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

	AbilitySystemComponent->LocalInputConfirm();
}

void APlayableCharacter::InputUsePrimaryReleased()
{
	AbilitySystemComponent->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

	AbilitySystemComponent->LocalInputCancel();
}

void APlayableCharacter::InputUseSecondaryPressed()
{
	AbilitySystemComponent->PressInputID(static_cast<int32>(EIDAbilityInputID::UseSecondary));
}

void APlayableCharacter::InputUseSecondaryReleased()
{
	AbilitySystemComponent->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UseSecondary));
}

void APlayableCharacter::InputJumpPressed()
{
	AbilitySystemComponent->PressInputID(static_cast<int32>(EIDAbilityInputID::Jump));
}

void APlayableCharacter::InputJumpReleased()
{
	AbilitySystemComponent->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Jump));
}

void APlayableCharacter::InputCrouchPressed()
{
	AbilitySystemComponent->PressInputID(static_cast<int32>(EIDAbilityInputID::Crouch));
}

void APlayableCharacter::InputCrouchReleased()
{
	AbilitySystemComponent->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Crouch));
}

void APlayableCharacter::InputInteractPressed()
{
	AbilitySystemComponent->PressInputID(static_cast<int32>(EIDAbilityInputID::Interact));
}

void APlayableCharacter::InputInteractReleased()
{
	AbilitySystemComponent->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Interact));
}

void APlayableCharacter::InputReloadPressed()
{
	AbilitySystemComponent->PressInputID(static_cast<int32>(EIDAbilityInputID::Reload));
}

void APlayableCharacter::InputReloadReleased()
{
	AbilitySystemComponent->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Reload));
}

void APlayableCharacter::InputSprintPressed()
{
	AbilitySystemComponent->PressInputID(static_cast<int32>(EIDAbilityInputID::Sprint));
}

void APlayableCharacter::InputSprintReleased()
{
	AbilitySystemComponent->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Sprint));
}

void APlayableCharacter::InputWalkPressed()
{
	AbilitySystemComponent->PressInputID(static_cast<int32>(EIDAbilityInputID::Walk));
}

void APlayableCharacter::InputWalkReleased()
{
	AbilitySystemComponent->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Walk));
}

void APlayableCharacter::InputShovePressed()
{
	AbilitySystemComponent->PressInputID(static_cast<int32>(EIDAbilityInputID::Shove));
}

void APlayableCharacter::InputShoveReleased()
{
	AbilitySystemComponent->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Shove));
}

void APlayableCharacter::InputDropPressed()
{
	AbilitySystemComponent->PressInputID(static_cast<int32>(EIDAbilityInputID::Drop));
}

void APlayableCharacter::InputDropReleased()
{
	AbilitySystemComponent->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Drop));
}

void APlayableCharacter::InputFlashlightPressed()
{
	AbilitySystemComponent->PressInputID(static_cast<int32>(EIDAbilityInputID::Flashlight));
}

void APlayableCharacter::InputFlashlightReleased()
{
	AbilitySystemComponent->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Flashlight));
}
//~ End Input

//~ Begin AbilitySystem
UAbilitySystemComponent* APlayableCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void APlayableCharacter::SetHealth(float InNewHealth)
{
	AbilitySystemComponent->SetHealthAttribute(InNewHealth);
}

float APlayableCharacter::TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) // AActor
{
	check(HasAuthority());

	AController* TargetController = GetController();

	float AdjustedDamage = Super::TakeDamage(InDamageAmount, InDamageEvent, InEventInstigator, InDamageCauser);

	FGameplayEffectContextHandle DamageEffectContext = AbilitySystemComponent->MakeEffectContext();

	DamageEffectContext.AddSourceObject(this);

	DamageEffectContext.AddInstigator(InEventInstigator, InDamageCauser);

	IDGameState->OnCharacterReceivedDamage(TargetController, this, Cast<ACharacter>(InDamageCauser), AdjustedDamage);

	FGameplayEffectSpecHandle DamageEffectHandle = AbilitySystemComponent->MakeOutgoingSpec(IDGameState->GetClassData().DamageEffectClass, 1.0f, DamageEffectContext);

	DamageEffectHandle.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag(FName("Data.Damage")), -AdjustedDamage);

	AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*DamageEffectHandle.Data.Get());

	return AdjustedDamage;
}

void APlayableCharacter::OnStumbledTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	const bool bNewStumbled = InNewCount > 0;

	if (bNewStumbled != bStumbled)
	{
		bStumbled = bNewStumbled;

		AbilitySystemComponent->SetInventoryDisable(bStumbled);
	}
}

void APlayableCharacter::OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	const bool bNewCaptured = InNewCount > 0;

	if (bNewCaptured != bCaptured)
	{
		bCaptured = bNewCaptured;

		AbilitySystemComponent->SetInventoryDisable(bCaptured);

		if (bCaptured)
		{
			check(InNewCount == 1);

			AddForcedOutline(9);
		}
		else
		{
			RemoveForcedOutline(9);
		}
	}
}

void APlayableCharacter::OnCapturingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	const bool bNewCapturing = InNewCount > 0;

	if (bNewCapturing != bCapturing)
	{
		bCapturing = bNewCapturing;

		if (bCaptured)
		{
			check(InNewCount == 1);

			MovementComponent->SetMovementMode(EMovementMode::MOVE_None);

			GetCapsuleComponent()->SetCollisionProfileName(CapturingCapsuleCollisionProfile);

			AddForcedOutline(10);
		}
		else
		{
			MovementComponent->SetMovementMode(EMovementMode::MOVE_Walking);

			GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

			RemoveForcedOutline(10);
		}
	}
}

void APlayableCharacter::SetupDefaultGameplayEffects()
{
	check(HasAuthority());

	if (SpawnEffectClass)
	{
		FGameplayEffectSpecHandle StartupEffectHandle = AbilitySystemComponent->MakeOutgoingSpec(SpawnEffectClass, 1.0f, AbilitySystemComponent->MakeEffectContext());

		AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*StartupEffectHandle.Data.Get());
	}
}

void APlayableCharacter::OnPickupItem(const FInventoryItem& InItem)
{
	K2_OnPickupItem(InItem);
}

void APlayableCharacter::OnDropItem(const FInventoryItem& InItem)
{
	check(IDGameMode);

	if (IDGameMode->K2_ShouldSpawnItemDrop(GetActorLocation(), InItem))
	{
		K2_SpawnDropItem(InItem);
	}
}

void APlayableCharacter::OnHealthChanged(float InNewHealth)
{
	if (!IDGameState)
	{
		return;
	}
	if (InNewHealth == 0.0f)
	{
		if (HasAuthority())
		{
			if (IsIncapped() || IncapCurrentNum >= IncapMaxNum)
			{
				OnDie();
			}
			else
			{
				OnIncapped();
			}
		}
	}
	UpdateHealthBasedState();

	IDGameState->UpdateLocalTeamHUDInfo(this);
}

void APlayableCharacter::OnDie()
{
	check(HasAuthority());

	AbilitySystemComponent->CancelAllAbilities();

	AbilitySystemComponent->RemoveActiveEffects(FGameplayEffectQuery());

	AbilitySystemComponent->RemoveAllItems(true);

	check(IDGameMode);

	IDGameMode->HandlePlayerCharacterDie(this);

	IDGameState->OnCharacterDie(GetController(), this, LastHitBy ? LastHitBy->GetPawn<ACharacter>() : nullptr);
	
	OnDieDelegate.Broadcast();

	if (AIDPlayerController* OwnerPlayerController = Cast<AIDPlayerController>(Controller))
	{
		OwnerPlayerController->ChangeState(NAME_Spectating);
	}
	Destroy();
}

void APlayableCharacter::K2_SpawnDropItem_Implementation(const FInventoryItem& InItem)
{
	UGameplayFunctionLibrary::SpawnItem(this, GetActorTransform(), InItem, true, false);
}

void APlayableCharacter::OnShootCallback()
{
	if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
	{
		FVector OwnerViewDirection = Controller->GetControlRotation().Vector();

		FVector OwnerViewLocation = GetPawnViewLocation();

		TArray<AActor*> AllPawnActorArray;

		UGameplayStatics::GetAllActorsOfClass(GetWorld(), APawn::StaticClass(), AllPawnActorArray);

		FVector PawnActorLocation;

		FVector OwnerToPawnActorDirection;

		for (AActor* PawnActor : AllPawnActorArray)
		{
			PawnActorLocation = PawnActor->GetActorLocation();

			OwnerToPawnActorDirection = PawnActorLocation - OwnerViewDirection;

			OwnerToPawnActorDirection.Normalize();

			if (((OwnerToPawnActorDirection + OwnerViewDirection).Size() > 1.2f) // - Is PawnActor ahead?
			&&	FMath::PointDistToLine(PawnActorLocation, OwnerViewDirection, OwnerViewLocation) < 400.0f)
			{
				if (IsEnemy(PawnActor->GetInstigatorController()))
				{
					Analyst->AddThreatenedPawn(PawnActor->GetInstigator());
				}
			}
		}
	}
}
//~ End AbilitySystem

//~ Begin Jump
void APlayableCharacter::Jump() // ACharacter
{
	Super::Jump();


}

void APlayableCharacter::Landed(const FHitResult& InHitResult) // ACharacter
{
	Super::Landed(InHitResult);

	const FVector& LastUpdateVelocity = MovementComponent->GetLastUpdateVelocity();

	//UE_LOG(LogServer, Log, TEXT("Land VeloctyZ = %f"), LastUpdateVelocity.Z);

	float FallVelocity = -LastUpdateVelocity.Z;

	if (FallVelocity > FallShakeMinVelocity)
	{
		if (LandCameraShake && LocalViewingPlayerController)
		{
			if (AIDPlayerCameraManager* IDPlayerCameraManager = LocalViewingPlayerController->GetIDPlayerCameraManager())
			{
				// Multiple camera shakes crash bug workaround
				if (!IDPlayerCameraManager->HasAnyActiveCameraShake())
				{
					float CameraShakeScale = FMath::Clamp(FallShakeStartScale + (FallVelocity - FallShakeMinVelocity) / (FallShakeMinVelocity * FallShakeScaleMul), FallShakeMinScale, FallShakeMaxScale);

					IDPlayerCameraManager->StartCameraShake(LandCameraShake, CameraShakeScale);

					//UE_LOG(LogServer, Log, TEXT("Land CameraShakeScale = %f"), CameraShakeScale);
				}
			}
		}
	}
	if (FallVelocity > FallDamageMinVelocity)
	{
		float FallDamage = FallDamageInitial + (FallVelocity - FallDamageMinVelocity) / FallShakeMinVelocity;

		FallDamage = IDGameMode->K2_AdjustFallDamage(this, FallDamage, FallVelocity, InHitResult);

		UGameplayFunctionLibrary::ApplyPointDamage(this, this, FallDamage, FVector::UpVector, InHitResult, GetController(), UDamageType::StaticClass());

		//UE_LOG(LogServer, Log, TEXT("Land FallDamage = %f"), FallDamage);
	}
}
//~ End Jump

//~ Begin AI
//~ End AI

//~ Begin Mood
void APlayableCharacter::UpdateMoodValue()
{
	check(HasAuthority());

	float OldMoodValue = MoodValue;

	check(IDGameMode);

	MoodValue = IDGameMode->GetPlayerMoodValue(this);

	if (OldMoodValue != MoodValue)
	{
		OnMoodValueChanged.Broadcast();
	}
}

void APlayableCharacter::OnRep_MoodValue()
{
	OnMoodValueChanged.Broadcast();
}
//~ End Mood

//~ Begin GhostMode
void APlayableCharacter::SetGhostMode(const bool InValue)
{
	if (bGhostMode == InValue)
	{
		UE_LOG(LogServer, Warning, TEXT("SetGhostMode() waste call - new value equals old value, skip"));

		return;
	}
	bGhostMode = InValue;

	if (bGhostMode)
	{
		if (HasAuthority())
		{
			if (TSubclassOf<UGameplayEffect> GhostModeEffectClass = IDGameState->GetClassData().GhostModeEffectClass)
			{
				FGameplayEffectSpecHandle GhostModeEffectHandle = AbilitySystemComponent->MakeOutgoingSpec(GhostModeEffectClass, 1.0f, AbilitySystemComponent->MakeEffectContext());

				GhostModeActiveEffectHandle = AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*GhostModeEffectHandle.Data.Get());
			}
		}
		UGameplayFunctionLibrary::GetActorAllMaterialsMap(this, DefaultMaterialMap);

		UGameplayFunctionLibrary::SetActorAllMaterials(this, GhostModeMeshMaterial);

		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		check(GetCapsuleComponent()->GetCollisionProfileName() != DriverCapsuleCollisionProfile);

		GetCapsuleComponent()->SetCollisionProfileName(GhostModeCapsuleCollisionProfile);

		if (GhostModePostProcessMaterial)
		{
			check(CameraComponent->PostProcessSettings.WeightedBlendables.Array[PP_GHOST_MODE_INDEX].Object == GhostModePostProcessMaterial);

			CameraComponent->PostProcessSettings.WeightedBlendables.Array[PP_GHOST_MODE_INDEX].Weight = 1.0f;
		}
	}
	else
	{
		if (HasAuthority())
		{
			if (GhostModeActiveEffectHandle.IsValid())
			{
				AbilitySystemComponent->RemoveActiveGameplayEffect(GhostModeActiveEffectHandle);
			}
		}
		UGameplayFunctionLibrary::ApplyActorAllMaterialsMap(this, DefaultMaterialMap);

		DefaultMaterialMap.Empty();

		GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

		check(GetCapsuleComponent()->GetCollisionProfileName() != DriverCapsuleCollisionProfile);

		GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

		if (GhostModePostProcessMaterial)
		{
			check(CameraComponent->PostProcessSettings.WeightedBlendables.Array[PP_GHOST_MODE_INDEX].Object == GhostModePostProcessMaterial);

			CameraComponent->PostProcessSettings.WeightedBlendables.Array[PP_GHOST_MODE_INDEX].Weight = 0.0f;
		}
		// Update skin type if it was changed in ghost mode
		SetSkinType(SkinType);
	}
	PostGhostModeChanged();
}

void APlayableCharacter::UpdateGhostModeVisibility()
{
	if (IDGameState)
	{
		if (AIDPlayerController* LocalPlayerController = IDGameState->GetLocalPlayerController())
		{
			const FTeamIdentity& LocalPlayerTeamIdentity = LocalPlayerController->GetTeamIdentity();

			const FTeamIdentity& CharacterTeamIdentity = GetTeamIdentity();

			if (LocalPlayerTeamIdentity.TeamName != CharacterTeamIdentity.TeamName && bGhostMode)
			{
				SetActorHiddenInGame(true);
			}
			else
			{
				SetActorHiddenInGame(false);
			}
		}
	}
}

void APlayableCharacter::UpdateCanLeaveGhostMode_Implementation()
{
	const bool bOldState = bCanLeaveGhostMode;

	bCanLeaveGhostMode = false;

	if (bGhostMode && !IDGameState->IsGhostModeLocked())
	{
		if (!UGameplayFunctionLibrary::HasTeamLOS(this, FDefaultTeams::Agent, GetActorLocation(), true, true))
		{
			if (!UGameplayFunctionLibrary::IsCharacterInsideWall(this))
			{
				bCanLeaveGhostMode = true;
			}
		}
	}
	if (bCanLeaveGhostMode != bOldState)
	{
		OnCanLeaveGhostModeChanged.Broadcast();
	}
}

void APlayableCharacter::PostGhostModeChanged()
{
	UpdateGhostModeVisibility();

	OnGhostModeChanged.Broadcast();

	IDGameState->UpdateLocalTeamHUDInfo(this);
}

void APlayableCharacter::OnRep_GhostMode()
{
	SetGhostMode(bGhostMode);
}

void APlayableCharacter::OnRep_CanLeaveGhostMode()
{
	OnCanLeaveGhostModeChanged.Broadcast();
}
//~ End GhostMode

//~ Begin Outline
void APlayableCharacter::UpdateOcclusionOutlineVisibility()
{
	if (IDGameState == nullptr)
	{
		return;
	}
	if (ForcedOutlineIDArray.Num() > 0)
	{
		return;
	}
	GetMesh()->SetRenderCustomDepth(false);

	if (bTeamBasedOcclusionOutline)
	{
		if (AIDPlayerController* LocalPlayerController = IDGameState->GetLocalPlayerController())
		{
			const FTeamIdentity& LocalPlayerTeamIdentity = LocalPlayerController->GetTeamIdentity();

			const FTeamIdentity& CharacterTeamIdentity = GetTeamIdentity();

			if (IDGameState->K2_ShowTeamBasedOcclusionOutline(LocalPlayerTeamIdentity, CharacterTeamIdentity, OcclusionOutlineID))
			{
				GetMesh()->SetRenderCustomDepth(true);

				GetMesh()->SetCustomDepthStencilValue(OcclusionOutlineID);
			}
			else
			{
				GetMesh()->SetRenderCustomDepth(false);
			}
		}
	}
}

void APlayableCharacter::AddForcedOutline(int32 InID)
{
	ForcedOutlineIDArray.Add(InID);

	UpdateForcedOutline();
}

void APlayableCharacter::RemoveForcedOutline(int32 InID)
{
	if (ForcedOutlineIDArray.RemoveSingle(InID) > 0)
	{
		UpdateForcedOutline();
	}
}

void APlayableCharacter::UpdateForcedOutline()
{
	if (ForcedOutlineIDArray.Num() > 0)
	{
		GetMesh()->SetCustomDepthStencilValue(ForcedOutlineIDArray.Last());
	}
	else
	{
		UpdateOcclusionOutlineVisibility();
	}
}
//~ End Outline

//~ Begin Incap
void APlayableCharacter::OnIncapped()
{
	bUseControllerRotationYaw = false;

	GetMesh()->SetAnimInstanceClass(IncappedThirdPersonAnimClass);

	AddForcedOutline(9);

	if (HasAuthority())
	{
		bIncapped = true;

		FGameplayEffectSpecHandle IncapEffectSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(IDGameState->GetClassData().IncapEffectClass, 1.0f, AbilitySystemComponent->MakeEffectContext());

		IncapEffectHandle = AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*IncapEffectSpecHandle.Data.Get());

		const UIDAttributeSet_Character* AttributeSet = AbilitySystemComponent->GetAttributeSet<UIDAttributeSet_Character>();

		check(AttributeSet);

		AbilitySystemComponent->SetNumericAttributeBase(AttributeSet->GetMoveSpeedMulAttribute(), 0.0f);

		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		SetIncapCurrentNum(IncapCurrentNum);
	}
	RecalculateBaseEyeHeight();

	K2_OnIncapped();

	OnIncappedDelegate.Broadcast();
}

void APlayableCharacter::OnRevived()
{
	bUseControllerRotationYaw = true;

	GetMesh()->SetAnimInstanceClass(DefaultThirdPersonAnimClass);

	RemoveForcedOutline(9);

	if (HasAuthority())
	{
		bIncapped = false;

		AbilitySystemComponent->RemoveActiveGameplayEffect(IncapEffectHandle);

		FGameplayEffectSpecHandle ReviveEffectSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(IDGameState->GetClassData().ReviveEffectClass, 1.0f, AbilitySystemComponent->MakeEffectContext());

		AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*ReviveEffectSpecHandle.Data.Get());

		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}
	RecalculateBaseEyeHeight();

	//OnChangeSelectedItem();

	K2_OnRevived();

	OnRevivedDelegate.Broadcast();
}

void APlayableCharacter::SetIncapCurrentNum(int32 InNum)
{
	IncapCurrentNum = InNum;
}

void APlayableCharacter::OnRep_Incapped()
{
	if (bIncapped)
	{
		OnIncapped();
	}
	else
	{
		OnRevived();
	}
}
//~ End Incap

//~ Begin Flash
void APlayableCharacter::ApplyFlash(float InDuration)
{
	if (AIDPlayerController* OwnerPlayerController = Cast<AIDPlayerController>(Controller))
	{
		OwnerPlayerController->ClientApplyFlash(InDuration);
	}
}
//~ End Flash

//~ Begin Flashlight
void APlayableCharacter::SetFlashlightRotateToView(const bool bNewState)
{
	if (bNewState != bFlashlightRotateToView)
	{
		bFlashlightRotateToView = bNewState;

		FlashlightComponent->SetUsingAbsoluteRotation(bFlashlightRotateToView);

		if (bFlashlightRotateToView)
		{
			FlashlightRotateToViewTick(0.0f);
		}
		else
		{
			FlashlightComponent->SetRelativeRotation(FRotator::ZeroRotator);
		}
	}
}

void APlayableCharacter::FlashlightRotateToViewTick(float InDeltaTime)
{
	check(FlashlightComponent);

	FlashlightComponent->SetWorldRotation(CameraComponent->GetComponentQuat());
}
//~ Begin Flashlight
	
//~ Begin Interact
void APlayableCharacter::SetInteractData(const FInteractData& InInteractData)
{
	ReplicatedInteractData = InInteractData;

	if (AIDPlayerController* OwnerPlayerController = Cast<AIDPlayerController>(Controller))
	{
		OwnerPlayerController->OnInteractDataChanged.Broadcast(ReplicatedInteractData);
	}
}

bool APlayableCharacter::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (IsIncapped() && ReplicatedInteractData.TargetActor != this)
	{
		if (APlayableCharacter* RevivingPlayerCharacter = Cast<APlayableCharacter>(InSourceInteractInterface.GetObject()))
		{
			const UIDAttributeSet_Character* AttributeSet = AbilitySystemComponent->GetAttributeSet<UIDAttributeSet_Character>();

			check(AttributeSet);

			OutInteractDuration = ReviveTime * AttributeSet->GetInteractSpeedMul();

			return true;
		}
	}
	return false;
}

bool APlayableCharacter::TryFinishReceiveInteract(const bool bWasCancelled)
{
	if (APlayableCharacter* RevivingPlayerCharacter = Cast<APlayableCharacter>(ReplicatedInteractData.SourceActor))
	{
		if (IsIncapped())
		{
			if (!bWasCancelled)
			{
				Revive();
			}
			return true;
		}
	}
	return false;
}

void APlayableCharacter::OnRep_ReplicatedInteractData()
{
	if (AIDPlayerController* OwnerPlayerController = Cast<AIDPlayerController>(Controller))
	{
		OwnerPlayerController->OnInteractDataChanged.Broadcast(ReplicatedInteractData);
	}
}
//~ End Interact

//~ Begin Sway
/*void APlayableCharacter::SetSwayData(float InSwaySpeed, float InSwayRollSpeedMul, float InSwaySpeedRotationMul, float InSwaySpeedRollClamp, float InSwaySpeedPitchDownMul)
{
	if (InSwaySpeed > 0.0f)
	{
		SwaySpeed = InSwaySpeed;
	}
	if (InSwayRollSpeedMul > 0.0f)
	{
		SwayRollSpeedMul = InSwayRollSpeedMul;
	}
	if (InSwaySpeedRotationMul > 0.0f)
	{
		SwaySpeedRotationMul = InSwaySpeedRotationMul;
	}
	if (InSwaySpeedRollClamp > 0.0f)
	{
		SwaySpeedRollClamp = InSwaySpeedRollClamp;
	}
	if (InSwaySpeedPitchDownMul > 0.0f)
	{
		SwaySpeedPitchDownMul = InSwaySpeedPitchDownMul;
	}
}

void APlayableCharacter::FirstPersonSwayTick(float InDeltaTime)
{
	float LerpValue = FMath::Clamp(InDeltaTime * SwaySpeed, 0.0f, 1.0f);

	FRotator CurrentRotation = FirstPersonArms->GetComponentRotation();

	FRotator GoalRotation = CameraComponent->GetComponentRotation();

	GoalRotation.Yaw -= 90.0f;

	GoalRotation.Roll = -GoalRotation.Pitch;

	float DeltaYaw = (GoalRotation - CurrentRotation).Yaw;

	//UE_LOG(LogServer, Log, TEXT("DeltaYaw = %f"), DeltaYaw);

	if (DeltaYaw > 180.0f)
	{
		DeltaYaw = DeltaYaw - 360.0f;
	}
	else if (DeltaYaw < -180.0f)
	{
		DeltaYaw = DeltaYaw + 360.0f;
	}
	float DeltaRoll = GoalRotation.Roll - CurrentRotation.Roll;

	if (DeltaRoll > 0.0f)
	{
		GoalRotation.Roll += DeltaRoll * SwaySpeedPitchDownMul;
	}
	GoalRotation.Pitch = FMath::Clamp(DeltaYaw * SwayRollSpeedMul, -SwaySpeedRollClamp, SwaySpeedRollClamp);

	CurrentRotation.Pitch = GoalRotation.Pitch;

	FirstPersonArms->SetWorldRotation(FMath::RInterpTo(CurrentRotation, GoalRotation, InDeltaTime, SwaySpeed + FMath::Abs(DeltaYaw) * SwaySpeedRotationMul));
}*/
//~ End Sway

//~ Begin Vehicle
bool APlayableCharacter::TryEnterVehicle(AIDVehicle* InVehicle)
{
	check(HasAuthority());

	check(IDGameMode);

	if (ActiveVehicle)
	{
		UE_LOG(LogServer, Log, TEXT("TryEnterVehicle() %s can't enter vehicle %s because already in %s"), *GetName(), *InVehicle->GetName(), *ActiveVehicle->GetName());

		return false;
	}
	if (!IDGameMode->K2_CanCharacterEnterVehicle(this, InVehicle))
	{
		UE_LOG(LogServer, Log, TEXT("TryEnterVehicle() %s can't enter vehicle %s because gamemode prevents"), *GetName(), *InVehicle->GetName());

		return false;
	}
	ActiveVehicle = InVehicle;

	HandleEnterVehicle();

	IDGameMode->K2_OnCharacterEnterVehicle(this, ActiveVehicle);

	UE_LOG(LogServer, Log, TEXT("TryEnterVehicle() %s successfully entered vehicle %s"), *GetName(), *ActiveVehicle->GetName());

	return true;
}

bool APlayableCharacter::TryLeaveVehicle()
{
	check(HasAuthority());

	check(IDGameMode);

	if (!ActiveVehicle)
	{
		UE_LOG(LogServer, Log, TEXT("TryLeaveVehicle() %s can't leave vehicle because there's no vehicle"), *GetName());

		return false;
	}
	if (!IDGameMode->K2_CanCharacterLeaveVehicle(this, ActiveVehicle))
	{
		UE_LOG(LogServer, Log, TEXT("TryEnterVehicle() %s can't leave vehicle %s because gamemode prevents"), *GetName(), *ActiveVehicle->GetName());

		return false;
	}
	HandleLeaveVehicle();

	IDGameMode->K2_OnCharacterLeaveVehicle(this, ActiveVehicle);

	UE_LOG(LogServer, Log, TEXT("TryLeaveVehicle() %s successfully left vehicle %s"), *GetName(), *ActiveVehicle->GetName());

	ActiveVehicle = nullptr;

	return true;
}

void APlayableCharacter::HandleEnterVehicle()
{
	check(HasAuthority());

	bUseControllerRotationYaw = false;

	GetCharacterMovement()->SetMovementMode(MOVE_None);

	AbilitySystemComponent->SetLooseGameplayTagCount(FGameplayTag::RequestGameplayTag(FName("State.Driving")), 1);

	check(GetCapsuleComponent()->GetCollisionProfileName() != GhostModeCapsuleCollisionProfile);

	GetCapsuleComponent()->SetCollisionProfileName(DriverCapsuleCollisionProfile);

	const FName& AttachmentSocket = ActiveVehicle->GetDriverSeatData().AttachmentSocket;

	AttachToActor(ActiveVehicle, FAttachmentTransformRules::SnapToTargetNotIncludingScale, AttachmentSocket);

	SetActorLocation(ActiveVehicle->GetDriverAttachmentTransform().GetTranslation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));
}

void APlayableCharacter::HandleLeaveVehicle()
{
	check(HasAuthority());

	bUseControllerRotationYaw = true;

	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	AbilitySystemComponent->SetLooseGameplayTagCount(FGameplayTag::RequestGameplayTag(FName("State.Driving")), 0);

	check(GetCapsuleComponent()->GetCollisionProfileName() != GhostModeCapsuleCollisionProfile);

	GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	const FName& LeaveTeleportSocket = ActiveVehicle->GetDriverSeatData().LeaveTeleportSocket;

	const FTransform& LeaveTeleportTransform = ActiveVehicle->GetMesh()->GetSocketTransform(LeaveTeleportSocket);

	FVector TeleportLocation = LeaveTeleportTransform.GetLocation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight());

	FRotator TeleportRotation = LeaveTeleportTransform.Rotator();

	TeleportRotation.Roll = 0.0f;

	if (!TeleportTo(TeleportLocation, TeleportRotation))
	{
		TeleportTo(TeleportLocation, TeleportRotation, false, true);
	}
	if (ActiveVehicle->ShouldSetLeaveViewRotation())
	{
		Controller->SetControlRotation(TeleportRotation);
	}
}

void APlayableCharacter::OnRep_ActiveVehicle()
{
	
}
//~ End Vehicle

//~ Begin Ladder
void APlayableCharacter::OnLeaveLadder()
{
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	GetCapsuleComponent()->SetWorldRotation(FRotator(0.0f, GetControlRotation().Yaw, 0.0f));

	bUseControllerRotationYaw = true;

	SetActiveLadder(nullptr);

	EnterLadderCooldownTimeLeft = EnterLadderCooldown;
}

void APlayableCharacter::OnRep_ActiveLadder()
{

}
//~ End Ladder

//~ Begin Parkour
void APlayableCharacter::OnEndCling()
{
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	GetCapsuleComponent()->SetWorldRotation(FRotator(0.0f, GetControlRotation().Yaw, 0.0f));

	bUseControllerRotationYaw = true;

	bActiveCling = false;
}

void APlayableCharacter::OnRep_ActiveCling()
{

}
//~ End Parkour

//~ Begin Skin
void APlayableCharacter::SetSkinType(ECharacterSkinType InType)
{
	if (const FPrimitiveMaterialData* SkinMaterialData = SkinMaterialDataMap.Find(InType))
	{
		if (!IsInGhostMode())
		{
			UGameplayFunctionLibrary::ApplyPrimitiveMaterialData(GetMesh(), *SkinMaterialData);
		}
	}
}

void APlayableCharacter::UpdateSkinTypeFromLevelScriptActor()
{
	if (SkinMaterialDataMap.Num())
	{
		AIDLevelScriptActor* IDLevelScriptActor = Cast<AIDLevelScriptActor>(GetWorld()->GetLevelScriptActor());

		check(IDLevelScriptActor);
		
		SetSkinType(IDLevelScriptActor->K2_GetCharacterSkinType(this));
	}
}

void APlayableCharacter::OnRep_SkinType()
{
	SetSkinType(SkinType);
}
//~ End Skin
