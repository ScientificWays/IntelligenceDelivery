// Scientific Ways

#include "Gameplay/Characters/IDCharacter_Base.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDPlayerController.h"
#include "Framework/IDLevelScriptActor.h"

#include "Gameplay/IDVehicle.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AI/IDCrowdManager.h"
#include "Gameplay/Characters/IDCMC_Base.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"
#include "Gameplay/Characters/FirstPersonMeshComponent.h"
#include "Gameplay/AbilitySystem/IDAttributeSet_Character.h"

#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"

#include "Mapping/Ladder_Spline.h"

AIDCharacter_Base::AIDCharacter_Base(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.SetDefaultSubobjectClass<UIDCMC_Base>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;

	AIControllerClass = AIDAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	BaseCMC = Cast<UIDCMC_Base>(GetCharacterMovement());

	DefaultCapsuleCollisionProfile = TEXT("Pawn");
	GhostModeCapsuleCollisionProfile = TEXT("PawnGhost");
	CapturingCapsuleCollisionProfile = TEXT("PawnCapturing");
	DriverCapsuleCollisionProfile = TEXT("Driver");

	GetCapsuleComponent()->InitCapsuleSize(30.0f, 90.0f);
	GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

	CharacterType = TEXT("Generic");

	CharacterASC = CreateDefaultSubobject<UIDASC_Character>(TEXT("CharacterASC"));
	CharacterASC->SetIsReplicated(true);
	CharacterASC->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	NavigationInvokerComponent = CreateDefaultSubobject<UNavigationInvokerComponent>(TEXT("NavigationInvokerComponent"));
	NavigationInvokerComponent->SetGenerationRadii(5000.0f, 7000.0f);

	SpawnDropItemScriptDelegate.BindUFunction(this, TEXT("K2_OnDropItem"));
	CharacterASC->OnDropItemDelegate.Add(SpawnDropItemScriptDelegate);

	FallDamageMinVelocity = 1200.0f;
	FallDamageInitial = 1.0f;
}

//~ Begin Initialize
void AIDCharacter_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
//~ Begin Interact
	DOREPLIFETIME(AIDCharacter_Base, ReplicatedInteractData);
//~ Begin Interact

//~ Begin Vehicle
	DOREPLIFETIME(AIDCharacter_Base, ActiveVehicle);
//~ End Vehicle

//~ Begin Ladder
	DOREPLIFETIME(AIDCharacter_Base, ActiveLadder);
//~ End Ladder

//~ Begin Skin
	DOREPLIFETIME(AIDCharacter_Base, SkinType);
//~ End Skin
}

void AIDCharacter_Base::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	CharacterASC->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag(FName("State.Stumbled")), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AIDCharacter_Base::OnStumbledTagChanged);

	CharacterASC->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag(FName("State.Captured")), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AIDCharacter_Base::OnCapturedTagChanged);
	CharacterASC->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag(FName("State.Capturing")), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AIDCharacter_Base::OnCapturingTagChanged);

	CharacterASC->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag(FName("State.Clinging")), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AIDCharacter_Base::OnClingingTagChanged);

}

void AIDCharacter_Base::BeginPlay() // AActor
{
	Super::BeginPlay();

	IDGameState = GetWorld()->GetGameState<AIDGameState>();

	check(IDGameState);

	if (HasAuthority())
	{
		IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

		check(IDGameMode);

		CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));

		check(CrowdManager);

		GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateLambda([this]
		{
			UIDCrowdManager* CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));

			check(CrowdManager);

			CrowdManager->TryAddCrowdPawn(this);

			if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
			{
				Analyst->TryAddPawnToMovementAnalysis(this);
			}
		}));
	}
	SetupDefaultGameplayEffects();

	UpdateHealthBasedState();

	UpdateLocalTeamBasedData();
}

void AIDCharacter_Base::Tick(float InDeltaTime) // AActor
{
	Super::Tick(InDeltaTime);

	if (CharacterASC->IsFlashlightOn() && bFlashlightRotateToView)
	{
		FlashlightRotateToViewTick(InDeltaTime);
	}
}
//~ End Initialize

//~ Begin Interact
void AIDCharacter_Base::SetInteractData(const FInteractData& InInteractData) // IInteractInterface
{
	ReplicatedInteractData = InInteractData;
}

void AIDCharacter_Base::OnRep_ReplicatedInteractData()
{

}
//~ End Interact

//~ Begin Team
const FTeamIdentity& AIDCharacter_Base::GetTeamIdentity() const // ITeamInterface
{
	AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();

	return IDPlayerState ? IDPlayerState->GetTeamIdentity() : FDefaultTeamIdentity::None;
}

const bool AIDCharacter_Base::IsEnemy(AController* InController) const // ITeamInterface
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
//~ End Team

//~ Begin Controller
void AIDCharacter_Base::NotifyControllerChanged() // APawn
{
	Super::NotifyControllerChanged();

	AController* NewController = GetController();

	if (NewController)
	{
		//ControllerInterface = NewController;

		//check(ControllerInterface);

		CharacterASC->InitAbilityActorInfo(NewController, this);

		UpdateHealthBasedState();
	}
	else
	{
		//ControllerInterface = nullptr;
	}
	if (HasAuthority())
	{
		if (NewController && NewController->IsPlayerController())
		{
			CharacterASC->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
		}
		else
		{
			CharacterASC->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
		}
	}
}

void AIDCharacter_Base::PossessedBy(AController* InController) // APawn
{
	Super::PossessedBy(InController);

	BotController = Cast<AIDAIController>(InController);

	UpdateSkinTypeFromLevelScriptActor();

	UpdateLocalTeamBasedData();
}

void AIDCharacter_Base::UnPossessed()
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

void AIDCharacter_Base::OnRep_PlayerState() // APawn
{
	Super::OnRep_PlayerState();

	UpdateLocalTeamBasedData();
}
//~ End Controller

//~ Begin AbilitySystem
UAbilitySystemComponent* AIDCharacter_Base::GetAbilitySystemComponent() const // IAbilitySystemInterface
{
	return CharacterASC;
}

UIDASC_Character* AIDCharacter_Base::GetCharacterASC() const
{
	return CharacterASC;
}

void AIDCharacter_Base::SetupDefaultGameplayEffects()
{
	check(HasAuthority());

	if (SpawnEffectClass)
	{
		FGameplayEffectSpecHandle StartupEffectHandle = CharacterASC->MakeOutgoingSpec(SpawnEffectClass, 1.0f, CharacterASC->MakeEffectContext());

		CharacterASC->ApplyGameplayEffectSpecToSelf(*StartupEffectHandle.Data.Get());
	}
}

void AIDCharacter_Base::OnStumbledTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	const bool bNewStumbled = InNewCount > 0;

	if (bNewStumbled != bStumbled)
	{
		bStumbled = bNewStumbled;

		CharacterASC->SetInventoryDisable(bStumbled);
	}
}

void AIDCharacter_Base::OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	const bool bNewCaptured = InNewCount > 0;

	if (bNewCaptured != bCaptured)
	{
		bCaptured = bNewCaptured;

		CharacterASC->SetInventoryDisable(bCaptured);
	}
}

void AIDCharacter_Base::OnCapturingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	const bool bNewCapturing = InNewCount > 0;

	if (bNewCapturing != bCapturing)
	{
		bCapturing = bNewCapturing;

		if (bCapturing)
		{
			check(InNewCount == 1);

			BaseCMC->SetMovementMode(EMovementMode::MOVE_None);

			GetCapsuleComponent()->SetCollisionProfileName(CapturingCapsuleCollisionProfile);
		}
		else
		{
			BaseCMC->SetMovementMode(EMovementMode::MOVE_Walking);

			GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);
		}
	}
}
//~ End AbilitySystem

//~ Begin Health
bool AIDCharacter_Base::IsFullHealth() const // ICharacterInterface
{
	const UIDAttributeSet_Character* AttributeSet = CharacterASC->GetAttributeSet<UIDAttributeSet_Character>();

	check(AttributeSet);

	return AttributeSet->GetHealth() == AttributeSet->GetMaxHealth();
}

bool AIDCharacter_Base::IsZeroHealth() const // ICharacterInterface
{
	const UIDAttributeSet_Character* AttributeSet = CharacterASC->GetAttributeSet<UIDAttributeSet_Character>();

	check(AttributeSet);

	return AttributeSet->GetHealth() == 0.0f;
}

void AIDCharacter_Base::SetHealth(float InNewHealth)
{
	CharacterASC->SetHealthAttribute(InNewHealth);
}

float AIDCharacter_Base::TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) // AActor
{
	check(HasAuthority());

	float AdjustedDamage = Super::TakeDamage(InDamageAmount, InDamageEvent, InEventInstigator, InDamageCauser);
	CharacterASC->ReceiveDamage(AdjustedDamage, InDamageEvent.DamageTypeClass, InEventInstigator, InDamageCauser);

	return AdjustedDamage;
}

void AIDCharacter_Base::OnHealthChanged(float InNewHealth)
{
	if (!IDGameState)
	{
		return;
	}
	if (InNewHealth == 0.0f)
	{
		if (HasAuthority())
		{
			OnDie();
		}
	}
	UpdateHealthBasedState();
}

void AIDCharacter_Base::OnDie()
{
	check(HasAuthority());

	CharacterASC->CancelAllAbilities();

	CharacterASC->RemoveActiveEffects(FGameplayEffectQuery());

	CharacterASC->RemoveAllItems(true);

	CrowdManager->RemoveCrowdPawn(this);

	IDGameState->OnCharacterDie(GetController(), this, LastHitBy ? LastHitBy->GetPawn() : nullptr);

	OnDieDelegate.Broadcast();

	if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
	{
		Analyst->EndPawnMovementAnalysis(this);
	}
	if (AIDPlayerController* OwnerPlayerController = Cast<AIDPlayerController>(Controller))
	{
		OwnerPlayerController->ChangeState(NAME_Spectating);
	}
	Destroy();
}
//~ End Health

//~ Begin Inventory
void AIDCharacter_Base::K2_OnPickupItem_Implementation(const FInventoryItem& InItem)
{
	
}

void AIDCharacter_Base::K2_OnDropItem_Implementation(const FInventoryItem& InItem)
{
	check(IDGameMode);

	if (IDGameMode->K2_ShouldSpawnItemDrop(GetActorLocation(), InItem))
	{
		UGameplayFunctionLibrary::SpawnItem(this, GetActorTransform(), InItem, true, false);
	}
}
//~ End Inventory

//~ Begin Jump
void AIDCharacter_Base::Jump() // ACharacter
{
	Super::Jump();


}

void AIDCharacter_Base::Landed(const FHitResult& InHitResult) // ACharacter
{
	Super::Landed(InHitResult);

	const FVector& LastUpdateVelocity = BaseCMC->GetLastUpdateVelocity();

	//UE_LOG(LogServer, Log, TEXT("Land VeloctyZ = %f"), LastUpdateVelocity.Z);

	float FallVelocity = -LastUpdateVelocity.Z;

	if (FallVelocity > FallDamageMinVelocity)
	{
		float FallDamage = FallDamageInitial + (FallVelocity - FallDamageMinVelocity) / FallDamageMinVelocity;

		FallDamage = IDGameMode->K2_AdjustFallDamage(this, FallDamage, FallVelocity, InHitResult);

		UGameplayFunctionLibrary::ApplyPointDamage(this, this, FallDamage, FVector::UpVector, InHitResult, GetController(), UDamageType::StaticClass());

		//UE_LOG(LogServer, Log, TEXT("Land FallDamage = %f"), FallDamage);
	}
}
//~ End Jump

//~ Begin Flash
void AIDCharacter_Base::ApplyFlash(float InDuration)
{
	// TODO: Flash non-visual effects, character's reaction animations
}
//~ End Flash

//~ Begin Flashlight
void AIDCharacter_Base::SetFlashlightRotateToView(const bool bNewState)
{
	if (bNewState != bFlashlightRotateToView)
	{
		USpotLightComponent* FlashlightComponent = GetFlashlightComponent();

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

void AIDCharacter_Base::FlashlightRotateToViewTick(float InDeltaTime)
{
	USpotLightComponent* FlashlightComponent = GetFlashlightComponent();

	check(FlashlightComponent);

	FlashlightComponent->SetWorldRotation(GetViewRotation());
}
//~ Begin Flashlight

//~ Begin Inventory
void AIDCharacter_Base::K2_OnTraceShootEvade_Implementation(float InEvadedDamage)
{

}
//~ End Inventory

//~ Begin Skin
void AIDCharacter_Base::SetSkinType(ECharacterSkinType InType)
{
	if (const FPrimitiveMaterialData* SkinMaterialData = SkinMaterialDataMap.Find(InType))
	{
		UGameplayFunctionLibrary::ApplyPrimitiveMaterialData(GetThirdPersonMesh(), *SkinMaterialData);
	}
}

void AIDCharacter_Base::UpdateSkinTypeFromLevelScriptActor()
{
	if (SkinMaterialDataMap.Num())
	{
		AIDLevelScriptActor* IDLevelScriptActor = Cast<AIDLevelScriptActor>(GetWorld()->GetLevelScriptActor());

		check(IDLevelScriptActor);

		SetSkinType(IDLevelScriptActor->K2_GetCharacterSkinType(this));
	}
}

void AIDCharacter_Base::OnRep_SkinType()
{
	SetSkinType(SkinType);
}
//~ End Skin

//~ Begin Animation
UIDAnimInstance_FirstPerson* AIDCharacter_Base::GetFirstPersonAnimInstance() const
{
	return GetFirstPersonMesh() ? Cast<UIDAnimInstance_FirstPerson>(GetFirstPersonMesh()->GetAnimInstance()) : nullptr;
}

UIDAnimInstance_ThirdPerson* AIDCharacter_Base::GetThirdPersonAnimInstance() const
{
	return GetThirdPersonMesh() ? Cast<UIDAnimInstance_ThirdPerson>(GetThirdPersonMesh()->GetAnimInstance()) : nullptr;
}

UIDAnimInstance_Item* AIDCharacter_Base::GetFirstPersonActiveItemAnimInstance() const
{
	return CharacterASC->GetFirstPersonActiveItemAnimInstance();
}

UIDAnimInstance_Item* AIDCharacter_Base::GetThirdPersonActiveItemAnimInstance() const
{
	return CharacterASC->GetThirdPersonActiveItemAnimInstance();
}
//~ End Animation

//~ Begin Vehicle
bool AIDCharacter_Base::TryEnterVehicle(AIDVehicle* InVehicle)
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

bool AIDCharacter_Base::TryLeaveVehicle()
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

void AIDCharacter_Base::HandleEnterVehicle()
{
	check(HasAuthority());

	bUseControllerRotationYaw = false;

	BaseCMC->SetMovementMode(MOVE_None);

	CharacterASC->SetLooseGameplayTagCount(FGameplayTag::RequestGameplayTag(FName("State.Driving")), 1);

	check(GetCapsuleComponent()->GetCollisionProfileName() != GhostModeCapsuleCollisionProfile);

	GetCapsuleComponent()->SetCollisionProfileName(DriverCapsuleCollisionProfile);

	const FName& AttachmentSocket = ActiveVehicle->GetDriverSeatData().AttachmentSocket;

	AttachToActor(ActiveVehicle, FAttachmentTransformRules::SnapToTargetNotIncludingScale, AttachmentSocket);

	SetActorLocation(ActiveVehicle->GetDriverAttachmentTransform().GetTranslation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));
}

void AIDCharacter_Base::HandleLeaveVehicle()
{
	check(HasAuthority());

	bUseControllerRotationYaw = true;

	BaseCMC->SetMovementMode(EMovementMode::MOVE_Walking);

	CharacterASC->SetLooseGameplayTagCount(FGameplayTag::RequestGameplayTag(FName("State.Driving")), 0);

	check(GetCapsuleComponent()->GetCollisionProfileName() != GhostModeCapsuleCollisionProfile);

	GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	const FName& LeaveTeleportSocket = ActiveVehicle->GetDriverSeatData().LeaveTeleportSocket;

	const FTransform& LeaveTeleportTransform = ActiveVehicle->GetVehicleMesh()->GetSocketTransform(LeaveTeleportSocket);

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

void AIDCharacter_Base::OnRep_ActiveVehicle()
{

}
//~ End Vehicle

//~ Begin Ladder
bool AIDCharacter_Base::IsOnLadder() const
{
	check(BaseCMC);

	return BaseCMC->IsOnLadder();
}

bool AIDCharacter_Base::TryEnterLadder(ALadder_Spline* InLadder)
{
	if (ActiveLadder)
	{
		if (!TryLeaveLadder())
		{
			return false;
		}
	}
	if (IDGameState->K2_CanCharacterEnterLadder(this, InLadder))
	{
		ActiveLadder = InLadder;

		if (CharacterASC->TryActivateLadderAbility())
		{
			return true;
		}
		else
		{
			ActiveLadder = nullptr;
		}
	}
	return false;
}

bool AIDCharacter_Base::TryLeaveLadder()
{
	if (ActiveLadder)
	{
		if (IDGameState->K2_CanCharacterLeaveLadder(this, ActiveLadder))
		{
			if (CharacterASC->TryCancelLadderAbility())
			{
				return true;
			}
		}
	}
	return false;
}

void AIDCharacter_Base::OnLeaveLadder()
{
	if (ActiveLadder)
	{
		ActiveLadder = nullptr;
	}
}

void AIDCharacter_Base::OnRep_ActiveLadder()
{

}
//~ End Ladder

//~ Begin Cling
bool AIDCharacter_Base::IsClinging() const
{
	check(BaseCMC);

	return BaseCMC->IsClinging();
}

bool AIDCharacter_Base::TryJumpOffClingSurface()
{
	if (IsClinging())
	{
		LaunchCharacter(-GetActorForwardVector() * BaseCMC->ClingJumpOffVelocity, true, false);

		return true;
	}
	else
	{
		return false;
	}
}

void AIDCharacter_Base::OnClingingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	/*const bool bNewClinging = InNewCount > 0;

	if (bNewClinging != bClinging)
	{
		bClinging = bNewClinging;

		if (bClinging)
		{
			check(InNewCount == 1);

			//bUseControllerRotationYaw = false;
		}
		else
		{
			//bUseControllerRotationYaw = true;
		}
	}*/
}
//~ End Cling
