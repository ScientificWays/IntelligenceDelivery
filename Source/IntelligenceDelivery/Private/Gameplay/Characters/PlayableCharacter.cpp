// Scientific Ways

#include "Gameplay/Characters/PlayableCharacter.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/Types_NPC.h"
#include "Gameplay/IDVehicle.h"
#include "Gameplay/AI/IDCrowdManager.h"
#include "Gameplay/Characters/IDCMC_Base.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"
#include "Gameplay/Characters/FirstPersonMeshComponent.h"
#include "Gameplay/AbilitySystem/IDAttributeSet_Character.h"
#include "Gameplay/Characters/FirstPersonSpringArmComponent.h"

#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"

//#include "Assets/MapDataAsset.h"

#include "Camera/IDPlayerCameraManager.h"

//#include "Procedural/GeneratedDetailActor.h"

#define PP_GHOST_MODE_INDEX		0

APlayableCharacter::APlayableCharacter(const FObjectInitializer& InObjectInitializer)
{
	CharacterType = TEXT("GenericPlayable");

	NavigationInvokerComponent->SetGenerationRadii(10000.0f, 12000.0f);

	GetThirdPersonMesh()->bCastHiddenShadow = true;
	GetThirdPersonMesh()->SetOwnerNoSee(true);
	GetThirdPersonMesh()->bRenderCustomDepth = true;

	OcclusionOutlineID = 1;
	GetThirdPersonMesh()->CustomDepthStencilValue = OcclusionOutlineID;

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

	FirstPersonMesh = CreateDefaultSubobject<UFirstPersonMeshComponent>(TEXT("FirstPersonMesh"));
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->bCastDynamicShadow = false;
	FirstPersonMesh->CastShadow = false;
	FirstPersonMesh->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, 0.0f), FRotator(0.0f, -90.0f, 0.0f));
	FirstPersonMesh->SetupAttachment(FirstPersonSpringArm);

	FirstPersonLegsMesh = CreateDefaultSubobject<UFirstPersonMeshComponent>(TEXT("FirstPersonLegsMesh"));
	FirstPersonLegsMesh->SetOnlyOwnerSee(true);
	FirstPersonLegsMesh->bCastDynamicShadow = false;
	FirstPersonLegsMesh->CastShadow = false;
	FirstPersonLegsMesh->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, 0.0f), FRotator(0.0f, -90.0f, 0.0f));
	FirstPersonLegsMesh->SetupAttachment(GetCapsuleComponent());

	FirstPersonLegsOffset = FVector(-32.0f, 0.0f, 0.0f);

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
	FlashlightComponent->SetupAttachment(GetThirdPersonMesh(), TEXT("FlashlightAttachment"));

	bSpawnInGhostMode = false;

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
	FirstPersonMesh->SetUsingAbsoluteRotation(true);*/

	LandShakeMinVelocity = 400.0f;
	LandShakeStartScale = 0.25f;
	LandShakeScaleMul = 2.0f;
	LandShakeMinScale = 0.0f;
	LandShakeMaxScale = 2.0f;

	UpdateThreatenedPawnArrayScriptDelegate.BindUFunction(this, TEXT("UpdateThreatenedPawnArray"));
	CharacterASC->OnShootDelegate.Add(UpdateThreatenedPawnArrayScriptDelegate);
}

//~ Begin Editor
#if WITH_EDITOR
void APlayableCharacter::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(APlayableCharacter, DefaultThirdPersonAnimClass))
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

//~ Begin Mood
	DOREPLIFETIME(APlayableCharacter, MoodValue);
//~ End Mood
	
//~ Begin GhostMode
	DOREPLIFETIME(APlayableCharacter, bGhostMode);
	DOREPLIFETIME(APlayableCharacter, bCanLeaveGhostMode);
//~ End GhostMode

//~ Begin Incap
	DOREPLIFETIME(APlayableCharacter, CurrentIncapNum);
	DOREPLIFETIME(APlayableCharacter, bIncapped);
//~ End Incap
}

void APlayableCharacter::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);

	//DefaultThirdPersonAnimClass = Cast<UIDAnimInstance_ThirdPerson>(GetThirdPersonMesh()->GetAnimClass());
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
	if (UIDAnimInstance_ThirdPerson* FirstPersonLegsAnimInstance = GetFirstPersonLegsAnimInstance())
	{
		FirstPersonLegsAnimInstance->SetHideUpperBody(true);
	}
	CharacterASC->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag(FName("State.Aiming")), EGameplayTagEventType::NewOrRemoved).AddUObject<UFirstPersonSpringArmComponent>(FirstPersonSpringArm, &UFirstPersonSpringArmComponent::OnAimingTagChanged);
}

void APlayableCharacter::BeginPlay() // AActor
{
	Super::BeginPlay();

	check(GetCapsuleComponent()->GetCollisionProfileName() == DefaultCapsuleCollisionProfile);

	if (HasAuthority())
	{
		SetGhostMode(bSpawnInGhostMode);
	}
	else
	{
		//OnChangeSelectedItem();
	}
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
	if (IsLocallyViewedFirstPerson())
	{
		//FirstPersonSwayTick(InDeltaTime);
	}
}

void APlayableCharacter::Destroyed() // AActor
{
	//GetWorldTimerManager().ClearTimer(RespawnDelayHandle);

	Super::Destroyed();
}
//~ End Initialize

//~ Begin Commands
void APlayableCharacter::Give(FName InItemName)
{
	CharacterASC->ServerTryGiveItem({ InItemName, UGameplayFunctionLibrary::GetExtraDataForItem(this, InItemName) });
}

void APlayableCharacter::Spawn(FName InCharacterType, FName InClassName, FName InCharacterTeam)
{
	if (IDGameMode == nullptr)
	{
		return;
	}
	FVector SpawnLocation = FVector::ZeroVector;

	FHitResult TraceHitResult;

	FVector TraceStart, TraceEnd;

	FRotator PawnRotation;

	GetActorEyesViewPoint(TraceStart, PawnRotation);

	TraceEnd = TraceStart + (PawnRotation.Vector() * 1000.0f);

	TArray<AActor*> TraceFilter = { this };

	EDrawDebugTrace::Type DrawDebugTraceType = EDrawDebugTrace::ForDuration;

	if (UKismetSystemLibrary::CapsuleTraceSingle(this, TraceStart, TraceEnd, 34.0f, 90.0f, ETraceTypeQuery::TraceTypeQuery1, false, TraceFilter, DrawDebugTraceType, TraceHitResult, true, FLinearColor::Blue, FLinearColor::Red, 10.0f))
	{
		SpawnLocation = TraceHitResult.Location;
	}
	else
	{
		return;
	}
	if (InCharacterType == TEXT("Player")
		|| InCharacterType == TEXT("PC")
		|| InCharacterType == TEXT("Playable")
		|| InCharacterType == TEXT("PlayableCharacter")
		|| InCharacterType == TEXT("Agent")
		|| InCharacterType == TEXT("Interceptor"))
	{
		if (const UDataTable* DataTable = IDGameState->GetClassData().CharacterClassDataTable)
		{
			const FCharacterClassData* ClassData = DataTable->FindRow<FCharacterClassData>(InClassName, FString());

			APlayableCharacter* SpawnedCharacter = IDGameMode->SpawnNewPlayerCharacter(ClassData->PlayerCharacterClass, InCharacterTeam.IsNone() ? FDefaultTeams::None : InCharacterTeam, FString(), true, SpawnLocation, FRotator::ZeroRotator);

			if (SpawnedCharacter->IsInGhostMode())
			{
				SpawnedCharacter->SetGhostMode(false);
			}
		}
	}
	else if (InCharacterType == TEXT("NPC")
		|| InCharacterType == TEXT("NonPlayable")
		|| InCharacterType == TEXT("NonPlayableCharacter"))
	{
		if (const UDataTable* NPCTypeDataTable = IDGameState->GetClassData().NPCTypeDataTable)
		{
			if (const FNPCTypeData* NPCData = NPCTypeDataTable->FindRow<FNPCTypeData>(InClassName, FString()))
			{
				IDGameMode->SpawnNPC(InClassName, SpawnLocation, FRotator::ZeroRotator);
			}
		}
	}
}

void APlayableCharacter::SpawnSquad(FName InSquadType, int32 InSquadSize, FName InSpawnPointTag, int32 InMaxSpawnPoints)
{
	if (IDGameMode == nullptr)
	{
		return;
	}
	IDGameMode->SpawnNPCSquad(InSquadType, InSquadSize, { InSpawnPointTag }, InMaxSpawnPoints);
}
//~ End Commands

//~ Begin Interact
void APlayableCharacter::SetInteractData(const FInteractData& InInteractData)
{
	Super::SetInteractData(InInteractData);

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
			const UIDAttributeSet_Character* AttributeSet = CharacterASC->GetAttributeSet<UIDAttributeSet_Character>();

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

void APlayableCharacter::OnRep_ReplicatedInteractData() // AIDCharacter_Base
{
	Super::OnRep_ReplicatedInteractData();

	if (AIDPlayerController* OwnerPlayerController = Cast<AIDPlayerController>(Controller))
	{
		OwnerPlayerController->OnInteractDataChanged.Broadcast(ReplicatedInteractData);
	}
}
//~ End Interact

//~ Begin Team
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
void APlayableCharacter::PossessedBy(AController* InController) // APawn
{
	Super::PossessedBy(InController);

	if (CrowdManager)
	{
		if (BotController)
		{
			CrowdManager->UnregisterAgent(this);
		}
		else
		{
			CrowdManager->RegisterAgent(this);
		}
	}
}
//~ End Controller

//~ Begin View
FVector APlayableCharacter::GetPawnViewLocation() const // APawn
{
	return CameraComponent->GetComponentLocation();
}

void APlayableCharacter::BecomeViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::BecomeViewTarget(InPlayerController);

	if (InPlayerController->IsLocalController())
	{
		LocalViewingPlayerController = Cast<AIDPlayerController>(InPlayerController);
	}
	check(GetThirdPersonMesh());
	GetThirdPersonMesh()->AddRelativeLocation(FirstPersonLegsOffset);

	check(FirstPersonLegsMesh);
	FirstPersonLegsMesh->AddRelativeLocation(FirstPersonLegsOffset);

	check(CharacterASC);
	CharacterASC->NotifyBecomeViewTarget(InPlayerController);
}

void APlayableCharacter::EndViewTarget(APlayerController* InPlayerController) // AActor
{
	if (InPlayerController == LocalViewingPlayerController)
	{
		LocalViewingPlayerController = nullptr;
	}
	check(GetThirdPersonMesh());
	GetThirdPersonMesh()->AddRelativeLocation(-FirstPersonLegsOffset);

	check(FirstPersonLegsMesh);
	FirstPersonLegsMesh->AddRelativeLocation(-FirstPersonLegsOffset);

	check(CharacterASC);
	CharacterASC->NotifyEndViewTarget(InPlayerController);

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
	if (ItemSwitchScrollAction && CharacterASC)
	{
		EnhancedInputComponent->BindAction<UIDASC_Character>(ItemSwitchScrollAction, ETriggerEvent::Triggered, CharacterASC, &UIDASC_Character::InputItemSwitchScroll);
	}
	if (ItemSwitchDirectAction && CharacterASC)
	{
		EnhancedInputComponent->BindAction<UIDASC_Character>(ItemSwitchDirectAction, ETriggerEvent::Started, CharacterASC, &UIDASC_Character::InputItemSwitchDirect);
	}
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

	if (ActiveVehicle)
	{
		ActiveVehicle->SetVehicleInput(MoveForwardValue, MoveRightValue);
	}
	else if (IsOnLadder())
	{
		BaseCMC->SetLadderInput(MoveForwardValue, MoveRightValue);
	}
	else if (IsClinging())
	{
		BaseCMC->SetClingInput(MoveForwardValue, MoveRightValue);
	}
	else
	{
		AddMovementInput(GetActorForwardVector() * MoveForwardValue + GetActorRightVector() * MoveRightValue);
	}
	if (MoveForwardValue > 0.0f)
	{
		OnForwardInputPressedDelegate.Broadcast();
	}
	else if (MoveForwardValue < 0.0f)
	{
		OnBackwardInputPressedDelegate.Broadcast();
	}
	if (MoveRightValue > 0.0f)
	{
		OnRightInputPressedDelegate.Broadcast();
	}
	else if (MoveRightValue < 0.0f)
	{
		OnLeftInputPressedDelegate.Broadcast();
	}
}

void APlayableCharacter::InputUsePrimaryPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

	CharacterASC->LocalInputConfirm();
}

void APlayableCharacter::InputUsePrimaryReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

	CharacterASC->LocalInputCancel();
}

void APlayableCharacter::InputUseSecondaryPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UseSecondary));
}

void APlayableCharacter::InputUseSecondaryReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UseSecondary));
}

void APlayableCharacter::InputJumpPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Jump));

	OnJumpInputPressedDelegate.Broadcast();
}

void APlayableCharacter::InputJumpReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Jump));
}

void APlayableCharacter::InputCrouchPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Crouch));
}

void APlayableCharacter::InputCrouchReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Crouch));
}

void APlayableCharacter::InputInteractPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Interact));
}

void APlayableCharacter::InputInteractReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Interact));
}

void APlayableCharacter::InputReloadPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Reload));
}

void APlayableCharacter::InputReloadReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Reload));
}

void APlayableCharacter::InputSprintPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Sprint));
}

void APlayableCharacter::InputSprintReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Sprint));
}

void APlayableCharacter::InputWalkPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Walk));
}

void APlayableCharacter::InputWalkReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Walk));
}

void APlayableCharacter::InputShovePressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Shove));
}

void APlayableCharacter::InputShoveReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Shove));
}

void APlayableCharacter::InputDropPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Drop));
}

void APlayableCharacter::InputDropReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Drop));
}

void APlayableCharacter::InputFlashlightPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Flashlight));
}

void APlayableCharacter::InputFlashlightReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Flashlight));
}
//~ End Input

//~ Begin AbilitySystem
void APlayableCharacter::OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	Super::OnCapturedTagChanged(InCallbackTag, InNewCount);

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

void APlayableCharacter::OnCapturingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	Super::OnCapturingTagChanged(InCallbackTag, InNewCount);

	if (bCaptured)
	{
		check(InNewCount == 1);

		AddForcedOutline(10);
	}
	else
	{
		RemoveForcedOutline(10);
	}
}

void APlayableCharacter::UpdateThreatenedPawnArray()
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

//~ Begin Health
void APlayableCharacter::OnHealthChanged(float InNewHealth) // AIDCharacter_Base
{
	if (!IDGameState)
	{
		return;
	}
	if (InNewHealth == 0.0f)
	{
		if (HasAuthority())
		{
			if (IsIncapped() || CurrentIncapNum >= IncapMaxNum)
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

void APlayableCharacter::OnDie() // AIDCharacter_Base
{
	check(HasAuthority() && IDGameMode);

	IDGameMode->HandlePlayerCharacterDie(this);

	Super::OnDie();
}
//~ End Health

//~ Begin Jump
void APlayableCharacter::Landed(const FHitResult& InHitResult) // ACharacter
{
	Super::Landed(InHitResult);

	const FVector& LastUpdateVelocity = BaseCMC->GetLastUpdateVelocity();

	//UE_LOG(LogServer, Log, TEXT("Land VeloctyZ = %f"), LastUpdateVelocity.Z);

	float FallVelocity = -LastUpdateVelocity.Z;

	if (FallVelocity > LandShakeMinVelocity)
	{
		if (LandCameraShake && LocalViewingPlayerController)
		{
			if (AIDPlayerCameraManager* IDPlayerCameraManager = LocalViewingPlayerController->GetIDPlayerCameraManager())
			{
				// Multiple camera shakes crash bug workaround
				if (!IDPlayerCameraManager->HasAnyActiveCameraShake())
				{
					float CameraShakeScale = FMath::Clamp(LandShakeStartScale + (FallVelocity - LandShakeMinVelocity) / (LandShakeMinVelocity * LandShakeScaleMul), LandShakeMinScale, LandShakeMaxScale);

					IDPlayerCameraManager->StartCameraShake(LandCameraShake, CameraShakeScale);

					//UE_LOG(LogServer, Log, TEXT("Land CameraShakeScale = %f"), CameraShakeScale);
				}
			}
		}
	}
}
//~ End Jump

//~ Begin Skin
void APlayableCharacter::SetSkinType(ECharacterSkinType InType)
{
	if (!IsInGhostMode())
	{
		Super::SetSkinType(InType);
	}
}
//~ End Skin

//~ Begin Animation
UIDAnimInstance_ThirdPerson* APlayableCharacter::GetFirstPersonLegsAnimInstance() const
{
	return GetFirstPersonLegsMesh() ? Cast<UIDAnimInstance_ThirdPerson>(GetFirstPersonLegsMesh()->GetAnimInstance()) : nullptr;
}
//~ Begin Animation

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
				FGameplayEffectSpecHandle GhostModeEffectHandle = CharacterASC->MakeOutgoingSpec(GhostModeEffectClass, 1.0f, CharacterASC->MakeEffectContext());

				GhostModeActiveEffectHandle = CharacterASC->ApplyGameplayEffectSpecToSelf(*GhostModeEffectHandle.Data.Get());
			}
		}
		UGameplayFunctionLibrary::GetActorAllMaterialsMap(this, DefaultMaterialMap);

		UGameplayFunctionLibrary::SetActorAllMaterials(this, GhostModeMeshMaterial);

		GetThirdPersonMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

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
				CharacterASC->RemoveActiveGameplayEffect(GhostModeActiveEffectHandle);
			}
		}
		UGameplayFunctionLibrary::ApplyActorAllMaterialsMap(this, DefaultMaterialMap);

		DefaultMaterialMap.Empty();

		GetThirdPersonMesh()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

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
	GetThirdPersonMesh()->SetRenderCustomDepth(false);

	if (bTeamBasedOcclusionOutline)
	{
		if (AIDPlayerController* LocalPlayerController = IDGameState->GetLocalPlayerController())
		{
			const FTeamIdentity& LocalPlayerTeamIdentity = LocalPlayerController->GetTeamIdentity();

			const FTeamIdentity& CharacterTeamIdentity = GetTeamIdentity();

			if (IDGameState->K2_GetTeamBasedOcclusionOutline(LocalPlayerTeamIdentity, CharacterTeamIdentity, OcclusionOutlineID))
			{
				GetThirdPersonMesh()->SetRenderCustomDepth(true);

				GetThirdPersonMesh()->SetCustomDepthStencilValue(OcclusionOutlineID);
			}
			else
			{
				GetThirdPersonMesh()->SetRenderCustomDepth(false);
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
		GetThirdPersonMesh()->SetCustomDepthStencilValue(ForcedOutlineIDArray.Last());
	}
	else
	{
		UpdateOcclusionOutlineVisibility();
	}
}
//~ End Outline

//~ Begin Incap
void APlayableCharacter::SetCurrentIncapNum(int32 InNum)
{
	CurrentIncapNum = InNum;
}

void APlayableCharacter::OnIncapped()
{
	bUseControllerRotationYaw = false;

	GetThirdPersonMesh()->SetAnimInstanceClass(IncappedThirdPersonAnimClass);

	AddForcedOutline(9);

	if (HasAuthority())
	{
		bIncapped = true;

		FGameplayEffectSpecHandle IncapEffectSpecHandle = CharacterASC->MakeOutgoingSpec(IDGameState->GetClassData().IncapEffectClass, 1.0f, CharacterASC->MakeEffectContext());

		IncapEffectHandle = CharacterASC->ApplyGameplayEffectSpecToSelf(*IncapEffectSpecHandle.Data.Get());

		const UIDAttributeSet_Character* AttributeSet = CharacterASC->GetAttributeSet<UIDAttributeSet_Character>();

		check(AttributeSet);

		CharacterASC->SetNumericAttributeBase(AttributeSet->GetMoveSpeedMulAttribute(), 0.0f);

		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		SetCurrentIncapNum(CurrentIncapNum);
	}
	RecalculateBaseEyeHeight();

	K2_OnIncapped();

	OnIncappedDelegate.Broadcast();
}

void APlayableCharacter::OnRevived()
{
	bUseControllerRotationYaw = true;

	GetThirdPersonMesh()->SetAnimInstanceClass(DefaultThirdPersonAnimClass);

	RemoveForcedOutline(9);

	if (HasAuthority())
	{
		bIncapped = false;

		CharacterASC->RemoveActiveGameplayEffect(IncapEffectHandle);

		FGameplayEffectSpecHandle ReviveEffectSpecHandle = CharacterASC->MakeOutgoingSpec(IDGameState->GetClassData().ReviveEffectClass, 1.0f, CharacterASC->MakeEffectContext());

		CharacterASC->ApplyGameplayEffectSpecToSelf(*ReviveEffectSpecHandle.Data.Get());

		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}
	RecalculateBaseEyeHeight();

	//OnChangeSelectedItem();

	K2_OnRevived();

	OnRevivedDelegate.Broadcast();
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
	Super::ApplyFlash(InDuration);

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

	FRotator CurrentRotation = FirstPersonMesh->GetComponentRotation();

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

	FirstPersonMesh->SetWorldRotation(FMath::RInterpTo(CurrentRotation, GoalRotation, InDeltaTime, SwaySpeed + FMath::Abs(DeltaYaw) * SwaySpeedRotationMul));
}*/
//~ End Sway
