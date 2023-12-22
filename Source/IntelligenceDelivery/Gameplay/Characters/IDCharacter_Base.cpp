// Scientific Ways

#include "Gameplay/Characters/IDCharacter_Base.h"

#include "AI/IDCrowdManager.h"
#include "AI/Tactics/IDTactic.h"
#include "AI/IDAIController_Character.h"

#include "Animation/AnimationFunctionLibrary.h"
#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"

#include "Assets/Inventory/ItemDataAsset.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
//#include "Framework/IDLevelScriptActor.h"

#include "Gameplay/IDVehicle.h"
#include "Gameplay/IDDamageType_Fall.h"
#include "Gameplay/Characters/IDCMC_Base.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/HiddenInGameManagerComponent.h"
#include "Gameplay/Characters/FirstPersonMeshComponent.h"
#include "Gameplay/Characters/ThirdPersonMeshPivotComponent.h"

#include "GAS/IDGameplayTags.h"
#include "GAS/IDASC_Character.h"

#include "Mapping/Ladder_Spline.h"

AIDCharacter_Base::AIDCharacter_Base(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.SetDefaultSubobjectClass<UIDCMC_Base>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;

	AIControllerClass = AIDAIController_Character::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	BaseEyeHeight = 70.0f;

	BaseCMC = Cast<UIDCMC_Base>(GetCharacterMovement());

	DefaultCapsuleCollisionProfile = TEXT("Pawn");
	CapturingCapsuleCollisionProfile = TEXT("PawnCapturing");
	InVehicleCapsuleCollisionProfile = TEXT("InVehicle");

	ThirdPersonMeshPivot = CreateDefaultSubobject<UThirdPersonMeshPivotComponent>(TEXT("ThirdPersonMeshPivot"));
	ThirdPersonMeshPivot->SetUsingDelayedRotation(false);
	ThirdPersonMeshPivot->SetupAttachment(RootComponent);

	GetThirdPersonMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
	GetThirdPersonMesh()->SetupAttachment(ThirdPersonMeshPivot);

	CharacterASC = CreateDefaultSubobject<UIDASC_Character>(TEXT("CharacterASC"));
	CharacterASC->SetIsReplicated(true);
	CharacterASC->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	HiddenInGameManagerComponent = CreateDefaultSubobject<UHiddenInGameManagerComponent>(TEXT("HiddenInGameManagerComponent"));

	GetCapsuleComponent()->InitCapsuleSize(30.0f, 90.0f);
	GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

	CharacterType = TEXT("Generic");
	CharacterDisplayName = FText::GetEmpty();
	DefaultTeamIdentity = FTeamIdentity::None;

	NavigationInvokerComponent = CreateDefaultSubobject<UNavigationInvokerComponent>(TEXT("NavigationInvokerComponent"));
	NavigationInvokerComponent->SetGenerationRadii(5000.0f, 7000.0f);
}

//~ Begin Editor
#if WITH_EDITOR
void AIDCharacter_Base::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, DefaultTeamIdentity))
		{
			DefaultTeamIdentity.UniqueSlotIndex = INDEX_NONE;
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, DefaultCapsuleCollisionProfile))
		{
			GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Replication
void AIDCharacter_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
//~ Begin Interact
	DOREPLIFETIME(ThisClass, ReplicatedInteractData);
//~ Begin Interact

//~ Begin Vehicle
	DOREPLIFETIME(ThisClass, ActiveVehicle);
//~ End Vehicle

//~ Begin Ladder
	DOREPLIFETIME(ThisClass, ActiveLadder);
//~ End Ladder
}
//~ End Replication

//~ Begin Initialize
void AIDCharacter_Base::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	ThirdPersonMeshPivot->SetTargetMeshComponent(GetThirdPersonMesh());
	ThirdPersonMeshPivot->SetTargetCMC(GetBaseCMC());

	AddFirstPersonComponent(GetFirstPersonMesh());
	AddThirdPersonComponent(GetThirdPersonMesh());

	CharacterASC->RegisterGameplayTagEvent(FIDGameplayTags::State_Capturing, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnCapturingTagChanged);
	CharacterASC->RegisterGameplayTagEvent(FIDGameplayTags::MovementMode, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnMovementModeTagChanged);
}

void AIDCharacter_Base::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);

	if (ThirdPersonMeshPivot->IsUsingDelayedRotation())
	{
		ThirdPersonMeshPivot->SetWorldRotation(GetActorRotation());
	}
	else
	{
		ThirdPersonMeshPivot->SetRelativeRotation(FRotator::ZeroRotator);
	}
}

void AIDCharacter_Base::BeginPlay() // AActor
{
	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	ensure(IDGameState);

	GetThirdPersonMesh()->OnAnimInitialized.AddDynamic(this, &AIDCharacter_Base::OnThirdPersonMeshAnimInstanceInitialize);
	OnThirdPersonMeshAnimInstanceInitialize();

	CharacterASC->OnDropItemDelegate.AddDynamic(this, &AIDCharacter_Base::BP_OnDropItem);
	CharacterASC->InitAbilityActorInfo(GetOwner() ? GetOwner() : this, this);
	CharacterASC->UpdateLocalThirdPersonAnimationState();

	if (HasAuthority())
	{
		IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
		check(IDGameMode);

		IDCrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));

		if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
		{
			Analyst->OnCharacterSpawned(this);
			Analyst->TryAddPawnToMovementAnalysis(this);
		}
		TWeakObjectPtr<ThisClass> WeakThis = this;
		GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateLambda([WeakThis]
		{
			ThisClass* This = WeakThis.Get();
			if (This && This->IDCrowdManager)
			{
				This->IDCrowdManager->RequestAddCrowdPawn(This);
			}
		}));
	}
	BP_UpdateHealthBasedState(GetHealth(), HealthStateColor);
	HandleStateFullUpdate();
	Super::BeginPlay();
}

void AIDCharacter_Base::Tick(float InDeltaSeconds) // AActor
{
	Super::Tick(InDeltaSeconds);

	if (CharacterASC->IsFlashlightOn() && bFlashlightRotateToView)
	{
		FlashlightRotateToViewTick(InDeltaSeconds);
	}
}

void AIDCharacter_Base::EndPlay(const EEndPlayReason::Type InReason) // AActor
{
	SetInteractData(FInteractData());

	if (HasAuthority())
	{
		if (IDCrowdManager)
		{
			IDCrowdManager->RequestRemoveCrowdPawn(this);
		}
		if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
		{
			if (Analyst->GetAliveCharacterArray().Contains(this)) // Looks like this character did not EndPlay via Kill() path
			{
				Analyst->OnCharacterDiedOrEndedPlay(this);
			}
			Analyst->EndPawnMovementAnalysis(this);
		}
	}
	Super::EndPlay(InReason);
}
//~ End Initialize

//~ Begin Components
UActorComponent* AIDCharacter_Base::FindComponentByClass(const TSubclassOf<UActorComponent> InComponentClass) const
{
	if (!InComponentClass)
	{
		return nullptr;
	}
	if (HiddenInGameManagerComponent && HiddenInGameManagerComponent->IsA(InComponentClass))
	{
		return HiddenInGameManagerComponent;
	}
	return Super::FindComponentByClass(InComponentClass);
}
//~ End Components

//~ Begin View
FVector AIDCharacter_Base::GetTargetLocation(AActor* InRequestedBy) const // AActor
{
	return GetPawnViewLocation();
}

void AIDCharacter_Base::AddFirstPersonComponent(UPrimitiveComponent* InComponent)
{
	if (InComponent)
	{
		FirstPersonComponentArray.AddUnique(InComponent);
	}
}

void AIDCharacter_Base::RemoveFirstPersonComponent(UPrimitiveComponent* InComponent)
{
	if (InComponent)
	{
		FirstPersonComponentArray.Remove(InComponent);
	}
}

void AIDCharacter_Base::AddThirdPersonComponent(UPrimitiveComponent* InComponent)
{
	if (InComponent)
	{
		ThirdPersonComponentArray.AddUnique(InComponent);
	}
}

void AIDCharacter_Base::RemoveThirdPersonComponent(UPrimitiveComponent* InComponent)
{
	if (InComponent)
	{
		ThirdPersonComponentArray.Remove(InComponent);
	}
}

void AIDCharacter_Base::BecomeViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::BecomeViewTarget(InPlayerController);

	check(CharacterASC);
	CharacterASC->NotifyOwnerBecomeViewTarget(InPlayerController);
}

void AIDCharacter_Base::EndViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::EndViewTarget(InPlayerController);

	check(CharacterASC);
	CharacterASC->NotifyOwnerEndViewTarget(InPlayerController);
}
//~ End View

//~ Begin Interact
void AIDCharacter_Base::SetInteractData(const FInteractData& InInteractData) // IInteractInterface
{
	ReplicatedInteractData = InInteractData;
}

void AIDCharacter_Base::HandleInteractTraceFailed()
{
	if (AIDAIController* OwnerController = GetController<AIDAIController>())
	{
		OwnerController->HandlePawnInteractTraceFailed();
	}
}

void AIDCharacter_Base::OnRep_ReplicatedInteractData(const FInteractData& InOldInteractData)
{
	
}
//~ End Interact

//~ Begin Team
const FTeamIdentity& AIDCharacter_Base::GetTeamIdentity() const // ITeamInterface
{
	AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();
	return IDPlayerState ? IDPlayerState->GetTeamIdentity() : DefaultTeamIdentity;
}

void AIDCharacter_Base::SetTeamIdentity(const FTeamIdentity& InTeamIdentity) // ITeamInderface
{
	if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
	{
		IDPlayerState->SetTeamIdentity(InTeamIdentity);
	}
	else
	{
		DefaultTeamIdentity = InTeamIdentity;
	}
}
//~ End Team

//~ Begin Info
bool AIDCharacter_Base::IsAlive() const
{
	return CharacterASC && CharacterASC->IsAlive();
}
//~ End Info

//~ Begin Controller
void AIDCharacter_Base::PossessedBy(AController* InController) // APawn
{
	UE_LOG(LogServer, Verbose, TEXT("%s AIDCharacter_Base::PossessedBy() Controller: %s"), *GetName(), *InController->GetName());

	Super::PossessedBy(InController);
	check(InController == GetController());

	if (InController->IsPlayerController())
	{
		ensure(BotController->GetPawn() == nullptr);
		CharacterASC->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	}
	else
	{
		BotController = Cast<AIDAIController_Character>(InController);
		ensure(BotController);

		if (BotController)
		{
			BotController->RunBehaviorTree(GetDefaultBehaviorTree());
		}
		CharacterASC->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	}
}

void AIDCharacter_Base::UnPossessed()
{
	UE_LOG(LogServer, Verbose, TEXT("%s AIDCharacter_Base::UnPossessed() Controller: %s"), *GetName(), Controller ? *Controller->GetName() : TEXT("nullptr"));

	CharacterASC->ForceReleaseAllInputs();

	AController* OldController = Controller;
	Super::UnPossessed();

	if (GetWorld()->bIsTearingDown)
	{
		return;
	}
	if (!Controller && BotController && OldController != BotController)
	{
		BotController->Possess(this);
	}
}
//~ End Controller

//~ Begin PlayerState
void AIDCharacter_Base::NotifyPlayerStateChanged(AIDPlayerState* InIDPlayerState)
{
	check(CharacterASC);
	CharacterASC->InitAbilityActorInfo(InIDPlayerState ? InIDPlayerState : (AActor*)this, this);

	//UpdateSkinTypeFromLevelScriptActor();
	HandleStateFullUpdate();
}

void AIDCharacter_Base::OnRep_PlayerState() // APawn
{
	Super::OnRep_PlayerState();


}
//~ End PlayerState

//~ Begin AbilitySystem
UAbilitySystemComponent* AIDCharacter_Base::GetAbilitySystemComponent() const // IAbilitySystemInterface
{
	return CharacterASC;
}

UIDASC_Character* AIDCharacter_Base::GetCharacterASC() const
{
	return CharacterASC;
}

void AIDCharacter_Base::OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	if (HasAuthority())
	{
		if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
		{
			if (InNewCount > 0)
			{
				Analyst->OnCharacterCaptured(this);
			}
			else
			{	// Can be false when UnCaptured by OnCharacterDiedOrEndedPlay()
				if (Analyst->GetCapturedCharacterArray().Contains(this))
				{
					Analyst->OnCharacterUnCaptured(this);
				}
			}
		}
	}
}

void AIDCharacter_Base::OnCapturingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	UpdateCapsuleCollisionProfile();
	UAISense_Hearing::ReportNoiseEvent(this, GetActorLocation(), 1.0f, this, 1000.0f);
}

float AIDCharacter_Base::BP_GetFirearmSpreadMultiplier_Implementation(float InSpread, const UFirearmDataAsset* InFirearmAsset) const
{
	return 1.0f;
}

float AIDCharacter_Base::BP_GetTakenDamageMultiplier_Implementation(float InDamage, const FReceiveDamageData& InReceiveDamageData) const
{
	return 1.0f;
}
//~ End AbilitySystem

//~ Begin GameplayTags
void AIDCharacter_Base::GetOwnedGameplayTags(FGameplayTagContainer& OutTagContainer) const // IGameplayTagAssetInterface
{
	check(CharacterASC);
	return CharacterASC->GetOwnedGameplayTags(OutTagContainer);
}

bool AIDCharacter_Base::HasMatchingGameplayTag(FGameplayTag InTagToCheck) const // IGameplayTagAssetInterface
{
	return CharacterASC->HasMatchingGameplayTag(InTagToCheck);
}

bool AIDCharacter_Base::HasAllMatchingGameplayTags(const FGameplayTagContainer& InTagContainer) const // IGameplayTagAssetInterface
{
	return CharacterASC->HasAllMatchingGameplayTags(InTagContainer);
}

bool AIDCharacter_Base::HasAnyMatchingGameplayTags(const FGameplayTagContainer& InTagContainer) const // IGameplayTagAssetInterface
{
	return CharacterASC->HasAnyMatchingGameplayTags(InTagContainer);
}
//~ End GameplayTags

//~ Begin GameplayCue
void AIDCharacter_Base::HandleGameplayCue(UObject* InSelf, FGameplayTag InGameplayCueTag, EGameplayCueEvent::Type InEventType, const FGameplayCueParameters& InParameters) // IGameplayCueInterface
{

}
//~ End GameplayCue

//~ Begin Health
float AIDCharacter_Base::GetHealth() const
{
	return CharacterASC->GetHealth();
}

float AIDCharacter_Base::GetRestorableHealth() const
{
	return CharacterASC->GetRestorableHealth();
}

float AIDCharacter_Base::GetMaxHealth() const
{
	return CharacterASC->GetMaxHealth();
}

bool AIDCharacter_Base::IsFullHealth() const
{
	return CharacterASC->IsFullHealth();
}

void AIDCharacter_Base::AddHealth(float InHealth)
{
	CharacterASC->AddHealth(InHealth);
}

void AIDCharacter_Base::SetHealth(float InHealth)
{
	CharacterASC->SetHealth(InHealth);
}

void AIDCharacter_Base::SetRestorableHealth(float InHealth)
{
	CharacterASC->SetRestorableHealth(InHealth);
}

float AIDCharacter_Base::TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) // AActor
{
	check(HasAuthority());

	FHitResult HitResult;
	FVector Direction;
	InDamageEvent.GetBestHitInfo(this, InEventInstigator, HitResult, Direction);

	float AdjustedDamage = Super::TakeDamage(InDamageAmount, InDamageEvent, InEventInstigator, InDamageCauser);
	AdjustedDamage = CharacterASC->ReceiveDamage(AdjustedDamage, { Direction, HitResult, InDamageEvent.DamageTypeClass, InEventInstigator, InDamageCauser });

	return AdjustedDamage;
}

void AIDCharacter_Base::OnHealthChanged(float InOldHealth, float InNewHealth)
{
	if (!IDGameState)
	{
		return;
	}
	if (HasAuthority())
	{
		if (InNewHealth == 0.0f)
		{
			OnZeroHealth(InOldHealth);
		}
	}
	BP_UpdateHealthBasedState(InNewHealth, HealthStateColor);
}

void AIDCharacter_Base::OnMaxHealthChanged(float InMaxHealth)
{

}

void AIDCharacter_Base::OnZeroHealth(float InOldHealth)
{
	Kill();
}
//~ End Health

//~ Begin Death
void AIDCharacter_Base::Kill() // IPawnInterface
{
	check(HasAuthority());

	if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::State_Dead))
	{
		return;
	}
	CharacterASC->SetLooseGameplayTagCount(FIDGameplayTags::State_Dead, 1);
	//ApplyRagdollEffect();

	if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
	{
		Analyst->OnCharacterDiedOrEndedPlay(this);
	}
	BP_OnDied();
	IDGameState->HandlePawnDied(this);
	CharacterASC->OnDiedDelegate.Broadcast();
	CharacterASC->DestroyActiveState();

	GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateLambda([this]
	{
		if (IsValid(this))
		{
			Destroy(true);
		}
	}));
}

void AIDCharacter_Base::BP_OnDied_Implementation()
{
	CharacterASC->RemoveAllItems(true);
}
//~ End Death

//~ Begin Inventory
/*int32 AIDCharacter_Base::GetRelevantSlotIndexForWeaponAsset(const UWeaponDataAsset* InWeaponAsset) const
{
	return CharacterASC->GetRelevantSlotIndexForWeaponAsset(InWeaponAsset);
}

bool AIDCharacter_Base::CanPickUpItem(const FItemPickupData& InPickupData, int32 InTargetSlotIndex, const bool bInFalseIfOccupied) const
{
	return CharacterASC->CanPickUpItem(InPickupData, InTargetSlotIndex, bInFalseIfOccupied);
}

bool AIDCharacter_Base::TryPickUpItem(FItemPickupData& InOutPickupData, int32 InTargetSlotIndex, const bool bInReplaceOccupied, const bool bInSwitchToItem)
{
	return CharacterASC->TryPickUpItem(InOutPickupData, InTargetSlotIndex, bInReplaceOccupied, bInSwitchToItem);
}

bool AIDCharacter_Base::CanPickUpAmmoFromWeapon(const FItemPickupData& InPickupData) const
{
	return CharacterASC->CanPickUpAmmoFromWeapon(InPickupData);
}

bool AIDCharacter_Base::TryPickUpAmmoFromWeapon(FItemPickupData& InOutPickupData, const bool bInUnlimitedPickup)
{
	return CharacterASC->TryPickUpAmmoFromWeapon(InOutPickupData, bInUnlimitedPickup);
}

int32 AIDCharacter_Base::GetCurrentReserveAmmoByAmmoAsset(const UAmmoDataAsset* InAsset) const
{
	return CharacterASC->GetCurrentReserveAmmoByAmmoAsset(InAsset);
}

int32 AIDCharacter_Base::GetMaxReserveAmmoByAmmoAsset(const UAmmoDataAsset* InAsset) const
{
	return CharacterASC->GetMaxReserveAmmoByAmmoAsset(InAsset);
}*/

void AIDCharacter_Base::BP_OnDropItem_Implementation(const FItemPickupData& InPickupData, float InDropImpulseMul)
{
	if (InPickupData.Asset == nullptr || !InPickupData.Asset->bHasPickup)
	{
		return;
	}
	check(IDGameMode && CharacterASC);

	USkeletalMeshComponent* ActiveWeaponMesh = IsPlayerCharacter() ? CharacterASC->GetFirstPersonActiveWeaponMesh() : CharacterASC->GetThirdPersonActiveWeaponMesh();
	check(ActiveWeaponMesh);
	FTransform ItemTransform = ActiveWeaponMesh->GetSocketTransform(FName(TEXT("DropTransform")));

	if (IDGameMode->K2_ShouldSpawnItemDrop(InPickupData, GetActorLocation(), this))
	{
		UGameplayFunctionLibrary::SpawnItem(this, InPickupData, ItemTransform, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn, true, false, false, this, InDropImpulseMul);
	}
}
//~ End Inventory

//~ Begin Movement
void AIDCharacter_Base::OnMovementModeTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	UpdateCharacterMovementMode();
}

void AIDCharacter_Base::UpdateCharacterMovementMode()
{
	if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::MovementMode_None))
	{
		BaseCMC->SetMovementMode(EMovementMode::MOVE_None);
	}
	else if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::MovementMode_Walking))
	{
		BaseCMC->SetMovementMode(EMovementMode::MOVE_Walking);
	}
	else if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::MovementMode_NavWalking))
	{
		BaseCMC->SetMovementMode(EMovementMode::MOVE_NavWalking);
	}
	else if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::MovementMode_Falling))
	{
		BaseCMC->SetMovementMode(EMovementMode::MOVE_Falling);
	}
	else if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::MovementMode_Swimming))
	{
		BaseCMC->SetMovementMode(EMovementMode::MOVE_Swimming);
	}
	else if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::MovementMode_Flying))
	{
		BaseCMC->SetMovementMode(EMovementMode::MOVE_Flying);
	}
	else if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::MovementMode_Custom_Ladder))
	{
		BaseCMC->SetMovementMode(EMovementMode::MOVE_Custom, static_cast<uint8>(EIDCustomMovementMode::Ladder));
	}
	else if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::MovementMode_Custom_Cling))
	{
		BaseCMC->SetMovementMode(EMovementMode::MOVE_Custom, static_cast<uint8>(EIDCustomMovementMode::Cling));
	}
	else if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::MovementMode_Custom_InVehicle))
	{
		BaseCMC->SetMovementMode(EMovementMode::MOVE_Custom, static_cast<uint8>(EIDCustomMovementMode::InVehicle));
	}
	else
	{
		BaseCMC->SetMovementMode(EMovementMode::MOVE_Walking);
	}
	UpdateCapsuleCollisionProfile();
}
//~ End Movement

//~ Begin Jump
void AIDCharacter_Base::Jump() // ACharacter
{
	Super::Jump();


}

void AIDCharacter_Base::Landed(const FHitResult& InHitResult) // ACharacter
{
	Super::Landed(InHitResult);

	if (HasAuthority())
	{
		const FVector& LastUpdateVelocity = BaseCMC->GetLastUpdateVelocity();
		float FallVelocity = -LastUpdateVelocity.Z;
		//UE_LOG(LogServer, Log, TEXT("Land FallVelocity = %f"), FallVelocity);

		if (const TObjectPtr<UCurveFloat>& SampleVelocityToFallDamageCurve = VelocityToFallDamageCurveOverride ? VelocityToFallDamageCurveOverride : IDGameState->GetClassData().VelocityToFallDamageCurve)
		{
			float FallDamage = SampleVelocityToFallDamageCurve->GetFloatValue(FallVelocity);
			FallDamage = IDGameState->K2_AdjustFallDamage(this, FallDamage, FallVelocity, InHitResult);
			UGameplayFunctionLibrary::ApplyPointDamage(InHitResult.GetActor(), this, FallDamage, FVector::UpVector, InHitResult, GetController(), UIDDamageType_Fall::StaticClass());
			//UE_LOG(LogServer, Log, TEXT("Land FallDamage = %f"), FallDamage);
		}
	}
}
//~ End Jump

//~ Begin Meshes
float AIDCharacter_Base::GetThirdPersonMeshRotationDeltaYaw() const
{
	return ThirdPersonMeshPivot->GetRotationDeltaYaw();
}
//~ End Meshes

//~ Begin AI
void AIDCharacter_Base::GetOwnerStateSet(TSet<FName>& OutStateSet) const
{
	if (AIDAIController* OwnerController = GetController<AIDAIController>())
	{
		OutStateSet = OwnerController->GetStateSet();
	}
}

void AIDCharacter_Base::NotifyAIStateStart(const FName& InStateName, const bool bInFromOwnerChange) // IPawnInterface
{
	K2_OnAIStateStart(InStateName, bInFromOwnerChange);
}

void AIDCharacter_Base::NotifyAIStateEnd(const FName& InStateName, const bool bInFromOwnerChange) // IPawnInterface
{
	K2_OnAIStateEnd(InStateName, bInFromOwnerChange);
}
//~ End AI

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

bool AIDCharacter_Base::TryActivateFlashlight()
{
	check(CharacterASC && HasAuthority());
	return CharacterASC->TryActivateFlashlightAbility();
}

bool AIDCharacter_Base::TryDeactivateFlashlight()
{
	check(CharacterASC && HasAuthority());
	return CharacterASC->TryCancelFlashlightAbility();
}

void AIDCharacter_Base::FlashlightRotateToViewTick(float InDeltaSeconds)
{
	USpotLightComponent* FlashlightComponent = GetFlashlightComponent();
	check(FlashlightComponent);
	FlashlightComponent->SetWorldRotation(GetViewRotation());
}
//~ Begin Flashlight

//~ Begin Skin
/*void AIDCharacter_Base::SetSkinType(ECharacterSkinType InType)
{
	if (const FPrimitiveMaterialData* SkinMaterialData = SkinMaterialDataMap.Find(InType))
	{
		SkinType = InType;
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
}*/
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

UIDAnimInstance_Weapon* AIDCharacter_Base::GetFirstPersonActiveWeaponAnimInstance() const
{
	return CharacterASC->GetFirstPersonActiveWeaponAnimInstance();
}

UIDAnimInstance_Weapon* AIDCharacter_Base::GetThirdPersonActiveWeaponAnimInstance() const
{
	return CharacterASC->GetThirdPersonActiveWeaponAnimInstance();
}

bool AIDCharacter_Base::GetDesiredHandSocketTransform(FTransform& OutTransform) const
{
	if (ActiveVehicle)
	{
		OutTransform = ActiveVehicle->GetDriverHandAttachmentTransform();
		return true;
	}
	return false;
}

void AIDCharacter_Base::OnThirdPersonMeshAnimInstanceInitialize()
{
	UAnimationFunctionLibrary::SetCharacterDefaultStaticAnimationData(this, FFirstPersonStaticAnimationData::None, DefaultThirdPersonStaticAnimationData, true);
}
//~ End Animation

//~ Begin Ragdoll
bool AIDCharacter_Base::IsRagdoll() const
{
	return CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::State_Ragdoll);
}
	
void AIDCharacter_Base::ApplyRagdollEffect()
{
	if (const TSubclassOf<UGameplayEffect>& RagdollEffectClass = IDGameState->GetClassData().RagdollEffectClass)
	{
		if (!Server_RagdollActiveEffectHandle.IsValid())
		{
			Server_RagdollActiveEffectHandle = CharacterASC->TryApplyGameplayEffectByClass(RagdollEffectClass);
		}
	}
}

void AIDCharacter_Base::RemoveRagdollEffect()
{
	if (const TSubclassOf<UGameplayEffect>& RagdollEffectClass = IDGameState->GetClassData().RagdollEffectClass)
	{
		if (Server_RagdollActiveEffectHandle.IsValid())
		{
			CharacterASC->RemoveActiveGameplayEffect(Server_RagdollActiveEffectHandle);
			Server_RagdollActiveEffectHandle.Invalidate();
		}
	}
}

void AIDCharacter_Base::OnRagdollTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	HandleRagdollChanged();
}

void AIDCharacter_Base::HandleRagdollChanged()
{
	if (IsRagdoll())
	{
		GetThirdPersonMesh()->SetSimulatePhysics(true);
	}
	else
	{
		GetThirdPersonMesh()->SetSimulatePhysics(false);
	}
}
//~ End Ragdoll

//~ Begin Vehicle
bool AIDCharacter_Base::IsInVehicle() const
{
	return BaseCMC->IsInVehicle();
}

bool AIDCharacter_Base::TryEnterVehicle(AIDVehicle* InVehicle)
{
	check(HasAuthority());
	check(IDGameMode && IDGameState);

	if (ActiveVehicle)
	{
		UE_LOG(LogServer, Warning, TEXT("AIDCharacter_Base::TryEnterVehicle() %s can't enter vehicle %s because already in %s"), *GetName(), *InVehicle->GetName(), *ActiveVehicle->GetName());
		return false;
	}
	if (!IDGameState->K2_CanCharacterEnterVehicle(this, InVehicle))
	{
		UE_LOG(LogServer, Verbose, TEXT("AIDCharacter_Base::TryEnterVehicle() %s can't enter vehicle %s because gamemode prevents"), *GetName(), *InVehicle->GetName());
		return false;
	}
	ActiveVehicle = InVehicle;
	HandleEnterVehicle();
	IDGameMode->K2_PostCharacterEnterVehicle(this, ActiveVehicle);

	UE_LOG(LogServer, Verbose, TEXT("AIDCharacter_Base::TryEnterVehicle() %s successfully entered vehicle %s"), *GetName(), *ActiveVehicle->GetName());

	OnActiveVehicleChangedDelegate.Broadcast();
	return true;
}

bool AIDCharacter_Base::TryLeaveActiveVehicle(const bool bInForce)
{
	check(HasAuthority());
	check(IDGameMode && IDGameState);

	if (!ActiveVehicle)
	{
		UE_LOG(LogServer, Warning, TEXT("AIDCharacter_Base::TryLeaveActiveVehicle() %s can't leave vehicle because there's no vehicle"), *GetName());
		return false;
	}
	if (!bInForce && !IDGameState->K2_CanCharacterLeaveVehicle(this, ActiveVehicle))
	{
		UE_LOG(LogServer, Verbose, TEXT("AIDCharacter_Base::TryEnterVehicle() %s can't leave vehicle %s because gamemode prevents"), *GetName(), *ActiveVehicle->GetName());
		return false;
	}
	HandleLeaveVehicle();
	IDGameMode->K2_PostCharacterLeaveVehicle(this, ActiveVehicle);

	UE_LOG(LogServer, Verbose, TEXT("AIDCharacter_Base::TryLeaveActiveVehicle() %s successfully left vehicle %s"), *GetName(), *ActiveVehicle->GetName());
	ActiveVehicle = nullptr;

	OnActiveVehicleChangedDelegate.Broadcast();
	return true;
}

void AIDCharacter_Base::HandleEnterVehicle()
{
	check(HasAuthority());

	ThirdPersonMeshPivot->IncrementForceUpdateRotationDeltaYawCounter();
	ThirdPersonMeshPivot->IncrementForceDisableRotationCounter();

	if (Server_VehicleActiveEffectHandle.IsValid())
	{
		CharacterASC->RemoveActiveGameplayEffect(Server_VehicleActiveEffectHandle);
	}
	check(IDGameState->GetClassData().VehicleEffectClass);
	Server_VehicleActiveEffectHandle = CharacterASC->TryApplyGameplayEffectByClass(IDGameState->GetClassData().VehicleEffectClass);

	ActiveVehicle->HandleCharacterEnter(this, INDEX_NONE);

	const FName& AttachmentSocket = ActiveVehicle->GetDriverSeatData().AttachmentSocket;
	AttachToActor(ActiveVehicle, FAttachmentTransformRules::SnapToTargetNotIncludingScale, AttachmentSocket);
	SetActorLocation(ActiveVehicle->GetDriverAttachmentTransform().GetTranslation() + FVector(0.0f, 0.0f, GetDefaultHalfHeight()));
}

void AIDCharacter_Base::HandleLeaveVehicle()
{
	check(HasAuthority());

	ThirdPersonMeshPivot->DecrementForceUpdateRotationDeltaYawCounter();
	ThirdPersonMeshPivot->DecrementForceDisableRotationCounter();

	if (Server_VehicleActiveEffectHandle.IsValid())
	{
		CharacterASC->RemoveActiveGameplayEffect(Server_VehicleActiveEffectHandle);
		Server_VehicleActiveEffectHandle.Invalidate();
	}
	ActiveVehicle->HandleCharacterLeave(this);
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	FTransform LeaveTeleportTransform = ActiveVehicle->GetLeaveTeleportTransform();
	FVector TeleportLocation = LeaveTeleportTransform.GetLocation() + FVector(0.0f, 0.0f, GetDefaultHalfHeight());
	FRotator TeleportRotation = LeaveTeleportTransform.Rotator();

	TeleportRotation.Pitch = 0.0f;
	TeleportRotation.Roll = 0.0f;

	if (!TeleportTo(TeleportLocation, TeleportRotation))
	{
		TeleportTo(TeleportLocation, TeleportRotation, false, true);
	}
	if (ActiveVehicle->ShouldUpdateViewRotationOnLeave() && Controller)
	{
		Controller->SetControlRotation(TeleportRotation);
	}
}

void AIDCharacter_Base::OnRep_ActiveVehicle()
{
	OnActiveVehicleChangedDelegate.Broadcast();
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
	check(HasAuthority());

	if (BaseCMC->IsLadderOnCooldown())
	{
		return false;
	}
	if (ActiveLadder)
	{
		if (ActiveLadder == InLadder || !TryLeaveActiveLadder())
		{
			return false;
		}
	}
	if (InLadder->CanCharacterInteractWithLadder(this, true))
	{
		ActiveLadder = InLadder;

		if (BotController && IsBotControlled())
		{
			ActiveLadder->UpdateLadderMovementDirectionForAI(this);
		}
		if (CharacterASC->TryActivateLadderAbility())
		{
			ActiveLadder->OnEnterDelegate.Broadcast(this);
			OnActiveLadderChangedDelegate.Broadcast();
			return true;
		}
		else
		{
			ActiveLadder = nullptr;
		}
	}
	return false;
}

bool AIDCharacter_Base::TryLeaveActiveLadder(const bool bInForce)
{
	check(HasAuthority());

	if (ActiveLadder)
	{
		if (bInForce || IDGameState->K2_CanCharacterLeaveLadder(this, ActiveLadder))
		{
			ALadder_Spline* OldLadder = ActiveLadder;
			ActiveLadder = nullptr;

			BaseCMC->ActivateLadderCooldown();
			CharacterASC->TryCancelLadderAbility();
			
			if (BotController && IsBotControlled())
			{
				OldLadder->ResumePathFollowing(BotController);
			}
			OldLadder->OnLeaveDelegate.Broadcast(this);
			OnActiveLadderChangedDelegate.Broadcast();
			return true;
		}
	}
	return false;
}

void AIDCharacter_Base::OnRep_ActiveLadder(ALadder_Spline* InOldLadder)
{
	if (InOldLadder)
	{
		if (GetLocalRole() == ENetRole::ROLE_AutonomousProxy)
		{
			BaseCMC->ActivateLadderCooldown();
		}
		InOldLadder->OnLeaveDelegate.Broadcast(this);
	}
	if (ActiveLadder)
	{
		ActiveLadder->OnEnterDelegate.Broadcast(this);
	}
	OnActiveLadderChangedDelegate.Broadcast();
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
//~ End Cling

//~ Begin Collision
void AIDCharacter_Base::UpdateCapsuleCollisionProfile()
{
	if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::State_Capturing))
	{
		GetCapsuleComponent()->SetCollisionProfileName(CapturingCapsuleCollisionProfile);
	}
	else if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::MovementMode_Custom_InVehicle))
	{
		GetCapsuleComponent()->SetCollisionProfileName(InVehicleCapsuleCollisionProfile);
	}
	else
	{
		GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);
	}
}
//~ End Collision
