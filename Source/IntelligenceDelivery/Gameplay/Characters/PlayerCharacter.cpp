// Scientific Ways

#include "Gameplay/Characters/PlayerCharacter.h"

#include "AI/IDCrowdManager.h"

#include "Animation/AnimationFunctionLibrary.h"
#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"

#include "Camera/IDPlayerCameraManager.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/Types_NPC.h"
#include "Gameplay/IDVehicle.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/IDCMC_Base.h"
#include "Gameplay/Characters/NonPlayerCharacter.h"
#include "Gameplay/Characters/FirstPersonMeshComponent.h"
#include "Gameplay/Characters/FirstPersonSpringArmComponent.h"

#include "GAS/IDGameplayTags.h"
#include "GAS/IDASC_Character.h"
#include "GAS/IDAttributeSet_Character.h"

#include "Mapping/MappingFunctionLibrary.h"

#include "Widgets/IDWidgetSubsystem.h"

#define PP_GHOST_MODE_INDEX		0

APlayerCharacter::APlayerCharacter(const FObjectInitializer& InObjectInitializer)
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
	FirstPersonLegsMesh->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, 0.0f), FRotator(0.0f, 0.0f, 0.0f));
	FirstPersonLegsMesh->SetupAttachment(GetThirdPersonMesh());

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
void APlayerCharacter::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, DefaultThirdPersonAnimClass))
		{
			
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void APlayerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

//~ Begin Mood
	DOREPLIFETIME_CONDITION(ThisClass, MoodValue, ELifetimeCondition::COND_AutonomousOnly);
//~ End Mood
	
//~ Begin GhostMode
	DOREPLIFETIME_CONDITION(ThisClass, bCanLeaveGhostMode, ELifetimeCondition::COND_AutonomousOnly);
//~ End GhostMode

//~ Begin Incap
	DOREPLIFETIME(ThisClass, CurrentIncapNum);
	DOREPLIFETIME(ThisClass, bIncapped);
//~ End Incap
}

void APlayerCharacter::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);

	//DefaultThirdPersonAnimClass = Cast<UIDAnimInstance_ThirdPerson>(GetThirdPersonMesh()->GetAnimClass());
}

void APlayerCharacter::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	UAnimationFunctionLibrary::SetCharacterDefaultStaticAnimationData(this, DefaultFirstPersonStaticAnimationData, DefaultThirdPersonStaticAnimationData, true);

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
	CharacterASC->RegisterGameplayTagEvent(FIDGameplayTags::Get().State_Aiming, EGameplayTagEventType::NewOrRemoved).AddUObject<UFirstPersonSpringArmComponent>(FirstPersonSpringArm, &UFirstPersonSpringArmComponent::OnAimingTagChanged);

	CharacterASC->RegisterGameplayTagEvent(FIDGameplayTags::Get().State_Ghost, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnGhostModeTagChanged);
}

void APlayerCharacter::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		check(GetCapsuleComponent()->GetCollisionProfileName() == DefaultCapsuleCollisionProfile);

		if (bSpawnInGhostMode)
		{
			ApplyGhostModeEffect();
		}
	}
	UIDWidgetSubsystem::NotifyPlayerInfoChanged();
}

void APlayerCharacter::Tick(float InDeltaTime) // AActor
{
	Super::Tick(InDeltaTime);

	if (IsLocallyViewedFirstPerson())
	{
		//FirstPersonSwayTick(InDeltaTime);
	}
}

void APlayerCharacter::Destroyed() // AActor
{
	//GetWorldTimerManager().ClearTimer(RespawnDelayHandle);

	Super::Destroyed();
}

void APlayerCharacter::OnRep_PlayerState()  // APawn
{
	Super::OnRep_PlayerState();
}
//~ End Initialize

//~ Begin Commands
void APlayerCharacter::Give(FName InItemName)
{
	Server_Give(InItemName);
}

void APlayerCharacter::Spawn(FName InClassName, FName InTeam)
{
	Server_Spawn(InClassName, InTeam);
}

void APlayerCharacter::SpawnSquad(FName InNPCClass, int32 InSquadSize, FName InSpawnPointTag, int32 InMaxSpawnPoints)
{
	Server_SpawnSquad(InNPCClass, InSquadSize, InSpawnPointTag, InMaxSpawnPoints);
}

void APlayerCharacter::DebugTeleport(FName InTeleportLabel, FName InOptions)
{
	Server_DebugTeleport(InTeleportLabel, InOptions);
}

void APlayerCharacter::Server_Give_Implementation(FName InItemName)
{
	bool bSuccess = CharacterASC->TryGiveItem({ InItemName, UGameplayFunctionLibrary::GetExtraDataForItem(this, InItemName) });

	if (!bSuccess)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("Give: can't give item %s!"), *InItemName.ToString()));
	}
}

void APlayerCharacter::Server_Spawn_Implementation(FName InClassName, FName InTeam)
{
	if (IDGameMode == nullptr)
	{
		return;
	}
	FVector SpawnLocation = FVector::ZeroVector;

	FVector TraceStart, TraceEnd;
	FRotator PawnRotation;
	GetActorEyesViewPoint(TraceStart, PawnRotation);

	TraceEnd = TraceStart + (PawnRotation.Vector() * 1000.0f);

	FHitResult TraceHitResult;
	TArray<AActor*> TraceFilter = { this };
	EDrawDebugTrace::Type DrawDebugTraceType = EDrawDebugTrace::ForDuration;
	if (UKismetSystemLibrary::CapsuleTraceSingle(this, TraceStart, TraceEnd, 34.0f, 90.0f, ETraceTypeQuery::TraceTypeQuery1, false, TraceFilter, DrawDebugTraceType, TraceHitResult, true, FLinearColor::Blue, FLinearColor::Red, 10.0f))
	{
		SpawnLocation = TraceHitResult.Location;
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Spawn: Could not find spawn location!"));
		return;
	}
	if (const UDataTable* DataTable = IDGameState->GetClassData().CharacterClassDataTable)
	{
		if (const FCharacterClassData* ClassData = DataTable->FindRow<FCharacterClassData>(InClassName, FString()))
		{
			if (TSubclassOf<APlayerCharacter> PlayerCharacterClass = *ClassData->CharacterClass)
			{
				APlayerCharacter* SpawnedCharacter = IDGameMode->SpawnNewPlayerCharacter(PlayerCharacterClass, InTeam, FString(), true, SpawnLocation, FRotator::ZeroRotator);

				if (SpawnedCharacter->IsInGhostMode())
				{
					SpawnedCharacter->RemoveGhostModeEffect();
				}
			}
			else if (TSubclassOf<ANonPlayerCharacter> NPCClass = *ClassData->CharacterClass)
			{
				bool bSuccess = IDGameMode->SpawnNPC(NPCClass, SpawnLocation, FRotator::ZeroRotator);

				if (!bSuccess)
				{
					GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Spawn: IDGameMode->SpawnNPC() failed!"));
				}
			}
			else
			{
				GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Spawn: Bad class data - is not APlayerCharacter or ANonPlayerCharacter!"));
			}
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Spawn: Class not found in class data table!"));
		}
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Spawn: GameState does not have character class data table!"));
	}
}

void APlayerCharacter::Server_SpawnSquad_Implementation(FName InNPCClass, int32 InSquadSize, FName InSpawnPointTag, int32 InMaxSpawnPoints)
{
	if (IDGameMode == nullptr)
	{
		return;
	}
	IDGameMode->SpawnNPCSquad(InNPCClass, InSquadSize, { InSpawnPointTag }, InMaxSpawnPoints);
}

void APlayerCharacter::Server_DebugTeleport_Implementation(FName InTeleportLabel, FName InOptions)
{
	TArray<APawn*> TargetPawnArray;

	if (InOptions == TEXT("All"))
	{
		for (TActorIterator<APawn> SamplePawn(GetWorld()); SamplePawn; ++SamplePawn)
		{
			TargetPawnArray.Add(*SamplePawn);
		}
	}
	else
	{
		TargetPawnArray.Add(this);
	}
	UMappingFunctionLibrary::TeleportPawnsToDebugPointTeleportByLabel(this, InTeleportLabel, TargetPawnArray);
}
//~ End Commands

//~ Begin Interact
void APlayerCharacter::SetInteractData(const FInteractData& InInteractData)
{
	Super::SetInteractData(InInteractData);

	
}

bool APlayerCharacter::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (IsIncapped() && ReplicatedInteractData.TargetActor != this)
	{
		if (APlayerCharacter* RevivingPlayerCharacter = Cast<APlayerCharacter>(InSourceInteractInterface.GetObject()))
		{
			const UIDAttributeSet_Character* RevivingAttributeSet = RevivingPlayerCharacter->GetCharacterASC()->GetAttributeSet<UIDAttributeSet_Character>();
			check(RevivingAttributeSet);

			OutInteractDuration = ReviveTime * RevivingAttributeSet->GetInteractSpeedMul();

			return true;
		}
	}
	return false;
}

bool APlayerCharacter::TryFinishReceiveInteract(const bool bWasCancelled)
{
	if (APlayerCharacter* RevivingPlayerCharacter = Cast<APlayerCharacter>(ReplicatedInteractData.SourceActor))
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

void APlayerCharacter::OnRep_ReplicatedInteractData() // AIDCharacter_Base
{
	Super::OnRep_ReplicatedInteractData();

	
}
//~ End Interact

//~ Begin Team
void APlayerCharacter::UpdateLocalTeamBasedData()
{
	UpdateGhostModeVisibility();
	UpdateOcclusionOutlineVisibility();
}
//~ End Team

//~ Begin Pawn
void APlayerCharacter::RecalculateBaseEyeHeight() // APawn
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
void APlayerCharacter::PossessedBy(AController* InController) // APawn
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
void APlayerCharacter::UpdateViewingPlayerAimingState(AIDPlayerController* InIDPlayerController)
{
	if (InIDPlayerController == nullptr || !InIDPlayerController->IsLocalController())
	{
		return;
	}
	const FFirearmData& RelevantFirearmData = CharacterASC->GetRelevantFirearmData();

	if (CharacterASC->GetGameplayTagCount(FIDGameplayTags::Get().State_Aiming) && LocalViewingPlayerSet.Contains(InIDPlayerController))
	{
		InIDPlayerController->EnableCameraAimModifier(RelevantFirearmData);
		MouseInputScale = RelevantFirearmData.bUseScopeMaterial ? (1.0f / FMath::Pow(90.0f / RelevantFirearmData.ScopeFOV, 0.5f)) : (1.0f - 1.0f / RelevantFirearmData.AimZoomMagnification);
	}
	else
	{
		InIDPlayerController->DisableCameraAimModifier(RelevantFirearmData);
		MouseInputScale = 1.0f;
	}
}

FVector APlayerCharacter::GetPawnViewLocation() const // APawn
{
	check(CameraComponent);
	return CameraComponent->GetComponentLocation();
}

void APlayerCharacter::BecomeViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::BecomeViewTarget(InPlayerController);

	if (AIDPlayerController* LocalViewingPlayer = Cast<AIDPlayerController>(InPlayerController))
	{
		LocalViewingPlayerSet.Add(LocalViewingPlayer);

		UpdateViewingPlayerAimingState(LocalViewingPlayer);

		if (LocalViewingPlayerSet.Num() == 1)
		{
			check(GetThirdPersonMesh());
			GetThirdPersonMesh()->AddRelativeLocation(FirstPersonLegsOffset);

			//check(FirstPersonLegsMesh);
			//FirstPersonLegsMesh->AddRelativeLocation(FirstPersonLegsOffset);
		}
	}
}

void APlayerCharacter::EndViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::EndViewTarget(InPlayerController);

	if (AIDPlayerController* LocalViewingPlayer = Cast<AIDPlayerController>(InPlayerController))
	{
		LocalViewingPlayerSet.Remove(LocalViewingPlayer);

		UpdateViewingPlayerAimingState(LocalViewingPlayer);

		if (LocalViewingPlayerSet.Num() == 0)
		{
			check(GetThirdPersonMesh());
			GetThirdPersonMesh()->AddRelativeLocation(-FirstPersonLegsOffset);

			//check(FirstPersonLegsMesh);
			//FirstPersonLegsMesh->AddRelativeLocation(-FirstPersonLegsOffset);
		}
	}
}
//~ End View

//~ Begin Input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* InInputComponent) // APawn
{
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InInputComponent);
	check(EnhancedInputComponent);

	check(ControllerPitchYawAction);
	EnhancedInputComponent->BindAction(ControllerPitchYawAction, ETriggerEvent::Triggered, this, &APlayerCharacter::InputControllerPitchYaw);
	
	check(HorizontalMovementAction);
	EnhancedInputComponent->BindAction(HorizontalMovementAction, ETriggerEvent::Triggered, this, &APlayerCharacter::InputHorizontalMovement);
	
	if (UsePrimaryAction)
	{
		EnhancedInputComponent->BindAction(UsePrimaryAction, ETriggerEvent::Started, this, &APlayerCharacter::InputUsePrimaryPressed);
		EnhancedInputComponent->BindAction(UsePrimaryAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputUsePrimaryReleased);
	}
	if (UseSecondaryAction)
	{
		EnhancedInputComponent->BindAction(UseSecondaryAction, ETriggerEvent::Started, this, &APlayerCharacter::InputUseSecondaryPressed);
		EnhancedInputComponent->BindAction(UseSecondaryAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputUseSecondaryReleased);
	}
	if (JumpAction)
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &APlayerCharacter::InputJumpPressed);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputJumpReleased);
	}
	if (CrouchAction)
	{
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this, &APlayerCharacter::InputCrouchPressed);
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputCrouchReleased);
	}
	if (InteractAction)
	{
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &APlayerCharacter::InputInteractPressed);
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputInteractReleased);
	}
	if (ReloadAction)
	{
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &APlayerCharacter::InputReloadPressed);
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputReloadReleased);
	}
	if (SprintAction)
	{
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &APlayerCharacter::InputSprintPressed);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputSprintReleased);
	}
	if (WalkAction)
	{
		EnhancedInputComponent->BindAction(WalkAction, ETriggerEvent::Started, this, &ThisClass::InputWalkPressed);
		EnhancedInputComponent->BindAction(WalkAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputWalkReleased);
	}
	if (ShoveAction)
	{
		EnhancedInputComponent->BindAction(ShoveAction, ETriggerEvent::Started, this, &APlayerCharacter::InputShovePressed);
		EnhancedInputComponent->BindAction(ShoveAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputShoveReleased);
	}
	if (DropAction)
	{
		EnhancedInputComponent->BindAction(DropAction, ETriggerEvent::Started, this, &APlayerCharacter::InputDropPressed);
		EnhancedInputComponent->BindAction(DropAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputDropReleased);
	}
	if (FlashlightAction)
	{
		EnhancedInputComponent->BindAction(FlashlightAction, ETriggerEvent::Started, this, &APlayerCharacter::InputFlashlightPressed);
		EnhancedInputComponent->BindAction(FlashlightAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputFlashlightReleased);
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

void APlayerCharacter::InputControllerPitchYaw(const FInputActionInstance& InActionInstance)
{
	FVector2D InputValue = InActionInstance.GetValue().Get<FVector2D>();

	Super::AddControllerPitchInput(InputValue.Y * MouseInputScale);
	Super::AddControllerYawInput(InputValue.X * MouseInputScale);
}

void APlayerCharacter::InputHorizontalMovement(const FInputActionInstance& InActionInstance)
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
		OnForwardInputActiveDelegate.Broadcast();
	}
	else if (MoveForwardValue < 0.0f)
	{
		OnBackwardInputActiveDelegate.Broadcast();
	}
	if (MoveRightValue > 0.0f)
	{
		OnRightInputActiveDelegate.Broadcast();
	}
	else if (MoveRightValue < 0.0f)
	{
		OnLeftInputActiveDelegate.Broadcast();
	}
}

void APlayerCharacter::InputUsePrimaryPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

	CharacterASC->LocalInputConfirm();
}

void APlayerCharacter::InputUsePrimaryReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

	CharacterASC->LocalInputCancel();
}

void APlayerCharacter::InputUseSecondaryPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UseSecondary));
}

void APlayerCharacter::InputUseSecondaryReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UseSecondary));
}

void APlayerCharacter::InputJumpPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Jump));
}

void APlayerCharacter::InputJumpReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Jump));
}

void APlayerCharacter::InputCrouchPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Crouch));
}

void APlayerCharacter::InputCrouchReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Crouch));
}

void APlayerCharacter::InputInteractPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Interact));
}

void APlayerCharacter::InputInteractReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Interact));
}

void APlayerCharacter::InputReloadPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Reload));
}

void APlayerCharacter::InputReloadReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Reload));
}

void APlayerCharacter::InputSprintPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Sprint));
}

void APlayerCharacter::InputSprintReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Sprint));
}

void APlayerCharacter::InputWalkPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Walk));
}

void APlayerCharacter::InputWalkReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Walk));
}

void APlayerCharacter::InputShovePressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Shove));
}

void APlayerCharacter::InputShoveReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Shove));
}

void APlayerCharacter::InputDropPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Drop));
}

void APlayerCharacter::InputDropReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Drop));
}

void APlayerCharacter::InputFlashlightPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Flashlight));
}

void APlayerCharacter::InputFlashlightReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Flashlight));
}
//~ End Input

//~ Begin AbilitySystem
void APlayerCharacter::OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	Super::OnCapturedTagChanged(InCallbackTag, InNewCount);

	if (InNewCount)
	{
		check(InNewCount == 1);

		AddForcedOutline(9);
	}
	else
	{
		RemoveForcedOutline(9);
	}
}

void APlayerCharacter::OnCapturingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	Super::OnCapturingTagChanged(InCallbackTag, InNewCount);

	if (InNewCount)
	{
		check(InNewCount == 1);

		AddForcedOutline(10);
	}
	else
	{
		RemoveForcedOutline(10);
	}
}

void APlayerCharacter::UpdateThreatenedPawnArray()
{
	if (!HasAuthority())
	{
		return;
	}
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
void APlayerCharacter::OnHealthChanged(float InHealth) // AIDCharacter_Base
{
	Super::OnHealthChanged(InHealth);

	UIDWidgetSubsystem::NotifyPlayerInfoChanged(GetPlayerState<AIDPlayerState>());
}

void APlayerCharacter::OnZeroHealth()
{
	if (IsIncapped() || CurrentIncapNum >= IncapMaxNum)
	{
		HandleDeath();
	}
	else
	{
		HandleIncapped();
	}
}
//~ End Health

//~ Begin Death
void APlayerCharacter::HandleDeath() // AIDCharacter_Base
{
	check(HasAuthority() && IDGameMode);

	AController* LastController = GetController();
	IDGameMode->TryStartDelayedPlayerCharacterRespawn(this, LastController);

	Super::HandleDeath();
}
//~ End Death

//~ Begin Jump
void APlayerCharacter::Landed(const FHitResult& InHitResult) // ACharacter
{
	Super::Landed(InHitResult);

	const FVector& LastUpdateVelocity = BaseCMC->GetLastUpdateVelocity();

	//UE_LOG(LogServer, Log, TEXT("Land VeloctyZ = %f"), LastUpdateVelocity.Z);

	float FallVelocity = -LastUpdateVelocity.Z;

	if (FallVelocity < LandShakeMinVelocity)
	{
		return;
	}
	if (LandCameraShake == nullptr)
	{
		return;
	}
	for (AIDPlayerController* SampleLocalViewingPlayer : LocalViewingPlayerSet)
	{
		if (AIDPlayerCameraManager* CameraManager = SampleLocalViewingPlayer->GetIDPlayerCameraManager())
		{
			// Multiple camera shakes crash bug workaround
			if (CameraManager->HasAnyActiveCameraShake())
			{
				continue;
			}
			float CameraShakeScale = FMath::Clamp(LandShakeStartScale + (FallVelocity - LandShakeMinVelocity) / (LandShakeMinVelocity * LandShakeScaleMul), LandShakeMinScale, LandShakeMaxScale);
			CameraManager->StartCameraShake(LandCameraShake, CameraShakeScale);

			//UE_LOG(LogServer, Log, TEXT("Land CameraShakeScale = %f"), CameraShakeScale);
		}
	}
}
//~ End Jump

//~ Begin Skin
void APlayerCharacter::SetSkinType(ECharacterSkinType InType)
{
	if (!IsInGhostMode())
	{
		Super::SetSkinType(InType);
	}
}
//~ End Skin

//~ Begin Animation
UIDAnimInstance_ThirdPerson* APlayerCharacter::GetFirstPersonLegsAnimInstance() const
{
	return GetFirstPersonLegsMesh() ? Cast<UIDAnimInstance_ThirdPerson>(GetFirstPersonLegsMesh()->GetAnimInstance()) : nullptr;
}
//~ Begin Animation

//~ Begin AI
//~ End AI

//~ Begin Mood
void APlayerCharacter::UpdateMoodValue()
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

void APlayerCharacter::OnRep_MoodValue()
{
	OnMoodValueChanged.Broadcast();
}
//~ End Mood

//~ Begin GhostMode
bool APlayerCharacter::IsInGhostMode() const
{
	return CharacterASC->GetGameplayTagCount(FIDGameplayTags::Get().State_Ghost) > 0;
}

void APlayerCharacter::ApplyGhostModeEffect()
{
	if (!Server_GhostModeActiveEffectHandle.IsValid())
	{
		if (TSubclassOf<UGameplayEffect> GhostModeEffectClass = IDGameState->GetClassData().GhostModeEffectClass)
		{
			Server_GhostModeActiveEffectHandle = CharacterASC->TryApplyGameplayEffectByClass(GhostModeEffectClass);
		}
	}
}

void APlayerCharacter::RemoveGhostModeEffect()
{
	if (Server_GhostModeActiveEffectHandle.IsValid())
	{
		if (TSubclassOf<UGameplayEffect> GhostModeEffectClass = IDGameState->GetClassData().GhostModeEffectClass)
		{
			CharacterASC->RemoveActiveGameplayEffect(Server_GhostModeActiveEffectHandle);
			Server_GhostModeActiveEffectHandle.Invalidate();
		}
	}
}

void APlayerCharacter::OnGhostModeTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	HandleGhostModeChanged();
}

void APlayerCharacter::HandleGhostModeChanged()
{
	if (IsInGhostMode())
	{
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
	UpdateGhostModeVisibility();

	OnGhostModeChanged.Broadcast();

	if (IsLocallyControlled())
	{
		UIDWidgetSubsystem::NotifyLocalGhostModeChanged();
	}
	UIDWidgetSubsystem::NotifyPlayerInfoChanged(GetPlayerState<AIDPlayerState>());
}

void APlayerCharacter::UpdateGhostModeVisibility()
{
	if (IDGameState)
	{
		if (AIDPlayerController* LocalPlayerController = IDGameState->GetLocalPlayerController())
		{
			const FGameplayTag& GhostModeTag = FIDGameplayTags::Get().State_Ghost;

			const FTeamIdentity& LocalPlayerTeamIdentity = LocalPlayerController->GetTeamIdentity();
			const FTeamIdentity& CharacterTeamIdentity = GetTeamIdentity();

			if (LocalPlayerTeamIdentity.TeamName != CharacterTeamIdentity.TeamName && IsInGhostMode())
			{
				CharacterASC->EnablePawnHiddenInGameSource_Local(GhostModeTag.GetTagName());
			}
			else
			{
				CharacterASC->DisablePawnHiddenInGameSource_Local(GhostModeTag.GetTagName());
			}
		}
	}
}

void APlayerCharacter::UpdateCanLeaveGhostMode_Implementation()
{
	const bool bOldState = bCanLeaveGhostMode;

	bCanLeaveGhostMode = false;

	if (IsInGhostMode() && !IDGameState->IsGhostModeLocked())
	{
		if (!UGameplayFunctionLibrary::HasTeamLOS(this, FDefaultTeams::Agents, GetActorLocation(), true, true))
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

		if (IsLocallyControlled())
		{
			UIDWidgetSubsystem::NotifyLocalCanLeaveGhostModeChanged();
		}
	}
}

void APlayerCharacter::OnRep_CanLeaveGhostMode()
{
	OnCanLeaveGhostModeChanged.Broadcast();

	if (IsLocallyControlled())
	{
		UIDWidgetSubsystem::NotifyLocalCanLeaveGhostModeChanged();
	}
}
//~ End GhostMode

//~ Begin Outline
void APlayerCharacter::UpdateOcclusionOutlineVisibility()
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

void APlayerCharacter::AddForcedOutline(int32 InID)
{
	ForcedOutlineIDArray.Add(InID);

	UpdateForcedOutline();
}

void APlayerCharacter::RemoveForcedOutline(int32 InID)
{
	if (ForcedOutlineIDArray.RemoveSingle(InID) > 0)
	{
		UpdateForcedOutline();
	}
}

void APlayerCharacter::UpdateForcedOutline()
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
void APlayerCharacter::SetCurrentIncapNum(int32 InNum)
{
	CurrentIncapNum = InNum;
}

void APlayerCharacter::HandleIncapped()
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

void APlayerCharacter::HandleRevived()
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

void APlayerCharacter::OnRep_Incapped()
{
	if (bIncapped)
	{
		HandleIncapped();
	}
	else
	{
		HandleRevived();
	}
}
//~ End Incap

//~ Begin Flash
void APlayerCharacter::ApplyFlash(float InDuration)
{
	Super::ApplyFlash(InDuration);

	if (AIDPlayerController* OwnerPlayerController = Cast<AIDPlayerController>(Controller))
	{
		OwnerPlayerController->ClientApplyFlash(InDuration);
	}
}
//~ End Flash

//~ Begin Flashlight
void APlayerCharacter::SetFlashlightRotateToView(const bool bNewState)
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

void APlayerCharacter::FlashlightRotateToViewTick(float InDeltaTime)
{
	check(FlashlightComponent);

	FlashlightComponent->SetWorldRotation(CameraComponent->GetComponentQuat());
}
//~ Begin Flashlight

//~ Begin Sway
/*void APlayerCharacter::SetSwayData(float InSwaySpeed, float InSwayRollSpeedMul, float InSwaySpeedRotationMul, float InSwaySpeedRollClamp, float InSwaySpeedPitchDownMul)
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

void APlayerCharacter::FirstPersonSwayTick(float InDeltaTime)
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
