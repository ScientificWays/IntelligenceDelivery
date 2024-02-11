// Scientific Ways

#include "Gameplay/Characters/PlayerCharacter.h"

#include "AI/IDCrowdManager.h"

#include "Animation/AnimationFunctionLibrary.h"
#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"
#include "Animation/IDAnimInstance_FirstPersonLegs.h"

#include "Assets/Inventory/FirearmDataAsset.h"

#include "Camera/IDPlayerCameraManager.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDPlayerController.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Gameplay/IDVehicle.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/IDCMC_Base.h"
#include "Gameplay/Characters/NonPlayerCharacter.h"
#include "Gameplay/Characters/CameraSpringArmComponent.h"
#include "Gameplay/Characters/FirstPersonMeshComponent.h"
#include "Gameplay/Characters/ThirdPersonMeshPivotComponent.h"
#include "Gameplay/Characters/FirstPersonMeshSpringArmComponent.h"

#include "GAS/IDGameplayTags.h"
#include "GAS/IDASC_Character.h"
#include "GAS/IDAbilitySystemGlobals.h"
#include "GAS/IDAttributeSet_Character.h"

#include "Mapping/MappingFunctionLibrary.h"

#include "Widgets/IDWidgetSubsystem.h"

#define PP_GHOST_MODE_INDEX		0

APlayerCharacter::APlayerCharacter(const FObjectInitializer& InObjectInitializer)
{
	CharacterType = TEXT("GenericPlayable");

	NavigationInvokerComponent->SetGenerationRadii(10000.0f, 12000.0f);

	GhostCapsuleCollisionProfile = TEXT("PawnGhost");
	IncappedCapsuleCollisionProfile = TEXT("PawnIncapped");

	ThirdPersonMeshPivot->SetUsingDelayedRotation(true);

	GetThirdPersonMesh()->bCastHiddenShadow = true;
	GetThirdPersonMesh()->SetOwnerNoSee(true);
	GetThirdPersonMesh()->bRenderCustomDepth = true;
	
	OcclusionOutlineID = 1;
	GetThirdPersonMesh()->CustomDepthStencilValue = OcclusionOutlineID;

	CameraSpringArm = CreateDefaultSubobject<UCameraSpringArmComponent>(TEXT("CameraSpringArm"));
	CameraSpringArm->SetRelativeLocation(FVector(0.0f, 0.0f, 70.0f));
	CameraSpringArm->SetupAttachment(GetCapsuleComponent());

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(CameraSpringArm);

	CameraSpringArm->SetTargetCameraComponent(CameraComponent);

	FirstPersonMeshSpringArm = CreateDefaultSubobject<UFirstPersonMeshSpringArmComponent>(TEXT("FirstPersonMeshSpringArm"));
	FirstPersonMeshSpringArm->SetupAttachment(CameraComponent);

	FirstPersonMesh = CreateDefaultSubobject<UFirstPersonMeshComponent>(TEXT("FirstPersonMesh"));
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->bCastDynamicShadow = false;
	FirstPersonMesh->CastShadow = false;
	FirstPersonMesh->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered;
	FirstPersonMesh->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, 0.0f), FRotator(0.0f, -90.0f, 0.0f));
	FirstPersonMesh->SetupAttachment(FirstPersonMeshSpringArm);

	FirstPersonLegsMesh = CreateDefaultSubobject<UFirstPersonMeshComponent>(TEXT("FirstPersonLegsMesh"));
	FirstPersonLegsMesh->SetOnlyOwnerSee(true);
	FirstPersonLegsMesh->bCastDynamicShadow = false;
	FirstPersonLegsMesh->CastShadow = false;
	FirstPersonLegsMesh->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered;
	FirstPersonLegsMesh->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, 0.0f), FRotator(0.0f, 0.0f, 0.0f));
	FirstPersonLegsMesh->SetupAttachment(GetThirdPersonMesh());

	FirstPersonLegsOffset = FVector(-32.0f, 0.0f, 0.0f);

	FlashlightComponent = CreateOptionalDefaultSubobject<USpotLightComponent>(TEXT("FlashlightComponent"));

	if (FlashlightComponent)
	{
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
	}
	bEnableMood = false;
	MoodValue = -1.0f;
	SpawnInGhostMode = ESpawnInGhostMode::Disabled;
	bApplyGhostModeEffectOnBeginPlay = false;

	MouseInputScale = 1.0f;

	bTeamBasedOcclusionOutline = true;

	IncapMaxNum = 0;
	ReviveTime = 5.0f;
	IncappedEyeHeight = -40.0f;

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

//~ Begin Replication
void APlayerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

//~ Begin Mood
	DOREPLIFETIME(ThisClass, MoodValue);
//~ End Mood
	
//~ Begin GhostMode
	DOREPLIFETIME(ThisClass, bCanLeaveGhostMode);
//~ End GhostMode

//~ Begin Incap
	DOREPLIFETIME(ThisClass, CurrentIncapNum);
//~ End Incap
}
//~ End Replication

//~ Begin Initialize
void APlayerCharacter::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);

	
}

void APlayerCharacter::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	UWorld* World = GetWorld();

	if (!World || !World->IsGameWorld())
	{
		return;
	}
	const bool bPlacedInWorld = (GetWorld()->bStartup);

	if (SpawnInGhostMode == ESpawnInGhostMode::PlacedInWorldOrSpawned
		|| (bPlacedInWorld
			? SpawnInGhostMode == ESpawnInGhostMode::PlacedInWorld
			: SpawnInGhostMode == ESpawnInGhostMode::Spawned))
	{
		bApplyGhostModeEffectOnBeginPlay = true;
	}
	AddFirstPersonComponent(GetFirstPersonLegsMesh());
	//GetFirstPersonLegsMesh()->SetLeaderPoseComponent(GetThirdPersonMesh());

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
	CharacterASC->RegisterGameplayTagEvent(FIDGameplayTags::Effect_ThirdPersonView, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnThirdPersonViewTagChanged);

	CharacterASC->RegisterGameplayTagEvent(FIDGameplayTags::State_Aiming, EGameplayTagEventType::NewOrRemoved).AddUObject<UFirstPersonMeshSpringArmComponent>(FirstPersonMeshSpringArm, &UFirstPersonMeshSpringArmComponent::OnAimingTagChanged);

	CharacterASC->RegisterGameplayTagEvent(FIDGameplayTags::State_Captured, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnCapturedTagChanged);
	CharacterASC->RegisterGameplayTagEvent(FIDGameplayTags::State_Incapped, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnIncappedTagChanged);

	CharacterASC->RegisterGameplayTagEvent(FIDGameplayTags::State_Ghost, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnGhostModeTagChanged);
	CharacterASC->RegisterGameplayTagEvent(FIDGameplayTags::State_BeingRevived, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnBeingRevivedTagChanged);
}

void APlayerCharacter::BeginPlay() // AActor
{
	Super::BeginPlay();

	CameraSpringArm->OnThirdPersonViewFullyDisabledDelegate.AddDynamic(this, &APlayerCharacter::UpdateThirdPersonViewMeshes);

	if (HasAuthority())
	{
		//check(GetCapsuleComponent()->GetCollisionProfileName() == DefaultCapsuleCollisionProfile);

		if (bEnableMood)
		{
			if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
			{
				Analyst->RegisterPlayerForMood(this);
			}
		}
		if (bApplyGhostModeEffectOnBeginPlay)
		{
			ApplyGhostModeEffect();
		}
	}
	IDGameState->OnTeamDataChanged.Broadcast();
}

void APlayerCharacter::Tick(float InDeltaSeconds) // AActor
{
	Super::Tick(InDeltaSeconds);

	/*if (IsLocallyViewedFirstPerson())
	{
		FirstPersonSwayTick(InDeltaSeconds);
	}*/
	if (HasAuthority() && IsInGhostMode())
	{
		UWorld* World = GetWorld();
		check(World);

		float TimeSeconds = World->GetTimeSeconds();

		if (LastCanLeaveGhostModeCheckTime + 0.35f < TimeSeconds)
		{
			BP_UpdateCanLeaveGhostMode();
			LastCanLeaveGhostModeCheckTime = TimeSeconds;
		}
	}
}

void APlayerCharacter::EndPlay(const EEndPlayReason::Type InReason) // AActor
{
	if (!GetWorld()->bIsTearingDown)
	{
		IDGameState->OnTeamDataChanged.Broadcast();

		if (HasAuthority())
		{
			if (bEnableMood)
			{
				if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
				{
					Analyst->UnRegisterPlayerFromMood(this);
				}
			}
			for (AIDPlayerController* SampleViewingPlayer : LocalViewingPlayerArray)
			{
				if (SampleViewingPlayer->IsInState(NAME_Spectating))
				{
					SampleViewingPlayer->ClientSetCameraMode(AIDPlayerCameraManager::NAME_SpectatingFree);
				}
			}
		}
	}
	Super::EndPlay(InReason);
}

void APlayerCharacter::OnRep_PlayerState()  // APawn
{
	Super::OnRep_PlayerState();
}
//~ End Initialize

//~ Begin Commands
bool APlayerCharacter::ProcessConsoleExec(const TCHAR* InCmd, FOutputDevice& InAr, UObject* InExecutor) // UObject
{
	bool bHandled = Super::ProcessConsoleExec(InCmd, InAr, InExecutor);
	if (!bHandled && IDGameMode)
	{
		if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
		{
			bHandled &= Analyst->ProcessConsoleExec(InCmd, InAr, InExecutor);
		}
	}
	if (!bHandled && IDCrowdManager)
	{
		bHandled &= IDCrowdManager->ProcessConsoleExec(InCmd, InAr, InExecutor);
	}
	return bHandled;
}

void APlayerCharacter::Server_Give_Implementation(const FName& InItemName)
{
	const UItemDataAsset* ItemAsset = UGameplayFunctionLibrary::GetItemAssetFromName(this, InItemName);

	FItemPickupData PickupData = {
		ItemAsset,
		UGameplayFunctionLibrary::InitializeAmmoDataForItem(this, ItemAsset, true)
	};
	bool bSuccess = CharacterASC->TryPickUpItem(PickupData);
	
	if (PickupData.Asset)
	{
		CharacterASC->OnDropItemDelegate.Broadcast(PickupData, 1.0f);
	}
}

void APlayerCharacter::Server_Spawn_Implementation(const FName& InClassName, const FName& InTeamName)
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
				APlayerCharacter* SpawnedCharacter = IDGameMode->SpawnNewPlayerCharacter(PlayerCharacterClass, InTeamName, FString(), true, SpawnLocation, FRotator::ZeroRotator);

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

void APlayerCharacter::Server_SpawnSquad_Implementation(const FName& InNPCClass, int32 InSquadSize, const FName& InSpawnPointTag, int32 InMaxSpawnPoints)
{
	if (IDGameMode == nullptr)
	{
		return;
	}
	IDGameMode->SpawnNPCSquad(InNPCClass, InSquadSize, { InSpawnPointTag }, InMaxSpawnPoints);
}

void APlayerCharacter::Server_ThirdPersonView_Implementation(const bool bInEnable)
{
	if (UIDGameInstance* IDGameInstance = GetGameInstance<UIDGameInstance>())
	{
		check(IDGameInstance->ThirdPersonViewEffectClass);
		if (bInEnable)
		{
			CharacterASC->TryApplyGameplayEffectByClass(IDGameInstance->ThirdPersonViewEffectClass);
		}
		else
		{
			CharacterASC->TryRemoveGameplayEffectByClass(IDGameInstance->ThirdPersonViewEffectClass, 1);
		}
	}
}

void APlayerCharacter::Server_Invulnerable_Implementation(const bool bInEnable)
{
	if (UIDGameInstance* IDGameInstance = GetGameInstance<UIDGameInstance>())
	{
		check(IDGameInstance->InvulnerableEffectClass);
		if (bInEnable)
		{
			CharacterASC->TryApplyGameplayEffectByClass(IDGameInstance->InvulnerableEffectClass);
		}
		else
		{
			CharacterASC->TryRemoveGameplayEffectByClass(IDGameInstance->InvulnerableEffectClass, 1);
		}
	}
}

void APlayerCharacter::Server_NoTarget_Implementation(const bool bInEnable)
{
	if (UIDGameInstance* IDGameInstance = GetGameInstance<UIDGameInstance>())
	{
		check(IDGameInstance->NoTargetEffectClass);
		if (bInEnable)
		{
			CharacterASC->TryApplyGameplayEffectByClass(IDGameInstance->NoTargetEffectClass);
		}
		else
		{
			CharacterASC->TryRemoveGameplayEffectByClass(IDGameInstance->NoTargetEffectClass, 1);
		}
	}
}

void APlayerCharacter::Server_DebugTeleport_Implementation(const FName& InTeleportLabel, const FName& InOptions)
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
float APlayerCharacter::BP_GetTargetReviveSpeedMul_Implementation(const TScriptInterface<IInteractInterface>& InTargetInteractInterface) const
{
	return 1.0f;
}

void APlayerCharacter::SetInteractData(const FInteractData& InInteractData) // IInteractInterface
{
	Super::SetInteractData(InInteractData);

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnCharacterInteractDataChanged.Broadcast(this, ReplicatedInteractData);
	}
}

bool APlayerCharacter::CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const // IInteractInterface
{
	if (IsIncapped() && ReplicatedInteractData.TargetActor != this)
	{
		if (const APlayerCharacter* RevivingPlayerCharacter = Cast<APlayerCharacter>(InSourceInteractInterface.GetObject()))
		{
			if (IsFriendly(const_cast<APlayerCharacter*>(RevivingPlayerCharacter)))
			{
				TScriptInterface<IInteractInterface> OwnerInteractInterface = const_cast<APlayerCharacter*>(this);
				OutInteractDuration = ReviveTime * RevivingPlayerCharacter->BP_GetTargetReviveSpeedMul(OwnerInteractInterface);
				return true;
			}
		}
	}
	return false;
}

bool APlayerCharacter::OnReceiveInteractStart(TScriptInterface<IInteractInterface> InSourceInteractInterface) // IInteractInterface
{
	if (IsIncapped())
	{
		OnReviveStart();
		return true;
	}
	return false;
}

bool APlayerCharacter::OnReceiveInteractFinish(const bool bInWasCancelled) // IInteractInterface
{
	if (APlayerCharacter* RevivingPlayerCharacter = Cast<APlayerCharacter>(ReplicatedInteractData.SourceActor))
	{
		if (IsIncapped())
		{
			if (!bInWasCancelled && HasAuthority())
			{
				if (TryRevive() && HasAuthority())
				{
					IDGameState->HandlePlayerCharacterRevived(this, RevivingPlayerCharacter);
				}
			}
			OnReviveEnd();
			return true;
		}
	}
	return false;
}

void APlayerCharacter::OnRep_ReplicatedInteractData(const FInteractData& InOldInteractData) // AIDCharacter_Base
{
	Super::OnRep_ReplicatedInteractData(InOldInteractData);
	SetInteractData(ReplicatedInteractData);

	if (IsBeingRevived())
	{
		HandleBeingRevivedChanged();
	}
}
//~ End Interact

//~ Begin Pawn
void APlayerCharacter::RecalculateBaseEyeHeight() // APawn
{
	if (IsIncapped())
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

	if (IDCrowdManager)
	{
		if (BotController)
		{
			IDCrowdManager->UnregisterAgent(this);
		}
		else
		{
			IDCrowdManager->RegisterAgent(this);
		}
	}
	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
		{
			IDWidgetSubsystem->OnPlayerInfoChanged.Broadcast(IDPlayerState);
		}
	}
}

void APlayerCharacter::UnPossessed()
{
	Super::UnPossessed();

	
}
//~ End Controller

//~ Begin PlayerState
void APlayerCharacter::HandleStateFullUpdate() // AIDCharacter_Base
{
	UpdateGhostModeVisibility();
	OnCanLeaveGhostModeChanged();
	UpdateOutline();

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
		{
			IDWidgetSubsystem->OnPlayerInfoChanged.Broadcast(IDPlayerState);
		}
		IDWidgetSubsystem->OnCharacterGhostModeChanged.Broadcast(this);
		IDWidgetSubsystem->OnCharacterInventoryChanged.Broadcast(this, INDEX_NONE);
		IDWidgetSubsystem->OnCharacterInteractDataChanged.Broadcast(this, ReplicatedInteractData);
	}
}
//~ End PlayerState

//~ Begin View
FRotator APlayerCharacter::GetViewRotation() const // APawn
{
	return Controller ? Controller->GetControlRotation() : GetActorRotation();
}

FVector APlayerCharacter::GetPawnViewLocation() const // APawn
{
	check(CameraSpringArm);
	return CameraSpringArm->GetComponentLocation();
}

FRotator APlayerCharacter::GetCameraSpringArmRotation() const
{
	if (IsLocallyViewedThirdPerson())
	{
		check(LocalViewingPlayerArray.IsValidIndex(0));
		return LocalViewingPlayerArray[0]->GetControlRotation();
	}
	else if (Controller)
	{
		return Controller->GetControlRotation();
	}
	else if (IsLocallyViewedFirstPerson())
	{
		return LocalViewingPlayerArray[0]->BlendedTargetViewRotation;
	}
	else
	{
		return GetActorRotation();
	}
}

bool APlayerCharacter::IsInThirdPersonView(AIDPlayerController* InLocalViewingPlayer) const // AIDCharacter_Base
{
	if (!LocalViewingPlayerArray.Contains(InLocalViewingPlayer))
	{
		return true;
	}
	if (InLocalViewingPlayer->IsInState(NAME_Spectating))
	{
		return !InLocalViewingPlayer->IsInDefaultCameraMode();
	}
	else
	{
		return CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::Effect_ThirdPersonView);
	}
}

void APlayerCharacter::AddFirstPersonComponent(UPrimitiveComponent* InComponent) // AIDCharacter_Base
{
	Super::AddFirstPersonComponent(InComponent);
	UpdateThirdPersonViewMeshes();
}

void APlayerCharacter::RemoveFirstPersonComponent(UPrimitiveComponent* InComponent) // AIDCharacter_Base
{
	Super::RemoveFirstPersonComponent(InComponent);
	UpdateThirdPersonViewMeshes();
}

void APlayerCharacter::AddThirdPersonComponent(UPrimitiveComponent* InComponent) // AIDCharacter_Base
{
	Super::AddThirdPersonComponent(InComponent);
	UpdateThirdPersonViewMeshes();
}

void APlayerCharacter::RemoveThirdPersonComponent(UPrimitiveComponent* InComponent) // AIDCharacter_Base
{
	Super::RemoveThirdPersonComponent(InComponent);
	UpdateThirdPersonViewMeshes();
}

void APlayerCharacter::UpdateViewingPlayerAimingState()
{
	const UFirearmDataAsset* FirearmAsset = CharacterASC->BP_GetRelevantFirearmAsset();

	for (AIDPlayerController* SampleViewingPlayer : LocalViewingPlayerArray)
	{
		if (FirearmAsset
			&& (bIsLocalFirstPersonViewTarget || !SampleViewingPlayer->IsInState(NAME_Spectating))
			&& CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::State_Aiming))
		{
			SampleViewingPlayer->EnableCameraAimModifier(FirearmAsset);
			MouseInputScale = FirearmAsset->bUseScopeMaterial ? (1.0f / FMath::Pow(90.0f / FirearmAsset->ScopeFOV, 0.5f)) : (1.0f - 1.0f / FirearmAsset->AimZoomMagnification);
		}
		else
		{
			SampleViewingPlayer->DisableCameraAimModifier(FirearmAsset);
			MouseInputScale = 1.0f;
		}
	}
}

void APlayerCharacter::HandleThirdPersonViewChanged(AIDPlayerController* InLocalViewingPlayer, const bool bInBlend)
{
	bIsLocalFirstPersonViewTarget = /*bIsLocalViewTarget &&*/ !IsInThirdPersonView(InLocalViewingPlayer);

	if (bIsLocalFirstPersonViewTarget)
	{
		CameraSpringArm->TryDisableThirdPersonView(bInBlend);
		OnThirdPersonViewDisableDelegate.Broadcast();
	}
	else
	{
		CameraSpringArm->TryEnableThirdPersonView(bInBlend);
		OnThirdPersonViewEnableDelegate.Broadcast();
	}
	UpdateFirstPersonLegsOffset();
	UpdateThirdPersonViewMeshes();
	CharacterASC->UpdateFlashlightAttachment();
}

void APlayerCharacter::BecomeViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::BecomeViewTarget(InPlayerController);

	if (AIDPlayerController* SampleViewingPlayer = Cast<AIDPlayerController>(InPlayerController))
	{
		if (SampleViewingPlayer->IsLocalController())
		{
			LocalViewingPlayerArray.AddUnique(SampleViewingPlayer);
			HandleThirdPersonViewChanged(SampleViewingPlayer, false);
			UpdateViewingPlayerAimingState();
			HandleMoodValueChanged(MoodValue, MoodValue);
		}
	}
}

void APlayerCharacter::EndViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::EndViewTarget(InPlayerController);

	if (AIDPlayerController* SampleViewingPlayer = Cast<AIDPlayerController>(InPlayerController))
	{
		if (SampleViewingPlayer->IsLocalController())
		{
			LocalViewingPlayerArray.Remove(SampleViewingPlayer);
			HandleThirdPersonViewChanged(SampleViewingPlayer, false);
			UpdateViewingPlayerAimingState();
		}
	}
}

void APlayerCharacter::CalcCamera(float InDeltaSeconds, FMinimalViewInfo& OutResult)
{
	if (CameraComponent->IsActive())
	{
		CameraComponent->GetCameraView(InDeltaSeconds, OutResult);
	}
	else
	{
		Super::CalcCamera(InDeltaSeconds, OutResult);
	}
}

bool APlayerCharacter::HasActiveCameraComponent() const
{
	if (CameraComponent->IsActive())
	{
		return true;
	}
	return Super::HasActiveCameraComponent();
}

bool APlayerCharacter::HasActivePawnControlCameraComponent() const
{
	if (CameraComponent->IsActive() && (CameraComponent->bUsePawnControlRotation || CameraSpringArm->bUsePawnControlRotation))
	{
		return true;
	}
	return Super::HasActivePawnControlCameraComponent();
}

void APlayerCharacter::OnThirdPersonViewTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	for (AIDPlayerController* SampleViewingPlayer : LocalViewingPlayerArray)
	{
		HandleThirdPersonViewChanged(SampleViewingPlayer, true);
	}
}

void APlayerCharacter::UpdateThirdPersonViewMeshes()
{
	const bool bSwitchToFirstPersonMeshes = bIsLocalFirstPersonViewTarget && CameraSpringArm->IsThirdPersonViewFullyDisabled();
	
	for (UPrimitiveComponent* SampleComponent : FirstPersonComponentArray)
	{
		if (IsValid(SampleComponent))
		{
			SampleComponent->SetVisibility(bSwitchToFirstPersonMeshes);
		}
	}
	for (UPrimitiveComponent* SampleComponent : ThirdPersonComponentArray)
	{
		if (IsValid(SampleComponent))
		{
			SampleComponent->SetOwnerNoSee(bSwitchToFirstPersonMeshes);
		}
	}
}
//~ End View

//~ Begin Input
void APlayerCharacter::EnableCharacterSpecificInputContext(APlayerController* InPlayerController)
{
	UGameplayFunctionLibrary::AddEnhancedInputMappingContextTo(InPlayerController, CharacterSpecificInputContext, 1);
}

void APlayerCharacter::DisableCharacterSpecificInputContext(APlayerController* InPlayerController)
{
	UGameplayFunctionLibrary::RemoveEnhancedInputMappingContextFrom(InPlayerController, CharacterSpecificInputContext);
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* InInputComponent) // APawn
{
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InInputComponent);
	check(EnhancedInputComponent);

	check(ControllerPitchYawAction);
	EnhancedInputComponent->BindAction(ControllerPitchYawAction, ETriggerEvent::Triggered, this, &APlayerCharacter::InputControllerPitchYaw);
	EnhancedInputComponent->BindAction(ControllerPitchYawAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputControllerPitchYaw);
	
	check(HorizontalMovementAction);
	EnhancedInputComponent->BindAction(HorizontalMovementAction, ETriggerEvent::Triggered, this, &APlayerCharacter::InputHorizontalMovement);
	EnhancedInputComponent->BindAction(HorizontalMovementAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputHorizontalMovement);
	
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
	if (SpecialAction)
	{
		EnhancedInputComponent->BindAction(SpecialAction, ETriggerEvent::Started, this, &APlayerCharacter::InputSpecialPressed);
		EnhancedInputComponent->BindAction(SpecialAction, ETriggerEvent::Completed, this, &APlayerCharacter::InputSpecialReleased);
	}
	if (WeaponSwitchScrollAction && CharacterASC)
	{
		EnhancedInputComponent->BindAction<UIDASC_Character>(WeaponSwitchScrollAction, ETriggerEvent::Triggered, CharacterASC, &UIDASC_Character::InputWeaponSwitchScroll);
	}
	if (WeaponSwitchDirectAction && CharacterASC)
	{
		EnhancedInputComponent->BindAction<UIDASC_Character>(WeaponSwitchDirectAction, ETriggerEvent::Started, CharacterASC, &UIDASC_Character::InputWeaponSwitchDirect);
	}
}

void APlayerCharacter::InputControllerPitchYaw(const FInputActionInstance& InActionInstance)
{
	FVector2D InputValue = InActionInstance.GetValue().Get<FVector2D>();

	float ViewRoll = Controller->GetControlRotation().Roll;
	if (ViewRoll != 0.0f)
	{
		InputValue = InputValue.GetRotated(ViewRoll);
	}
	Super::AddControllerPitchInput(InputValue.Y * MouseInputScale);
	Super::AddControllerYawInput(InputValue.X * MouseInputScale);
}

void APlayerCharacter::InputHorizontalMovement(const FInputActionInstance& InActionInstance)
{
	FVector2D InputValue = InActionInstance.GetValue().Get<FVector2D>();

	float MoveForwardValue = InputValue.Y;
	float MoveRightValue = InputValue.X;

	if (IsInVehicle())
	{
		if (ActiveVehicle && ActiveVehicle->IsActorDriver(this))
		{
			ActiveVehicle->SetDriverInput_Replicated(MoveForwardValue, MoveRightValue);
		}
	}
	else if (IsOnLadder())
	{
		AddMovementInput(GetControlRotation().Vector() * MoveForwardValue + GetActorRightVector() * MoveRightValue);
	}
	else if (IsClinging())
	{
		AddMovementInput(GetControlRotation().Vector() * MoveForwardValue + GetActorRightVector() * MoveRightValue);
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

	if (ActiveVehicle)
	{
		ActiveVehicle->SetHandbrakeInput_Replicated(true);
	}
}

void APlayerCharacter::InputJumpReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Jump));

	if (ActiveVehicle)
	{
		ActiveVehicle->SetHandbrakeInput_Replicated(true);
	}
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

void APlayerCharacter::InputSpecialPressed()
{
	CharacterASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Special));
}

void APlayerCharacter::InputSpecialReleased()
{
	CharacterASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Special));
}
//~ End Input

//~ Begin AbilitySystem
void APlayerCharacter::OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount) // AIDCharacter_Base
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

void APlayerCharacter::OnCapturingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount) // AIDCharacter_Base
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

void APlayerCharacter::OnIncappedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	HandleIncappedChanged();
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
				&& FMath::PointDistToLine(PawnActorLocation, OwnerViewDirection, OwnerViewLocation) < 400.0f)
			{
				if (IsHostile(PawnActor))
				{
					Analyst->AddThreatenedPawn(PawnActor->GetInstigator());
				}
			}
		}
	}
}
//~ End AbilitySystem

//~ Begin Health
void APlayerCharacter::OnHealthChanged(float InOldHealth, float InNewHealth) // AIDCharacter_Base
{
	Super::OnHealthChanged(InOldHealth, InNewHealth);

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
		{
			IDWidgetSubsystem->OnPlayerInfoChanged.Broadcast(IDPlayerState);
		}
	}
}

void APlayerCharacter::OnZeroHealth(float InOldHealth)
{
	if (IsIncapped() || CurrentIncapNum >= IncapMaxNum)
	{
		Kill();
	}
	else
	{
		TryIncap();
	}
}

void APlayerCharacter::HandleZeroHealthDamageRemainder(float InRemainder, const FReceiveDamageData& InData) // IPawnInterface
{
	if (IsIncapped())
	{
		CharacterASC->ReceiveDamage(InRemainder, InData);
	}
}
//~ End Health

//~ Begin Death
void APlayerCharacter::Kill() // AIDCharacter_Base
{
	check(HasAuthority() && IDGameMode);

	if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::State_Dead))
	{
		return;
	}
	AController* LastController = GetController();
	IDGameMode->TryStartDelayedPlayerCharacterRespawn(this, LastController);

	Super::Kill();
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
	for (AIDPlayerController* SampleLocalViewingPlayer : LocalViewingPlayerArray)
	{
		if (AIDPlayerCameraManager* SampleCameraManager = SampleLocalViewingPlayer->GetIDPlayerCameraManager())
		{
			// Multiple camera shakes crash bug workaround
			if (SampleCameraManager->HasAnyActiveCameraShake())
			{
				continue;
			}
			float CameraShakeScale = FMath::Clamp(LandShakeStartScale + (FallVelocity - LandShakeMinVelocity) / (LandShakeMinVelocity * LandShakeScaleMul), LandShakeMinScale, LandShakeMaxScale);
			SampleCameraManager->StartCameraShake(LandCameraShake, CameraShakeScale);

			//UE_LOG(LogServer, Log, TEXT("Land CameraShakeScale = %f"), CameraShakeScale);
		}
	}
}
//~ End Jump

//~ Begin Meshes
void APlayerCharacter::UpdateFirstPersonLegsOffset()
{
	bool bApplyFirstPersonLegsOffset = false;

	if (bIsLocalFirstPersonViewTarget && !IsIncapped())
	{
		bApplyFirstPersonLegsOffset = true;
	}
	if (bApplyFirstPersonLegsOffset != bFirstPersonLegsOffsetApplied)
	{
		check(GetThirdPersonMesh());
		ThirdPersonMeshPivot->AddRelativeLocation(bApplyFirstPersonLegsOffset ? FirstPersonLegsOffset : -FirstPersonLegsOffset);

		bFirstPersonLegsOffsetApplied = bApplyFirstPersonLegsOffset;
	}
}
//~ End Meshes

//~ Begin Skin
/*void APlayerCharacter::SetSkinType(ECharacterSkinType InType)
{
	if (!IsInGhostMode())
	{
		Super::SetSkinType(InType);
	}
}*/
//~ End Skin

//~ Begin Animation
UIDAnimInstance_FirstPersonLegs* APlayerCharacter::GetFirstPersonLegsAnimInstance() const
{
	return GetFirstPersonLegsMesh() ? Cast<UIDAnimInstance_FirstPersonLegs>(GetFirstPersonLegsMesh()->GetAnimInstance()) : nullptr;
}

void APlayerCharacter::OnThirdPersonMeshAnimInstanceInitialize() // AIDCharacter_Base
{
	UAnimationFunctionLibrary::SetCharacterDefaultStaticAnimationData(this, DefaultFirstPersonStaticAnimationData, DefaultThirdPersonStaticAnimationData, true);
}
//~ Begin Animation

//~ Begin AI
//~ End AI

//~ Begin Mood
bool APlayerCharacter::SetMoodValue(float InValue)
{
	check(HasAuthority());

	if (InValue == MoodValue)
	{
		return false;
	}
	float OldMoodValue = MoodValue;
	MoodValue = InValue;

	HandleMoodValueChanged(OldMoodValue, MoodValue);
	return true;
}

void APlayerCharacter::HandleMoodValueChanged(float InOldValue, float InNewValue)
{
	if (!bEnableMood || InNewValue < 0.0f)
	{
		return;
	}
	BP_OnMoodValueChanged(InOldValue, InNewValue);

	for (AIDPlayerController* SampleLocalViewingPlayer : LocalViewingPlayerArray)
	{
		SampleLocalViewingPlayer->HandleMoodValueChanged(InOldValue, InNewValue);
	}
}

void APlayerCharacter::OnRep_MoodValue(float InOldValue)
{
	HandleMoodValueChanged(MoodValue, InOldValue);
}
//~ End Mood

//~ Begin GhostMode
bool APlayerCharacter::IsInGhostMode() const
{
	return CharacterASC->IsInGhostMode();
}

void APlayerCharacter::ApplyGhostModeEffect()
{
	if (const TSubclassOf<UGameplayEffect>& GhostModeEffectClass = IDGameState->GetClassData().GhostModeEffectClass)
	{
		if (!Server_GhostModeActiveEffectHandle.IsValid())
		{
			Server_GhostModeActiveEffectHandle = CharacterASC->TryApplyGameplayEffectByClass(GhostModeEffectClass);
		}
	}
}

void APlayerCharacter::RemoveGhostModeEffect()
{
	if (const TSubclassOf<UGameplayEffect>& GhostModeEffectClass = IDGameState->GetClassData().GhostModeEffectClass)
	{
		if (Server_GhostModeActiveEffectHandle.IsValid())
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

		if (GhostModePostProcessMaterial)
		{
			check(CameraComponent->PostProcessSettings.WeightedBlendables.Array[PP_GHOST_MODE_INDEX].Object == GhostModePostProcessMaterial);
			CameraComponent->PostProcessSettings.WeightedBlendables.Array[PP_GHOST_MODE_INDEX].Weight = 0.0f;
		}
		// Update skin type if it was changed in ghost mode
		//SetSkinType(SkinType);
	}
	UpdateGhostModeVisibility();
	UpdateCapsuleCollisionProfile();

	OnGhostModeChanged.Broadcast();

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnCharacterGhostModeChanged.Broadcast(this);
	}
}

void APlayerCharacter::UpdateGhostModeVisibility()
{
	if (IDGameState)
	{
		if (AIDPlayerController* LocalPlayerController = IDGameState->GetLocalPlayerController(0))
		{
			const FGameplayTag& GhostModeTag = FIDGameplayTags::State_Ghost;

			const FTeamIdentity& LocalPlayerTeamIdentity = LocalPlayerController->GetTeamIdentity();
			const FTeamIdentity& CharacterTeamIdentity = GetTeamIdentity();
			const bool bHideActor = LocalPlayerTeamIdentity.TeamName != CharacterTeamIdentity.TeamName && IsInGhostMode();

			UFrameworkFunctionLibrary::TryUpdateActorHiddenInGameSource(this, GhostModeTag.GetTagName(), bHideActor);
		}
	}
}

void APlayerCharacter::BP_UpdateCanLeaveGhostMode_Implementation()
{
	const bool bOldState = bCanLeaveGhostMode;
	bCanLeaveGhostMode = false;

	if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
	{
		if (IsInGhostMode() && !IDGameState->IsGhostModeLocked())
		{
			if (!UGameplayFunctionLibrary::CheckPawnArrayHasLineOfSightTo(Analyst->BP_GetGhostModeCheckPawnsLOSFor(this), this))
			{
				if (!UGameplayFunctionLibrary::IsCharacterInsideWall(this))
				{
					bCanLeaveGhostMode = true;
				}
			}
		}
	}
	if (bCanLeaveGhostMode != bOldState)
	{
		OnCanLeaveGhostModeChanged();
	}
}

void APlayerCharacter::OnCanLeaveGhostModeChanged()
{
	OnCanLeaveGhostModeChangedDelegate.Broadcast();

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnCharacterCanLeaveGhostModeChanged.Broadcast(this);
	}
}

void APlayerCharacter::OnRep_CanLeaveGhostMode()
{
	OnCanLeaveGhostModeChanged();
}
//~ End GhostMode

//~ Begin Incap
bool APlayerCharacter::IsIncapped() const
{
	return CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::State_Incapped);
}

bool APlayerCharacter::IsBeingRevived() const
{
	return CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::State_BeingRevived);
}

bool APlayerCharacter::TryIncap()
{
	check(HasAuthority());
	Server_IncapEffectHandle = CharacterASC->TryApplyGameplayEffectByClass(IDGameState->GetClassData().IncapEffectClass);
	return Server_IncapEffectHandle.IsValid();
}

bool APlayerCharacter::TryRevive()
{
	check(HasAuthority());
	return CharacterASC->RemoveActiveGameplayEffect(Server_IncapEffectHandle);
}

void APlayerCharacter::SetCurrentIncapNum(int32 InNum)
{
	CurrentIncapNum = InNum;
}

void APlayerCharacter::HandleIncappedChanged()
{
	RecalculateBaseEyeHeight();

	if (IsIncapped())
	{
		ThirdPersonMeshPivot->IncrementForceUpdateRotationDeltaYawCounter();
		ThirdPersonMeshPivot->IncrementForceDisableRotationCounter();

		GetThirdPersonMesh()->SetAnimInstanceClass(IncappedThirdPersonAnimClass);
		GetFirstPersonLegsAnimInstance()->SetIncapped(true);
		
		SetCurrentIncapNum(CurrentIncapNum - 1);
		AddForcedOutline(9);

		check(CameraSpringArm);
		CameraSpringArm->BlendToRelativeLocation(FVector(0.0f, 0.0f, BaseEyeHeight), 0.25f, 5.0f);

		BP_OnIncapped();
		OnIncappedDelegate.Broadcast();

		if (HasAuthority())
		{
			IDGameState->HandlePlayerCharacterIncapped(this);

			if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
			{
				Analyst->OnPlayerCharacterIncapped(this);
			}
		}
	}
	else
	{
		ThirdPersonMeshPivot->DecrementForceUpdateRotationDeltaYawCounter();
		ThirdPersonMeshPivot->DecrementForceDisableRotationCounter();

		GetThirdPersonMesh()->SetAnimInstanceClass(DefaultThirdPersonAnimClass);
		GetFirstPersonLegsAnimInstance()->SetIncapped(false);
		
		RemoveForcedOutline(9);

		check(CameraSpringArm);
		CameraSpringArm->BlendToRelativeLocation(FVector(0.0f, 0.0f, BaseEyeHeight), 0.25f);

		if (HasAuthority())
		{
			if (Server_BeingRevivedEffectHandle.IsValid())
			{
				CharacterASC->RemoveActiveGameplayEffect(Server_BeingRevivedEffectHandle);
			}
			CharacterASC->TryApplyGameplayEffectByClass(IDGameState->GetClassData().ReviveEffectClass);

			if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
			{
				Analyst->OnPlayerCharacterRevived(this);
			}
		}
		BP_OnRevived();
		OnRevivedDelegate.Broadcast();
	}
	CharacterASC->UpdateLocalThirdPersonAnimationState();

	UpdateCapsuleCollisionProfile();
	UpdateFirstPersonLegsOffset();

	for (AIDPlayerController* SampleLocalViewingPlayer : LocalViewingPlayerArray)
	{
		if (AIDPlayerCameraManager* SampleCameraManager = SampleLocalViewingPlayer->GetIDPlayerCameraManager())
		{
			SampleCameraManager->UpdateViewRotationMode();
		}
	}
	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
		{
			IDWidgetSubsystem->OnPlayerInfoChanged.Broadcast(IDPlayerState);
		}
	}
}

void APlayerCharacter::OnReviveStart()
{
	if (HasAuthority())
	{
		if (!Server_BeingRevivedEffectHandle.IsValid())
		{
			Server_BeingRevivedEffectHandle = CharacterASC->TryApplyGameplayEffectByClass(IDGameState->GetClassData().BeingRevivedEffectClass);
		}
	}
}

void APlayerCharacter::OnReviveEnd()
{
	if (HasAuthority())
	{
		if (Server_BeingRevivedEffectHandle.IsValid())
		{
			CharacterASC->RemoveActiveGameplayEffect(Server_BeingRevivedEffectHandle);
			Server_BeingRevivedEffectHandle.Invalidate();
		}
	}
}

void APlayerCharacter::OnBeingRevivedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	HandleBeingRevivedChanged();
}

void APlayerCharacter::HandleBeingRevivedChanged()
{
	if (IsBeingRevived())
	{
		if (ReplicatedInteractData.TargetActor != this) // Probably interact data is not replicated yet
		{
			return;
		}
		float TimeSeconds = IDGameState->GetServerWorldTimeSeconds();

		check(CameraSpringArm);
		CameraSpringArm->BlendToRelativeLocation(FVector(0.0f, 0.0f, GetDefault<APawn>(GetClass())->BaseEyeHeight), ReplicatedInteractData.FinishTime - TimeSeconds);
	}
	else if (IsIncapped())
	{
		check(CameraSpringArm);
		CameraSpringArm->BlendToRelativeLocation(FVector(0.0f, 0.0f, BaseEyeHeight), 0.4f);
	}
}
//~ End Incap

//~ Begin Outline
void APlayerCharacter::AddForcedOutline(int32 InID)
{
	ForcedOutlineIDArray.Add(InID);
	UpdateOutline();
}

void APlayerCharacter::RemoveForcedOutline(int32 InID)
{
	if (ForcedOutlineIDArray.RemoveSingle(InID) > 0)
	{
		UpdateOutline();
	}
}

void APlayerCharacter::UpdateOutline()
{
	if (ForcedOutlineIDArray.Num() > 0)
	{
		GetThirdPersonMesh()->SetCustomDepthStencilValue(ForcedOutlineIDArray.Last());
	}
	else
	{
		UpdateOcclusionOutline();
	}
}

void APlayerCharacter::UpdateOcclusionOutline()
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

			if (IDGameState->BP_GetTeamBasedOcclusionOutline(LocalPlayerTeamIdentity, CharacterTeamIdentity, OcclusionOutlineID))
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
//~ End Outline

//~ Begin Flash
void APlayerCharacter::ApplyFlash(float InDuration)
{
	Super::ApplyFlash(InDuration);

	if (AIDPlayerController* OwnerPlayerController = Cast<AIDPlayerController>(Controller))
	{
		OwnerPlayerController->Client_ApplyFlash(InDuration);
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

void APlayerCharacter::FlashlightRotateToViewTick(float InDeltaSeconds)
{
	check(FlashlightComponent);
	FlashlightComponent->SetWorldRotation(CameraComponent->GetComponentQuat());
}
//~ Begin Flashlight

//~ Begin Vehicle
void APlayerCharacter::HandleLeaveVehicle() // AIDCharacter_Base
{
	Super::HandleLeaveVehicle();

	if (ActiveVehicle->ShouldUpdateViewRotationOnLeave())
	{
		FTransform LeaveTeleportTransform = ActiveVehicle->GetLeaveTeleportTransform();
		FRotator TeleportRotation = LeaveTeleportTransform.Rotator();

		TeleportRotation.Pitch = 0.0f;
		TeleportRotation.Roll = 0.0f;

		if (AIDPlayerController* OwnerPlayerController = Cast<AIDPlayerController>(Controller))
		{
			OwnerPlayerController->Client_SetControlRotation(TeleportRotation);
		}
	}
}
//~ End Vehicle

//~ Begin Collision
void APlayerCharacter::UpdateCapsuleCollisionProfile()
{
	if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::State_Ghost))
	{
		GetCapsuleComponent()->SetCollisionProfileName(GhostCapsuleCollisionProfile);
	}
	else if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::State_Incapped))
	{
		GetCapsuleComponent()->SetCollisionProfileName(IncappedCapsuleCollisionProfile);
	}
	else
	{
		Super::UpdateCapsuleCollisionProfile();
	}
}
//~ End Collision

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

void APlayerCharacter::FirstPersonSwayTick(float InDeltaSeconds)
{
	float LerpValue = FMath::Clamp(InDeltaSeconds * SwaySpeed, 0.0f, 1.0f);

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

	FirstPersonMesh->SetWorldRotation(FMath::RInterpTo(CurrentRotation, GoalRotation, InDeltaSeconds, SwaySpeed + FMath::Abs(DeltaYaw) * SwaySpeedRotationMul));
}*/
//~ End Sway
