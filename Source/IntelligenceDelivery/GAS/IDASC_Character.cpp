// Scientific Ways

#include "GAS/IDASC_Character.h"

#include "AI/IDAIController_Character.h"

#include "Animation/IDAnimInstance_Weapon.h"
#include "Animation/AnimationFunctionLibrary.h"
#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"

#include "Assets/Inventory/AmmoDataAsset.h"
#include "Assets/Inventory/ItemDataAsset.h"
#include "Assets/Inventory/MeleeDataAsset.h"
#include "Assets/Inventory/WeaponDataAsset.h"
#include "Assets/Inventory/FirearmDataAsset.h"
#include "Assets/Inventory/PlaceableDataAsset.h"
#include "Assets/Inventory/ThrowableDataAsset.h"
#include "Assets/Inventory/ConsumableDataAsset.h"
#include "Assets/Inventory/CollectableDataAsset.h"

#include "Camera/IDPlayerCameraManager.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/PlayerCharacter.h"
#include "Gameplay/Characters/FirstPersonMeshComponent.h"
#include "Gameplay/CustomBehavior/IDCustomBehavior_CharacterASC.h"

#include "GAS/IDGA_Base.h"
#include "GAS/IDGameplayTags.h"
#include "GAS/IDAttributeSet_Character.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDPlayerController.h"

#include "Widgets/IDWidgetSubsystem.h"

UIDASC_Character::UIDASC_Character()
{
	AttributeSetClass = UIDAttributeSet_Character::StaticClass();

	MaxRelevantWeaponNum = 5;

	bDelayedInventoryInitialize = false;
	InventoryType = EInventoryType::Array;
	InventorySlotNum = 1;

	LastSwitchRequestedSlotIndex = 0;
	LastSwitchMontageStartTime = 0.0f;
	LastSwitchMontageEndTime = 0.0f;

	bScrollInputInverse = false;

	bTryReloadOnFirearmAmmoDepleted = true;

	SprintStaminaDrainSpeed = 20.0f;
}

//~ Begin Replication
void UIDASC_Character::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{	
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, InventoryData);
}
//~ End Replication

//~ Begin Initialize
void UIDASC_Character::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) // UAbilitySystemComponent
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	if (!InAvatarActor)
	{
		return;
	}
	OwnerCharacter = Cast<AIDCharacter_Base>(InAvatarActor ? InAvatarActor : InOwnerActor);
	check(OwnerCharacter);

	//UpdateWeaponData();
	//InitializeScopeSceneCaptureComponent();
}

void UIDASC_Character::InitializeComponent() // UActorComponent
{
	Super::InitializeComponent();
	CharacterCustomBehavior = Cast<UIDCustomBehavior_CharacterASC>(CustomBehavior);
}

void UIDASC_Character::OnRegister() // UActorComponent
{
	Super::OnRegister();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	const UIDAttributeSet_Character* AttributeSet = GetAttributeSet<UIDAttributeSet_Character>();
	check(AttributeSet);
	const_cast<UIDAttributeSet_Character*>(AttributeSet)->OwnerCharacterASC = this;

	MaxWalkSpeedChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetMaxWalkSpeedAttribute()).AddUObject(this, &ThisClass::OnMaxWalkSpeedChanged);
	MaxWalkSpeedCrouchedChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetMaxWalkSpeedCrouchedAttribute()).AddUObject(this, &ThisClass::OnMaxWalkSpeedCrouchedChanged);
	MaxAccelerationChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetMaxAccelerationAttribute()).AddUObject(this, &ThisClass::OnMaxAccelerationChanged);
	BrakingDecelerationWalkingChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetBrakingDecelerationWalkingAttribute()).AddUObject(this, &ThisClass::OnBrakingDecelerationWalkingChanged);
	GravityScaleChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetGravityScaleAttribute()).AddUObject(this, &ThisClass::OnGravityScaleChanged);
	AirControlChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetAirControlAttribute()).AddUObject(this, &ThisClass::OnAirControlChanged);

	RegisterGameplayTagEvent(FIDGameplayTags::State_Aiming, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnAimTagCharged);
	RegisterGameplayTagEvent(FIDGameplayTags::State_Blocking, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnMeleeBlockingTagChanged);
	RegisterGameplayTagEvent(FIDGameplayTags::State_Incapped, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnIncappedTagChanged);
	RegisterGameplayTagEvent(FIDGameplayTags::State_FlashlightOn, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnFlashlightOnTagChanged);
}

void UIDASC_Character::BeginPlay() // UActorComponent
{
	Super::BeginPlay();

	OnPickUpItemDelegate.AddDynamic(this, &UIDASC_Character::BP_OnPickUpItem);
	OnDropItemDelegate.AddDynamic(this, &UIDASC_Character::BP_OnDropItem);

	if (IsOwnerActorAuthoritative())
	{
		const FGameStateClassData& GameStateClassData = IDGameState->GetClassData();
		SetInputAbilities(EIDAbilityInputID::Interact, { GameStateClassData.InteractAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Walk, { GameStateClassData.WalkAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Sprint, { GameStateClassData.SprintAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Jump, { GameStateClassData.JumpAbilityClass, GameStateClassData.ClingAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Crouch, { GameStateClassData.CrouchAbilityClass });
		Server_FlashlightAbilityHandle = AddInputAbility(EIDAbilityInputID::Flashlight, GameStateClassData.FlashlightAbilityClass);
		Server_LadderAbilityHandle = GiveAbility(BuildAbilitySpecFromClass(GameStateClassData.LadderAbilityClass));

		if (!bDelayedInventoryInitialize)
		{
			InitializeInventory();
		}
	}
	UpdateWeaponData();

	if (OwnerCharacter->GetFlashlightComponent())
	{
		UpdateFlashlightAttachment();
	}
	InitializeScopeSceneCaptureComponent();
}

void UIDASC_Character::DestroyActiveState() // UAbilitySystemComponent
{
	Super::DestroyActiveState();
	ResetEquipHolsterState();
}
//~ End Initialize

//~ Begin Team
const FTeamIdentity& UIDASC_Character::GetTeamIdentity() const // UIDASC_Base
{
	check(OwnerCharacter);
	return OwnerCharacter->GetTeamIdentity();
}
//~ End Team
	
//~ Begin Info
void UIDASC_Character::UpdateRelevantWeaponAssetArray()
{
	check(OwnerCharacter);
	RelevantWeaponAssetArray.Empty();

	if (MaxRelevantWeaponNum < 1 || InventoryData.SlotArray.Num() <= 0)
	{
		if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
		{
			IDWidgetSubsystem->OnCharacterRelevantWeaponArrayChanged.Broadcast(OwnerCharacter);
		}
		return;
	}
	check(InventoryData.SlotArray.IsValidIndex(InventoryData.ActiveSlotIndex));
	
	if (const UWeaponDataAsset* ActiveWeaponAsset = InventoryData.SlotArray[InventoryData.ActiveSlotIndex].Weapon.Asset)
	{
		RelevantWeaponAssetArray.Add(const_cast<UWeaponDataAsset*>(ActiveWeaponAsset));

		if (MaxRelevantWeaponNum == 1)
		{
			if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
			{
				IDWidgetSubsystem->OnCharacterRelevantWeaponArrayChanged.Broadcast(OwnerCharacter);
			}
			return;
		}
	}
	if (InventoryType == EInventoryType::Array || InventoryType == EInventoryType::UniqueSlots)
	{
		for (const FInventorySlot& SampleSlot : InventoryData.SlotArray)
		{
			if (const UWeaponDataAsset* SampleWeaponAsset = SampleSlot.Weapon.Asset)
			{
				RelevantWeaponAssetArray.AddUnique(const_cast<UWeaponDataAsset*>(SampleWeaponAsset));

				if (RelevantWeaponAssetArray.Num() >= MaxRelevantWeaponNum)
				{
					break;
				}
			}
		}
	}
	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnCharacterRelevantWeaponArrayChanged.Broadcast(OwnerCharacter);
	}
}
//~ End Info

//~ Begin Attributes
float UIDASC_Character::GetRestorableHealth() const
{
	const UIDAttributeSet_Character* AttributeSet = GetAttributeSet<UIDAttributeSet_Character>();
	check(AttributeSet);
	return AttributeSet->GetRestorableHealth();
}

void UIDASC_Character::SetRestorableHealth(float InHealth)
{
	if (IDGameState == nullptr)
	{
		return;
	}
	if (TSubclassOf<UGameplayEffect> SetRestorableHealthEffectClass = IDGameState->GetClassData().SetRestorableHealthEffectClass)
	{
		TryApplyGameplayEffectByClass(SetRestorableHealthEffectClass, -1.0f, InHealth);
	}
	else
	{
		UE_LOG(LogServer, Warning, TEXT("UIDASC_Character::SetRestorableHealth() SetRestorableHealthEffectClass == nullptr! Can't set restorable health."));
	}
}

void UIDASC_Character::OnHealthChanged(const FOnAttributeChangeData& InData) // UIDASC_Base
{
	Super::OnHealthChanged(InData);
	OwnerCharacter->OnHealthChanged(InData.OldValue, InData.NewValue);
}

void UIDASC_Character::OnMaxHealthChanged(const FOnAttributeChangeData& InData) // UIDASC_Base
{
	Super::OnMaxHealthChanged(InData);
	OwnerCharacter->OnMaxHealthChanged(InData.NewValue);
}

void UIDASC_Character::OnMaxWalkSpeedChanged(const FOnAttributeChangeData& InData)
{
	UCharacterMovementComponent* BaseCMC = OwnerCharacter->GetCharacterMovement();
	BaseCMC->MaxWalkSpeed = InData.NewValue;
}

void UIDASC_Character::OnMaxWalkSpeedCrouchedChanged(const FOnAttributeChangeData& InData)
{
	UCharacterMovementComponent* BaseCMC = OwnerCharacter->GetCharacterMovement();
	BaseCMC->MaxWalkSpeedCrouched = InData.NewValue;
}

void UIDASC_Character::OnMaxAccelerationChanged(const FOnAttributeChangeData& InData)
{
	UCharacterMovementComponent* BaseCMC = OwnerCharacter->GetCharacterMovement();
	BaseCMC->MaxAcceleration = InData.NewValue;
}

void UIDASC_Character::OnBrakingDecelerationWalkingChanged(const FOnAttributeChangeData& InData)
{
	UCharacterMovementComponent* BaseCMC = OwnerCharacter->GetCharacterMovement();
	BaseCMC->BrakingDecelerationWalking = InData.NewValue;
}

void UIDASC_Character::OnGravityScaleChanged(const FOnAttributeChangeData& InData)
{
	UCharacterMovementComponent* BaseCMC = OwnerCharacter->GetCharacterMovement();
	BaseCMC->GravityScale = InData.NewValue;
}

void UIDASC_Character::OnAirControlChanged(const FOnAttributeChangeData& InData)
{
	UCharacterMovementComponent* BaseCMC = OwnerCharacter->GetCharacterMovement();
	BaseCMC->AirControl = InData.NewValue;
}
//~ End Attributes

//~ Begin Tags
void UIDASC_Character::OnStumbledTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	Super::OnStumbledTagChanged(InCallbackTag, InNewCount);
	UpdateInventoryDisabledState();
}

void UIDASC_Character::OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	Super::OnCapturedTagChanged(InCallbackTag, InNewCount);
	UpdateInventoryDisabledState();

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		if (AIDPlayerState* OwnerPlayerState = OwnerCharacter->GetPlayerState<AIDPlayerState>())
		{
			IDWidgetSubsystem->OnPlayerInfoChanged.Broadcast(OwnerPlayerState);
		}
	}
}

void UIDASC_Character::OnIncappedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	if (InNewCount > 0)
	{
		auto TagContainer = FIDGameplayTags::Ability_CancelBy_Incapped.GetTag().GetSingleTagContainer();
		CancelAbilities(&TagContainer);
	}
	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		if (AIDPlayerState* OwnerPlayerState = OwnerCharacter->GetPlayerState<AIDPlayerState>())
		{
			IDWidgetSubsystem->OnPlayerInfoChanged.Broadcast(OwnerPlayerState);
		}
	}
}

void UIDASC_Character::OnAimTagCharged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	UpdateLocalAimingState();
}

void UIDASC_Character::OnMeleeBlockingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	UpdateLocalBlockingState();
}

void UIDASC_Character::UpdateLocalAimingState()
{
	const UFirearmDataAsset* FirearmAsset = GetRelevantWeaponAsset_Template<UFirearmDataAsset>();

	bool bAlternativePose = FirearmAsset && HasMatchingGameplayTag(FIDGameplayTags::State_Aiming);
	float PoseBlendTime = FirearmAsset ? FirearmAsset->AimToggleTime : 0.5f;
	bool bEnableIdleAnimation = FirearmAsset && !FirearmAsset->bUseScopeMaterial;

	UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(OwnerCharacter, bAlternativePose, PoseBlendTime, true, true);
	UAnimationFunctionLibrary::ToggleCharacterEnableIdleAnimation(OwnerCharacter, bEnableIdleAnimation, true, false);
	
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OwnerCharacter))
	{
		PlayerCharacter->UpdateViewingPlayerAimingState();
	}
}

void UIDASC_Character::UpdateLocalBlockingState()
{
	const UMeleeDataAsset* MeleeAsset = GetRelevantWeaponAsset_Template<UMeleeDataAsset>();

	bool bAlternativePose = MeleeAsset && HasMatchingGameplayTag(FIDGameplayTags::State_Blocking);
	float PoseBlendTime = 0.5f;

	if (MeleeAsset)
	{
		PoseBlendTime = HasMatchingGameplayTag(FIDGameplayTags::State_Blocking)
			? MeleeAsset->BlockData.EnterPoseDelay
			: MeleeAsset->BlockData.LeavePoseDelay;
	}
	UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(OwnerCharacter, bAlternativePose, PoseBlendTime, true, true);
}
//~ End Tags

//~ Begin Weapons
const UWeaponDataAsset* UIDASC_Character::GetRelevantWeaponAsset() const // UIDASC_Base
{
	if (CustomBehavior && CustomBehavior->IsGetRelevantWeaponAssetImplemented())
	{
		return CustomBehavior->BP_GetRelevantWeaponAsset(this);
	}
	return GetWeaponBySlotType(ESlotType::Active).Asset;
}
//~ End Weapons

//~ Begin Damage
void UIDASC_Character::PostBlockDamage(float InDamage, const FReceiveDamageData& InData) // UIDASC_Base
{
	IDGameState->OnCharacterBlockedDamage(OwnerCharacter, Cast<AIDCharacter_Base>(InData.Source), InDamage);
}

void UIDASC_Character::PostEvadeDamage(float InDamage, const FReceiveDamageData& InData) // UIDASC_Base
{
	IDGameState->OnCharacterEvadedDamage(OwnerCharacter, Cast<AIDCharacter_Base>(InData.Source), InDamage);
}

void UIDASC_Character::PostTakeDamage(float InDamage, const FReceiveDamageData& InData) // UIDASC_Base
{
	IDGameState->OnCharacterTookDamage(OwnerCharacter, Cast<AIDCharacter_Base>(InData.Source), InDamage);
}
//~ End Damage

//~ Begin ViewTarget
void UIDASC_Character::NotifyOwnerBecomeViewTarget(APlayerController* InPlayerController) // UIDASC_Base
{
	if (InPlayerController->IsLocalController())
	{
		UpdateWeaponData();
	}
}

void UIDASC_Character::NotifyOwnerEndViewTarget(APlayerController* InPlayerController) // UIDASC_Base
{
	if (InPlayerController->IsLocalController())
	{
		//UpdateWeaponData();
	}
}
//~ End ViewTarget

//~ Begin Invetory | Common
void UIDASC_Character::InitializeInventory()
{
	InitializeWeaponsFromWeaponNameArray(InitialWeaponNameArray);
	InitializeReserveAmmoFromNameToNumMap(InitialReserveAmmoNameToNumMap);
}

void UIDASC_Character::ApplyInventoryData(const FInventoryData& InInventoryData)
{
	check(IsOwnerActorAuthoritative());

	TArray<FInventoryWeapon> WeaponArray;
	WeaponArray.Empty(InInventoryData.SlotArray.Num());

	for (const FInventorySlot& SampleSlot : InInventoryData.SlotArray)
	{
		WeaponArray.Add(SampleSlot.Weapon);
	}
	InventoryData.ReserveAmmoArray = InInventoryData.ReserveAmmoArray;
	InitializeInventoryDataFromWeaponArray(WeaponArray);

	LastSwitchRequestedSlotIndex = InInventoryData.ActiveSlotIndex;
	LastSwitchMontageStartTime = 0.0f;
	LastSwitchMontageEndTime = 0.0f;

	TrySwitchWeaponBySlotIndex(InInventoryData.ActiveSlotIndex);
}

bool UIDASC_Character::CanPickUpItem(const FItemPickupData& InPickupData, int32 InTargetSlotIndex, const bool bInFalseIfOccupied) const
{
	if (InPickupData.Asset == nullptr)
	{
		return false;
	}
	if (const UWeaponDataAsset* WeaponAsset = Cast<UWeaponDataAsset>(InPickupData.Asset))
	{
		if (InTargetSlotIndex == INDEX_NONE)
		{
			// Try find suitable slot for weapon
			InTargetSlotIndex = GetRelevantSlotIndexForWeaponAsset(WeaponAsset);
			ensure(InTargetSlotIndex != INDEX_NONE);
		}
		const FInventoryWeapon& CurrentWeapon = GetWeaponBySlotIndex(InTargetSlotIndex);
		return bInFalseIfOccupied
			? (CurrentWeapon.Asset == nullptr)
			: (CurrentWeapon.Asset != WeaponAsset);
	}
	else if (const UAmmoDataAsset* AmmoAsset = Cast<UAmmoDataAsset>(InPickupData.Asset))
	{
		ensureAlwaysMsgf(!InPickupData.Data.IsEmpty() && InPickupData.Data[0], TEXT("UIDASC_Character::CanPickUpItem() Invalid InPickupData.Data: empty or Data[0] <= 0!"));

		/* True if we can pick up more ammo */
		return GetCurrentReserveAmmoByAmmoAsset(AmmoAsset) < GetMaxReserveAmmoByAmmoAsset(AmmoAsset);
	}
	else if (const UCollectableDataAsset* CollectableAsset = Cast<UCollectableDataAsset>(InPickupData.Asset))
	{
		checkNoEntry();
		return false;
	}
	else
	{
		checkNoEntry();
		return false;
	}
}

bool UIDASC_Character::TryPickUpItem(FItemPickupData& InOutPickupData, int32 InTargetSlotIndex, const bool bInReplaceOccupied, const bool bInSwitchToItem)
{
	if (!CanPickUpItem(InOutPickupData, InTargetSlotIndex, !bInReplaceOccupied))
	{
		return false;
	}
	if (IsOwnerActorAuthoritative())
	{
		FItemPickupData PickedUpPart = FItemPickupData::None;

		if (const UWeaponDataAsset* WeaponAsset = Cast<UWeaponDataAsset>(InOutPickupData.Asset))
		{
			if (InTargetSlotIndex == INDEX_NONE)
			{
				InTargetSlotIndex = GetRelevantSlotIndexForWeaponAsset(WeaponAsset);
			}
			check(InTargetSlotIndex != INDEX_NONE); // Should be true if passed CanPickUpItem()
			
			TryDropWeaponBySlotIndex(InTargetSlotIndex);
			SetWeaponBySlotIndex(InTargetSlotIndex, FInventoryWeapon(InOutPickupData));

			// If updated slot index is not active slot index, switch to it
			if (bInSwitchToItem && InTargetSlotIndex != InventoryData.ActiveSlotIndex)
			{
				ResetEquipHolsterState();
				LastSwitchRequestedSlotIndex = InTargetSlotIndex;
				SwitchToRequestedSlotIndex();
			}
			PickedUpPart = InOutPickupData;
			InOutPickupData = FItemPickupData::None;
		}
		else if (const UAmmoDataAsset* AmmoAsset = Cast<UAmmoDataAsset>(InOutPickupData.Asset))
		{
			check(!InOutPickupData.Data.IsEmpty()); // Should be true if passed CanPickUpItem()
			PickedUpPart = InOutPickupData;
			PickedUpPart.Data = { AddReserveAmmoByAmmoAsset(AmmoAsset, InOutPickupData.Data[0]) };
			check(PickedUpPart.Data[0] > 0); // Should be true if passed CanPickUpItem()
			
			InOutPickupData.Data[0] -= PickedUpPart.Data[0];
			check(InOutPickupData.Data[0] >= 0);
			if (InOutPickupData.Data[0] == 0)
			{
				InOutPickupData = FItemPickupData::None;
			}
		}
		else if (const UCollectableDataAsset* CollectableAsset = Cast<UCollectableDataAsset>(InOutPickupData.Asset))
		{
			checkNoEntry();
			return false;
		}
		else
		{
			checkNoEntry();
			return false;
		}
		OnPickUpItemDelegate.Broadcast(PickedUpPart);
	}
	else
	{
		Server_TryPickUpItem(InOutPickupData, InTargetSlotIndex, bInReplaceOccupied, bInSwitchToItem);
	}
	return true;
}

void UIDASC_Character::Server_TryPickUpItem_Implementation(const FItemPickupData& InPickupData, int32 InTargetSlotIndex, const bool bInReplaceOccupied, const bool bInSwitchToItem)
{
	TryPickUpItem(const_cast<FItemPickupData&>(InPickupData), InTargetSlotIndex, bInReplaceOccupied, bInSwitchToItem);
}

bool UIDASC_Character::CanPickUpAmmoFromWeapon(const FItemPickupData& InPickupData) const
{
	if (!InPickupData.Data.IsEmpty() && InPickupData.Data[0] > 0)
	{
		if (const UFirearmDataAsset* FirearmAsset = Cast<UFirearmDataAsset>(InPickupData.Asset))
		{
			return CanPickUpItem(FItemPickupData(FirearmAsset->BulletData.AmmoAsset, { InPickupData.Data[0] }));
		}
	}
	return false;
}

bool UIDASC_Character::TryPickUpAmmoFromWeapon(FItemPickupData& InOutPickupData, const bool bInUnlimitedPickup)
{
	check(IsOwnerActorAuthoritative());

	if (!CanPickUpAmmoFromWeapon(InOutPickupData))
	{
		return false;
	}
	FItemPickupData PickedUpPart = FItemPickupData::None;

	const UAmmoDataAsset* AmmoAsset = nullptr;
	if (const UFirearmDataAsset* FirearmAsset = Cast<UFirearmDataAsset>(InOutPickupData.Asset))
	{
		AmmoAsset = FirearmAsset->BulletData.AmmoAsset;
	}
	else
	{
		checkNoEntry();
		return false;
	}
	FItemPickupData WeaponAmmo = FItemPickupData(AmmoAsset, { bInUnlimitedPickup ? GetMaxReserveAmmoByAmmoAsset(AmmoAsset) : InOutPickupData.Data[0] });
	const bool bAmmoPickedUp = TryPickUpItem(WeaponAmmo);
	check(bAmmoPickedUp); // Should be true if passed CanPickUpAmmoFromWeapon()

	if (!bInUnlimitedPickup)
	{
		int32 PickedUpAmmo = WeaponAmmo.Data.IsEmpty() ? (InOutPickupData.Data[0]) : (InOutPickupData.Data[0] - WeaponAmmo.Data[0]);

		InOutPickupData.Data[0] -= PickedUpAmmo;
		check(InOutPickupData.Data[0] >= 0);
	}
	return true;
}

void UIDASC_Character::RemoveAllItems(const bool bInDrop, const float InDropImpulseMul)
{
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		if (bInDrop && !TryDropWeaponBySlotIndex(SampleIndex, InDropImpulseMul))
		{
			continue; // Couldn't drop weapon
		}
		SetWeaponBySlotIndex(SampleIndex, FInventoryWeapon::None);
	}
	if (bInDrop)
	{
		for (int32 SampleIndex = 0; SampleIndex < InventoryData.ReserveAmmoArray.Num(); ++SampleIndex)
		{
			check(InventoryData.ReserveAmmoArray[SampleIndex].Num > 0);
			OnDropItemDelegate.Broadcast(FItemPickupData(InventoryData.ReserveAmmoArray[SampleIndex]), InDropImpulseMul);
		}
	}
	InventoryData.ReserveAmmoArray.Empty();
	TryUpdateInventoryWidget();
}

int32 UIDASC_Character::RemoveWeapons(const UWeaponDataAsset* InFilterAsset, int32 InMaxNum, const bool bInDrop)
{
	int32 OutRemovedNum = 0;
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		if (InFilterAsset && InventoryData.SlotArray[SampleIndex].Weapon.Asset != InFilterAsset)
		{
			continue;
		}
		if (bInDrop)
		{
			if (!TryDropWeaponBySlotIndex(SampleIndex))
			{
				continue; // Couldn't drop weapon
			}
		}
		else
		{
			SetWeaponBySlotIndex(SampleIndex, FInventoryWeapon::None);
		}
		if (InMaxNum > 0) // If we count weapons to remove
		{
			--InMaxNum;

			if (InMaxNum == 0)
			{
				break;
			}
		}
		++OutRemovedNum;
	}
	return OutRemovedNum;
}

void UIDASC_Character::BP_OnDropItem_Implementation(const FItemPickupData& InPickupData, float InDropImpulseMul)
{
	if (InPickupData.Asset == nullptr || !InPickupData.Asset->bHasPickup)
	{
		return;
	}
	if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
	{
		check(OwnerCharacter);
		USkeletalMeshComponent* ActiveWeaponMesh = OwnerCharacter->IsPlayerCharacter() ? GetFirstPersonActiveWeaponMesh() : GetThirdPersonActiveWeaponMesh();
		check(ActiveWeaponMesh);
		FTransform ItemTransform = ActiveWeaponMesh->GetSocketTransform(FName(TEXT("DropTransform")));

		if (IDGameMode->BP_ShouldSpawnItemDrop(InPickupData, OwnerCharacter->GetActorLocation(), OwnerCharacter))
		{
			UGameplayFunctionLibrary::SpawnItem(this, InPickupData, ItemTransform, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn, true, false, false, OwnerCharacter, InDropImpulseMul);
		}
	}
}

void UIDASC_Character::OnRep_InventoryData()
{
	UpdateWeaponData();
}
//~ End Inventory | Common

//~ Begin Inventory | Meshes
UStaticMeshComponent* UIDASC_Character::GetInactiveWeaponMeshBySlotIndex(int32 InIndex) const
{
	return GetSlotDataBySlotIndex(InIndex).InactiveWeaponMesh;
}

UFirstPersonMeshComponent* UIDASC_Character::GetFirstPersonActiveWeaponMesh() const
{
	return InventoryData.FirstPersonActiveWeaponMesh;
}

USkeletalMeshComponent* UIDASC_Character::GetThirdPersonActiveWeaponMesh() const
{
	return InventoryData.ThirdPersonActiveWeaponMesh;
}

UIDAnimInstance_Weapon* UIDASC_Character::GetFirstPersonActiveWeaponAnimInstance() const
{
	UFirstPersonMeshComponent* ItemMeshComponent = GetFirstPersonActiveWeaponMesh();
	return ItemMeshComponent ? Cast<UIDAnimInstance_Weapon>(ItemMeshComponent->GetAnimInstance()) : nullptr;
}

UIDAnimInstance_Weapon* UIDASC_Character::GetThirdPersonActiveWeaponAnimInstance() const
{
	USkeletalMeshComponent* ItemMeshComponent = GetThirdPersonActiveWeaponMesh();
	return ItemMeshComponent ? Cast<UIDAnimInstance_Weapon>(ItemMeshComponent->GetAnimInstance()) : nullptr;
}

void UIDASC_Character::UpdateWeaponData()
{
	if (IDGameState == nullptr)
	{
		return;
	}
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		FInventorySlot& SampleSlot = InventoryData.SlotArray[SampleIndex];
		const UWeaponDataAsset* SampleWeaponAsset = SampleSlot.Weapon.Asset;

		if (SampleIndex == InventoryData.ActiveSlotIndex && InventoryData.ActiveSlotWeaponAsset != SampleWeaponAsset)
		{
			if (InventoryData.FirstPersonActiveWeaponMesh == nullptr && OwnerCharacter->IsPlayerCharacter())
			{
				CreateFirstPersonActiveWeaponMeshComponent(InventoryData.FirstPersonActiveWeaponMesh);
				check(InventoryData.FirstPersonActiveWeaponMesh);
			}
			if (InventoryData.ThirdPersonActiveWeaponMesh == nullptr)
			{
				CreateThirdPersonActiveWeaponMeshComponent(InventoryData.ThirdPersonActiveWeaponMesh);
				check(InventoryData.ThirdPersonActiveWeaponMesh);
			}
			InventoryData.ActiveSlotWeaponAsset = SampleWeaponAsset;
			UpdateFirstThirdPersonActiveWeaponMesh();

			UAnimationFunctionLibrary::SetCharacterStaticAnimationData(OwnerCharacter, SampleWeaponAsset);
			OnEquipNewWeapon();

			UpdateLocalAimingState();
			UpdateLocalBlockingState();

			if (OwnerCharacter->GetFlashlightComponent())
			{
				UpdateFlashlightAttachment();
			}
		}
		if (SampleSlot.InactiveWeaponMesh == nullptr)
		{
			CreateIncativeItemMeshComponent(SampleSlot.InactiveWeaponMesh);
			check(SampleSlot.InactiveWeaponMesh);
		}
		UpdateThirdPersonInactiveWeaponMesh(SampleIndex);
	}
	if (ScopeSceneCaptureComponent)
	{
		UpdateScopeMaterialState();
	}
	TryUpdateInventoryWidget();
	UpdateRelevantWeaponAssetArray();
}

void UIDASC_Character::CreateFirstPersonActiveWeaponMeshComponent(TObjectPtr<UFirstPersonMeshComponent>& InMeshComponent)
{
	check(OwnerCharacter && OwnerCharacter->IsPlayerCharacter());

	InMeshComponent = NewObject<UFirstPersonMeshComponent>(this);

	InMeshComponent->CastShadow = false;
	InMeshComponent->bCastHiddenShadow = false;
	InMeshComponent->SetOwnerNoSee(false);
	InMeshComponent->SetOnlyOwnerSee(true);
	InMeshComponent->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered;
	InMeshComponent->SetCollisionProfileName(TEXT("CharacterMesh"));
	InMeshComponent->RegisterComponent();

	if (ScopeSceneCaptureComponent)
	{
		ScopeSceneCaptureComponent->HideComponent(InMeshComponent);
	}
	OwnerCharacter->AddFirstPersonComponent(InMeshComponent);
}

void UIDASC_Character::CreateThirdPersonActiveWeaponMeshComponent(TObjectPtr<USkeletalMeshComponent>& InMeshComponent)
{
	InMeshComponent = NewObject<USkeletalMeshComponent>(this);

	InMeshComponent->CastShadow = true;
	InMeshComponent->bCastHiddenShadow = true;
	InMeshComponent->SetOwnerNoSee(true);
	InMeshComponent->SetOnlyOwnerSee(false);
	InMeshComponent->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered;
	InMeshComponent->SetCollisionProfileName(TEXT("CharacterMesh"));
	InMeshComponent->RegisterComponent();

	if (ScopeSceneCaptureComponent)
	{
		ScopeSceneCaptureComponent->HideComponent(InMeshComponent);
	}
	OwnerCharacter->AddThirdPersonComponent(InMeshComponent);
}

void UIDASC_Character::CreateIncativeItemMeshComponent(TObjectPtr<UStaticMeshComponent>& InMeshComponent)
{
	InMeshComponent = NewObject<UStaticMeshComponent>(this);

	InMeshComponent->CastShadow = true;
	InMeshComponent->bCastHiddenShadow = true;
	//InMeshComponent->SetOwnerNoSee(true);
	//InMeshComponent->SetOnlyOwnerSee(false);
	InMeshComponent->SetCollisionProfileName(TEXT("CharacterMesh"));
	InMeshComponent->RegisterComponent();

	if (ScopeSceneCaptureComponent)
	{
		ScopeSceneCaptureComponent->HideComponent(InMeshComponent);
	}
	//OwnerCharacter->AddThirdPersonComponent(InMeshComponent);
}

void UIDASC_Character::UpdateFirstThirdPersonActiveWeaponMesh()
{
	const FInventorySlot& ActiveSlot = GetSlotDataBySlotType(ESlotType::Active);

	if (ActiveSlot.Weapon.Asset)
	{
		if (WeaponAnimInstanceClass == nullptr)
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%s UIDASC_Character::UpdateFirstThirdPersonActiveWeaponMesh() Invalid WeaponAnimInstanceClass!"), *GetName()));
		}
		InventoryData.ThirdPersonActiveWeaponMesh->SetSkeletalMeshAsset(ActiveSlot.Weapon.Asset->ActiveSkeletalMesh);
		InventoryData.ThirdPersonActiveWeaponMesh->AttachToComponent(OwnerCharacter->GetThirdPersonMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("ActiveWeaponAttachment"));
		InventoryData.ThirdPersonActiveWeaponMesh->SetAnimInstanceClass(WeaponAnimInstanceClass);

		if (InventoryData.FirstPersonActiveWeaponMesh)
		{
			InventoryData.FirstPersonActiveWeaponMesh->SetSkeletalMeshAsset(ActiveSlot.Weapon.Asset->ActiveSkeletalMesh);
			InventoryData.FirstPersonActiveWeaponMesh->AttachToComponent(OwnerCharacter->GetFirstPersonMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("ActiveWeaponAttachment"));
			InventoryData.FirstPersonActiveWeaponMesh->SetAnimInstanceClass(WeaponAnimInstanceClass);
		}
	}
	else
	{
		if (InventoryData.FirstPersonActiveWeaponMesh)
		{
			InventoryData.FirstPersonActiveWeaponMesh->SetSkeletalMeshAsset(nullptr);
		}
		InventoryData.ThirdPersonActiveWeaponMesh->SetSkeletalMeshAsset(nullptr);
	}
}

void UIDASC_Character::UpdateThirdPersonInactiveWeaponMesh(int32 InSlotIndex)
{
	FInventorySlot& InventorySlot = InventoryData.SlotArray[InSlotIndex];

	if (InventorySlot.Weapon.Asset && InSlotIndex != InventoryData.ActiveSlotIndex)
	{
		InventorySlot.InactiveWeaponMesh->SetStaticMesh(InventorySlot.Weapon.Asset->InactiveStaticMesh);
		InventorySlot.InactiveWeaponMesh->AttachToComponent(OwnerCharacter->GetThirdPersonMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), InventorySlot.Weapon.Asset->ThirdPersonInactiveAttachmentPoint);
		InventorySlot.InactiveWeaponMesh->SetRelativeTransform(InventorySlot.Weapon.Asset->ThirdPersonInactiveAttachmentTransform);
	}
	else
	{
		InventorySlot.InactiveWeaponMesh->SetStaticMesh(nullptr);
	}
}
//~ End Inventory | Meshes

//~ Begin Inventory | Weapons
bool UIDASC_Character::HasWeapon(const UWeaponDataAsset* InAsset) const
{
	for (const FInventorySlot& SampleSlot : InventoryData.SlotArray)
	{
		if (SampleSlot.Weapon.Asset == InAsset)
		{
			return true;
		}
	}
	return false;
}

int32 UIDASC_Character::GetWeaponNum(const UWeaponDataAsset* InAsset) const
{
	int32 OutWeaponNum = 0;

	for (const FInventorySlot& SampleSlot : InventoryData.SlotArray)
	{
		if (SampleSlot.Weapon.Asset == InAsset)
		{
			++OutWeaponNum;
		}
	}
	return OutWeaponNum;
}

void UIDASC_Character::GetWeaponArray(TArray<FInventoryWeapon>& OutArray) const
{
	OutArray.Empty(InventoryData.SlotArray.Num());
	for (const FInventorySlot& SampleSlot : InventoryData.SlotArray)
	{
		OutArray.Add(SampleSlot.Weapon);
	}
}

int32 UIDASC_Character::GetWeaponSlotIndexByWeaponAsset(const UWeaponDataAsset* InAsset) const
{
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		if (InventoryData.SlotArray[SampleIndex].Weapon.Asset == InAsset)
		{
			return SampleIndex;
		}
	}
	return INDEX_NONE;
}

const FInventorySlot& UIDASC_Character::GetSlotDataBySlotIndex(int32 InIndex) const
{
	return InventoryData.SlotArray.IsValidIndex(InIndex) ? InventoryData.SlotArray[InIndex] : FInventorySlot::None;
}

const FInventoryWeapon& UIDASC_Character::GetWeaponBySlotIndex(int32 InIndex) const
{
	return GetSlotDataBySlotIndex(InIndex).Weapon;
}

void UIDASC_Character::SetWeaponBySlotIndex(int32 InIndex, const FInventoryWeapon& InNewWeapon)
{
	if (InventoryData.SlotArray.IsValidIndex(InIndex))
	{
		SetWeaponBySlotIndex_Direct(InIndex, InNewWeapon);
		UpdateWeaponData();
	}
}

void UIDASC_Character::SetWeaponBySlotIndex_Direct(int32 InIndex, const FInventoryWeapon& InNewWeapon)
{
	InventoryData.SlotArray[InIndex].Weapon = InNewWeapon;
}

int32 UIDASC_Character::GetRelevantSlotIndexForWeaponAsset(const UWeaponDataAsset* InAsset) const
{
	if (InAsset == nullptr)
	{
		return INDEX_NONE;
	}
	switch (InventoryType)
	{
		case EInventoryType::Array:
		{
			return InventoryData.ActiveSlotIndex;
		}
		case EInventoryType::UniqueSlots:
		{
			return static_cast<int32>(InAsset->SlotType);
		}
		default:
		{
			checkf(false, TEXT("UIDASC_Character::GetRelevantSlotIndexForWeaponAsset() Unknown inventory type!"));
			return INDEX_NONE;
		}
	}
}

bool UIDASC_Character::TryDropWeaponBySlotType(ESlotType InType, float InDropImpulseMul)
{
	check(IsOwnerActorAuthoritative());

	int32 SampleIndex = SlotTypeToSlotIndex(InType);
	check(InventoryData.SlotArray.IsValidIndex(SampleIndex));

	return TryDropWeaponBySlotIndex(SampleIndex, InDropImpulseMul);
}

void UIDASC_Character::Server_TryDropWeaponBySlotType_Implementation(ESlotType InType, float InDropImpulseMul)
{
	TryDropWeaponBySlotType(InType, InDropImpulseMul);
}

bool UIDASC_Character::TryDropWeaponBySlotIndex(int32 InIndex, float InDropImpulseMul)
{
	check(IsOwnerActorAuthoritative());

	const FInventoryWeapon& WeaponToDrop = GetWeaponBySlotIndex(InIndex);
	if (WeaponToDrop.Asset == nullptr || IsInventoryDisabled())
	{
		return false;
	}
	OnDropItemDelegate.Broadcast(FItemPickupData(WeaponToDrop), InDropImpulseMul);
	SetWeaponBySlotIndex(InIndex, FInventoryWeapon::None);
	return true;
}

void UIDASC_Character::Server_TryDropWeaponBySlotIndex_Implementation(int32 InIndex, float InDropImpulseMul)
{
	TryDropWeaponBySlotIndex(InIndex, InDropImpulseMul);
}

void UIDASC_Character::InitializeWeaponsFromWeaponNameArray(const TArray<FName>& InArray)
{
	check(IsOwnerActorAuthoritative());

	TArray<FInventoryWeapon> WeaponArray;
	for (const FName& SampleWeaponName : InArray)
	{
		if (const UWeaponDataAsset* SampleWeaponAsset = Cast<UWeaponDataAsset>(UGameplayFunctionLibrary::GetItemAssetFromName(this, SampleWeaponName)))
		{
			WeaponArray.Add(FInventoryWeapon(SampleWeaponAsset, UGameplayFunctionLibrary::InitializeAmmoDataForItem(this, SampleWeaponAsset, true)));
		}
	}
	InitializeInventoryDataFromWeaponArray(WeaponArray);
}

void UIDASC_Character::InitializeInventoryDataFromWeaponArray(const TArray<FInventoryWeapon>& InArray)
{
	check(IsOwnerActorAuthoritative());

	/*if (InventoryData.FirstPersonActiveWeaponMesh)
	{
		InventoryData.FirstPersonActiveWeaponMesh->ConditionalBeginDestroy();
		InventoryData.FirstPersonActiveWeaponMesh = nullptr;
	}
	for (FInventorySlot& SampleSlot : InventoryData.SlotArray)
	{
		if (SampleSlot.InactiveWeaponMesh)
		{
			SampleSlot.InactiveWeaponMesh->ConditionalBeginDestroy();
			SampleSlot.InactiveWeaponMesh = nullptr;
		}
	}*/
	InventoryData.SlotArray.Init(FInventorySlot(), InventorySlotNum);

	for (int32 SampleIndex = 0; SampleIndex < InArray.Num(); ++SampleIndex)
	{
		if (!InventoryData.SlotArray.IsValidIndex(SampleIndex))
		{
			break;
		}
		SetWeaponBySlotIndex_Direct(SampleIndex, InArray[SampleIndex]);
	}
	UpdateWeaponData();

	if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
	{
		IDGameMode->BP_PostCharacterInitializeInventory(OwnerCharacter);
	}
}
//~ End Inventory | Weapons

//~ Begin Inventory | Ammo
void UIDASC_Character::GetWeaponAmmoBySlotIndex(int32 InIndex, int32& OutCurrentAmmo, int32& OutMaxAmmo) const
{
	OutCurrentAmmo = 0; OutMaxAmmo = 0;

	const FInventoryWeapon& TargetWeapon = GetWeaponBySlotIndex(InIndex);
	if (TargetWeapon.Asset == nullptr)
	{
		return;
	}
	if (const UFirearmDataAsset* FirearmAsset = Cast<UFirearmDataAsset>(TargetWeapon.Asset))
	{
		check(!TargetWeapon.AmmoData.IsEmpty());
		OutCurrentAmmo = TargetWeapon.AmmoData[0];
		OutMaxAmmo = FirearmAsset->MagazineCapacity;
	}
	else if (const UMeleeDataAsset* MeleeAsset = Cast<UMeleeDataAsset>(TargetWeapon.Asset))
	{
		OutCurrentAmmo = 1;
		OutMaxAmmo = 1;
	}
	else if (const UThrowableDataAsset* ThrowableAsset = Cast<UThrowableDataAsset>(TargetWeapon.Asset))
	{
		check(!TargetWeapon.AmmoData.IsEmpty());
		OutCurrentAmmo = TargetWeapon.AmmoData[0];
		OutMaxAmmo = ThrowableAsset->ThrowMaxCharges;
	}
	else if (const UConsumableDataAsset* ConsumableAsset = Cast<UConsumableDataAsset>(TargetWeapon.Asset))
	{
		check(!TargetWeapon.AmmoData.IsEmpty());
		OutCurrentAmmo = TargetWeapon.AmmoData[0];
		OutMaxAmmo = ConsumableAsset->ConsumeMaxCharges;
	}
	else if (const UPlaceableDataAsset* PlaceableAsset = Cast<UPlaceableDataAsset>(TargetWeapon.Asset))
	{
		check(!TargetWeapon.AmmoData.IsEmpty());
		OutCurrentAmmo = TargetWeapon.AmmoData[0];
		OutMaxAmmo = PlaceableAsset->PlaceMaxCharges;
	}
	else
	{
		// TODO: overridable implementation for custom types
		checkNoEntry();
	}
}

void UIDASC_Character::GetWeaponReserveAmmoByWeaponAsset(const UWeaponDataAsset* InAsset, int32& OutCurrentAmmo, int32& OutMaxAmmo) const
{
	OutCurrentAmmo = 0;
	OutMaxAmmo = 0;

	if (const UAmmoDataAsset* AmmoAsset = UGameplayFunctionLibrary::GetAmmoAssetByWeaponAsset(InAsset))
	{
		OutCurrentAmmo = GetCurrentReserveAmmoByAmmoAsset(AmmoAsset);
		OutMaxAmmo = GetMaxReserveAmmoByAmmoAsset(AmmoAsset);
	}
}

void UIDASC_Character::SetWeaponAmmoBySlotIndex(int32 InIndex, int32 InAmmo, const bool bInOverride)
{
	const FInventoryWeapon& TargetWeapon = GetWeaponBySlotIndex(InIndex);
	if (TargetWeapon.Asset == nullptr || TargetWeapon.AmmoData.IsEmpty())
	{
		return;
	}
	int32& TargetAmmo = const_cast<int32&>(TargetWeapon.AmmoData[0]);
	TargetAmmo = FMath::Max(0, bInOverride ? (InAmmo) : (TargetAmmo + InAmmo));

	if (const UFirearmDataAsset* FirearmAsset = Cast<UFirearmDataAsset>(TargetWeapon.Asset))
	{
		TargetAmmo = FMath::Min(TargetAmmo, FirearmAsset->MagazineCapacity);
	}
	else if (const UMeleeDataAsset* MeleeAsset = Cast<UMeleeDataAsset>(TargetWeapon.Asset))
	{
		
	}
	else if (const UThrowableDataAsset* ThrowableAsset = Cast<UThrowableDataAsset>(TargetWeapon.Asset))
	{
		TargetAmmo = FMath::Min(TargetAmmo, ThrowableAsset->ThrowMaxCharges);
	}
	else if (const UConsumableDataAsset* ConsumableAsset = Cast<UConsumableDataAsset>(TargetWeapon.Asset))
	{
		TargetAmmo = FMath::Min(TargetAmmo, ConsumableAsset->ConsumeMaxCharges);
	}
	else if (const UPlaceableDataAsset* PlaceableAsset = Cast<UPlaceableDataAsset>(TargetWeapon.Asset))
	{
		TargetAmmo = FMath::Min(TargetAmmo, PlaceableAsset->PlaceMaxCharges);
	}
	else
	{
		// TODO: overridable implementation for custom types
		checkNoEntry();
	}
	TryUpdateInventoryWidget();
}

int32 UIDASC_Character::GetCurrentReserveAmmoByAmmoAsset(const UAmmoDataAsset* InAsset) const
{
	if (InAsset)
	{
		int32 ArrayIndex = INDEX_NONE;
		if (InventoryData.ReserveAmmoArray.Find(FInventoryReserveAmmo(InAsset), ArrayIndex))
		{
			return InventoryData.ReserveAmmoArray[ArrayIndex].Num;
		}
	}
	return 0;
}

int32 UIDASC_Character::GetMaxReserveAmmoByAmmoAsset(const UAmmoDataAsset* InAsset) const
{
	int32 OutMaxAmmo = 0;

	if (InAsset)
	{
		OutMaxAmmo = InAsset->MaxAmmo;

		if (const int32* MaxAmmo = MaxReserveAmmoAssetToNumOverrideMap.Find(InAsset))
		{
			OutMaxAmmo = *MaxAmmo;
		}
	}
	return OutMaxAmmo;
}

int32 UIDASC_Character::AddReserveAmmoByAmmoAsset(const UAmmoDataAsset* InAsset, const int32 InAmmo, const bool bInOverride, const bool bInIgnoreAmmoLimits)
{
	if (InAsset == nullptr)
	{
		return 0;
	}
	int32 ArrayIndex = INDEX_NONE;
	if (!InventoryData.ReserveAmmoArray.Find(FInventoryReserveAmmo(InAsset), ArrayIndex))
	{
		ArrayIndex = InventoryData.ReserveAmmoArray.Add(FInventoryReserveAmmo(InAsset));
	}
	int32& TargetAmmo = InventoryData.ReserveAmmoArray[ArrayIndex].Num;
	int32 OldAmmoNum = TargetAmmo;
	TargetAmmo = FMath::Max(0, bInOverride ? (InAmmo) : (TargetAmmo + InAmmo));
	
	if (!bInIgnoreAmmoLimits)
	{
		TargetAmmo = FMath::Min(TargetAmmo, GetMaxReserveAmmoByAmmoAsset(InAsset));
	}
	if (TargetAmmo == 0)
	{
		InventoryData.ReserveAmmoArray.RemoveSwap(FInventoryReserveAmmo(InAsset));
	}
	TryUpdateInventoryWidget();
	return TargetAmmo - OldAmmoNum;
}

int32 UIDASC_Character::AddReserveAmmoByWeaponAsset(const UWeaponDataAsset* InAsset, const int32 InAmmo, const bool bInOverride, const bool bInIgnoreAmmoLimits)
{
	if (const UFirearmDataAsset* FirearmAsset = Cast<UFirearmDataAsset>(InAsset))
	{
		return AddReserveAmmoByAmmoAsset(FirearmAsset->BulletData.AmmoAsset, InAmmo, bInOverride, bInIgnoreAmmoLimits);
	}
	return 0;
}

void UIDASC_Character::InitializeReserveAmmoFromNameToNumMap(const TMap<FName, int32>& InNameToNumMap)
{
	InventoryData.ReserveAmmoArray.Empty(InNameToNumMap.Num());

	for (const TPair<FName, int32>& SampleAmmoNum : InNameToNumMap)
	{
		if (const UAmmoDataAsset* SampleAmmoAsset = Cast<UAmmoDataAsset>(UGameplayFunctionLibrary::GetItemAssetFromName(this, SampleAmmoNum.Key)))
		{
			AddReserveAmmoByAmmoAsset(SampleAmmoAsset, SampleAmmoNum.Value, true);
		}
	}
}

bool UIDASC_Character::CheckIsWeaponDepletedBySlotIndex(int32 InIndex) const
{
	const FInventoryWeapon& SampleWeapon = GetWeaponBySlotIndex(InIndex);

	if (SampleWeapon.Asset)
	{
		if (const UFirearmDataAsset* FirearmAsset = Cast<UFirearmDataAsset>(SampleWeapon.Asset))
		{
			if (FirearmAsset->bInfiniteReserveAmmo)
			{
				return false;
			}
		}
		if (SampleWeapon.AmmoData.Num() > 1) // Magazine or alt-fire ammo by convention
		{
			ensure(SampleWeapon.AmmoData[0] >= 0 && SampleWeapon.AmmoData[1] >= 0);
			if (SampleWeapon.AmmoData[0] > 0 || SampleWeapon.AmmoData[1] > 0) return false;
		}
		else if (SampleWeapon.AmmoData.Num() > 0) // Current ammo by convention
		{
			ensure(SampleWeapon.AmmoData[0] >= 0);
			if (SampleWeapon.AmmoData[0] > 0) return false;
		}
		else // Weapon can't have ammo, so reserve ammo doesn't make sense
		{
			return false;
		}
		int32 CurrentReserveAmmo = GetCurrentReserveAmmoByAmmoAsset(UGameplayFunctionLibrary::GetAmmoAssetByWeaponAsset(SampleWeapon.Asset));
		ensure(CurrentReserveAmmo >= 0);
		return CurrentReserveAmmo == 0;
	}
	return false;
}

int32 UIDASC_Character::MoveReserveAmmoToWeapon(int32 InWeaponSlotIndex, int32 InAmmo, const bool bInOverrideWeaponAmmo, const bool bInKeepReserveIfInfinite, const bool bInIgnoreReserveAmmoLimits)
{
	if (const UFirearmDataAsset* ActiveFirearmAsset = GetRelevantWeaponAsset_Template<UFirearmDataAsset>())
	{
		if (const UAmmoDataAsset* AmmoAsset = ActiveFirearmAsset->BulletData.AmmoAsset)
		{
			int32 ReserveAmmo = GetCurrentReserveAmmoByAmmoAsset(AmmoAsset);

			int32 OldFirearmAmmo = GetFirearmAmmo();
			int32 ToAddFirearmAmmo = 0;

			if (ActiveFirearmAsset->bInfiniteReserveAmmo)
			{
				ToAddFirearmAmmo = InAmmo;
			}
			else
			{
				if (bInOverrideWeaponAmmo)
				{
					ToAddFirearmAmmo = FMath::Min(InAmmo, ReserveAmmo + OldFirearmAmmo);
				}
				else
				{
					ToAddFirearmAmmo = FMath::Min(InAmmo, ReserveAmmo);
				}
			}
			AddFirearmAmmo(ToAddFirearmAmmo, bInOverrideWeaponAmmo);
			int32 NewFirearmAmmo = GetFirearmAmmo();

			if (!bInKeepReserveIfInfinite || !ActiveFirearmAsset->bInfiniteReserveAmmo)
			{
				 return AddReserveAmmoByAmmoAsset(AmmoAsset, OldFirearmAmmo - NewFirearmAmmo, false, bInIgnoreReserveAmmoLimits);
			}
			else
			{
				return OldFirearmAmmo - NewFirearmAmmo;
			}
		}
	}
	return 0;
}

bool UIDASC_Character::HasFullReserveAmmo(const TSet<TSubclassOf<UWeaponDataAsset>>& InWeaponAssetClassFilterSet)
{
	const bool bNoFilters = InWeaponAssetClassFilterSet.IsEmpty();

	for (const FInventoryReserveAmmo& SampleAmmo : InventoryData.ReserveAmmoArray)
	{
		const UAmmoDataAsset* SampleAmmoAsset = SampleAmmo.Asset;
		check(SampleAmmoAsset);

		if (bNoFilters || InWeaponAssetClassFilterSet.Intersect(SampleAmmoAsset->UsedByWeaponsClassesSet).Num())
		{
			if (GetCurrentReserveAmmoByAmmoAsset(SampleAmmoAsset) < GetMaxReserveAmmoByAmmoAsset(SampleAmmoAsset))
			{
				return false;
			}
		}
	}
	return true;
}

void UIDASC_Character::RefillReserveAmmo(const TSet<TSubclassOf<UWeaponDataAsset>>& InWeaponAssetClassFilterSet, const float InRefillPercentage)
{
	const bool bNoFilters = InWeaponAssetClassFilterSet.IsEmpty();

	for (const FInventoryReserveAmmo& SampleAmmo : InventoryData.ReserveAmmoArray)
	{
		const UAmmoDataAsset* SampleAmmoAsset = SampleAmmo.Asset;
		check(SampleAmmoAsset);

		if (bNoFilters || InWeaponAssetClassFilterSet.Intersect(SampleAmmoAsset->UsedByWeaponsClassesSet).Num())
		{
			AddReserveAmmoByAmmoAsset(SampleAmmoAsset, GetMaxReserveAmmoByAmmoAsset(SampleAmmoAsset) * InRefillPercentage);
		}
	}
}
//~ End Inventory | Ammo

//~ Begin Inventory | Quality
float UIDASC_Character::GetBestWeaponQualityByWeaponAsset(const UWeaponDataAsset* InAsset) const
{
	float OutQuality = 0.0f;

	for (const FInventorySlot& SampleSlot : InventoryData.SlotArray)
	{
		const UWeaponDataAsset* SampleWeaponAsset = SampleSlot.Weapon.Asset;
		if (SampleWeaponAsset && SampleWeaponAsset == InAsset)
		{
			OutQuality = IDGameState->BP_GetItemQualityOverrideForPawn(OwnerPawn, SampleWeaponAsset);
		}
	}
	return OutQuality;
}

float UIDASC_Character::GetWeaponQualityBySlotIndex(int32 InIndex) const
{
	const FInventoryWeapon& Weapon = GetWeaponBySlotIndex(InIndex);
	return Weapon.Asset ? IDGameState->BP_GetItemQualityOverrideForPawn(OwnerPawn, Weapon.Asset) : 0.0f;
}
//~ End Inventory | Quality

//~ Begin Inventory | Widgets
void UIDASC_Character::TryUpdateInventoryWidget(int32 InTargetSlotIndex)
{
	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnCharacterInventoryChanged.Broadcast(OwnerCharacter, InTargetSlotIndex);
	}
}
//~ End Inventory | Widget

//~ Begin Inventory | WeaponSwitch
bool UIDASC_Character::TrySwitchToValidWeapon()
{
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		if (InventoryData.SlotArray[SampleIndex].Weapon.Asset)
		{
			return TryHolsterActiveWeaponAndRequestSwitch(SampleIndex);
		}
	}
	return false;
}

bool UIDASC_Character::TrySwitchWeaponBySlotIndex(int32 InSlotIndex)
{
	return TryHolsterActiveWeaponAndRequestSwitch(InSlotIndex);
}

bool UIDASC_Character::TrySwitchWeaponByWeaponAsset(const UWeaponDataAsset* InAsset, const bool bInSkipDepleted)
{
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		if (InventoryData.SlotArray[SampleIndex].Weapon.Asset != InAsset)
		{
			continue;
		}
		if (bInSkipDepleted && CheckIsWeaponDepletedBySlotIndex(SampleIndex))
		{
			continue;
		}
		if (SampleIndex == InventoryData.ActiveSlotIndex)
		{
			return true;
		}
		return TryHolsterActiveWeaponAndRequestSwitch(SampleIndex);
	}
	return false;
}

bool UIDASC_Character::TrySwitchWeaponByWeaponAssetClass(const TSubclassOf<UWeaponDataAsset> InAssetClass, const bool bInSkipDepleted)
{
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		const UWeaponDataAsset* SampleWeaponAsset = InventoryData.SlotArray[SampleIndex].Weapon.Asset;
		if (SampleWeaponAsset == nullptr || !SampleWeaponAsset->IsA(InAssetClass))
		{
			continue;
		}
		if (bInSkipDepleted && CheckIsWeaponDepletedBySlotIndex(SampleIndex))
		{
			continue;
		}
		if (SampleIndex == InventoryData.ActiveSlotIndex)
		{
			return true;
		}
		return TryHolsterActiveWeaponAndRequestSwitch(SampleIndex);
	}
	return false;
}

bool UIDASC_Character::TrySwitchWeaponFromScrollInput(bool bInScrollUp)
{
	if (bScrollInputInverse)
	{
		bInScrollUp = !bInScrollUp;
	}
	int32 NewSlotIndex = LastSwitchRequestedSlotIndex;

	if (bInScrollUp)
	{
		++NewSlotIndex;

		if (NewSlotIndex >= InventoryData.SlotArray.Num())
		{
			NewSlotIndex = 0;
		}
	}
	else
	{
		--NewSlotIndex;

		if (NewSlotIndex < 0)
		{
			NewSlotIndex = InventoryData.SlotArray.Num() - 1;
		}
	}
	return TrySwitchWeaponBySlotIndex(NewSlotIndex);
}

bool UIDASC_Character::CanCancelHolsterActiveWeapon() const
{
	const UWeaponDataAsset* WeaponAsset = GetWeaponBySlotType(ESlotType::Active).Asset;
	return WeaponAsset && WeaponAsset->bCanInterruptEquipHolster && HolsterEffectHandle.IsValid();
}

bool UIDASC_Character::CanHolsterActiveWeaponAndRequestSwitch(int32 InSlotIndex) const
{
	return InventoryData.SlotArray.IsValidIndex(InSlotIndex)
		&& InventoryData.ActiveSlotIndex != InSlotIndex;
}

void UIDASC_Character::InputWeaponSwitchScroll(const FInputActionInstance& InActionInstance)
{
	float InputValue = InActionInstance.GetValue().Get<float>();
	TrySwitchWeaponFromScrollInput(InputValue > 0.0f);
}

void UIDASC_Character::InputWeaponSwitchDirect(const FInputActionInstance& InActionInstance)
{
	float InputValue = InActionInstance.GetValue().Get<float>();
	TrySwitchWeaponBySlotIndex((int32)InputValue - 1);
}

void UIDASC_Character::ResetEquipHolsterState()
{
	if (UWorld* World = GetWorld())
	{
		FTimerManager& TimerManager = World->GetTimerManager();
		TimerManager.ClearTimer(HolsterDelayHandle);
		TimerManager.ClearTimer(HolsterBlockDelayHandle);
	}
}

bool UIDASC_Character::TryCancelHolsterActiveWeapon()
{
	if (CanCancelHolsterActiveWeapon())
	{
		if (!IsOwnerActorAuthoritative())
		{
			Server_HolsterActiveWeaponAndRequestSwitch(InventoryData.ActiveSlotIndex);
		}
		const UWeaponDataAsset* WeaponAsset = GetWeaponBySlotType(ESlotType::Active).Asset;
		check(WeaponAsset);
		StopCharacterMontages_Replicated(WeaponAsset->HolsterMontageData, true, 0.1f);

		LastSwitchRequestedSlotIndex = InventoryData.ActiveSlotIndex; // Return to active slot
		ResetEquipHolsterState();
		ApplyEquipEffectsAndPlayMontages();

		if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
		{
			IDWidgetSubsystem->OnCharacterHolsterMontageToggleDelegate.Broadcast(OwnerCharacter);
		}
		return true;
	}
	return false;
}

bool UIDASC_Character::TryHolsterActiveWeaponAndRequestSwitch(int32 InSlotIndex)
{
	if (InSlotIndex == InventoryData.ActiveSlotIndex)
	{
		return TryCancelHolsterActiveWeapon();
	}
	if (!CanHolsterActiveWeaponAndRequestSwitch(InSlotIndex))
	{
		return false;
	}
	ResetEquipHolsterState();

	if (const UWeaponDataAsset* ActiveWeaponAsset = GetWeaponBySlotType(ESlotType::Active).Asset)
	{
		if (IsOwnerActorAuthoritative())
		{
			auto TagContainer = FIDGameplayTags::Ability_CancelBy_EquipHolster.GetTag().GetSingleTagContainer();
			CancelAbilities(&TagContainer);

			int32 MontageIndex = 0; float DurationMul = 1.0f;
			BP_GetWeaponHolsterData(ActiveWeaponAsset, MontageIndex, DurationMul);
			// TODO: Use MontageIndex
			float HolsterUnscaledDuration = UGameplayFunctionLibrary::GetCharacterMontagePlayLength(ActiveWeaponAsset->HolsterMontageData);
			
			if (HolsterUnscaledDuration > 0.0f)
			{
				float StartTime = HolsterUnscaledDuration * GetRelevantSwitchMontageCurrentFraction();
				HolsterUnscaledDuration -= StartTime;

				float HolsterDuration = HolsterUnscaledDuration * DurationMul;
				ensure(HolsterDuration > 0.0f);

				TSubclassOf<UGameplayEffect> EffectClass = IDGameState->GetClassData().EquipHolsterEffectClass;
				UAnimMontage* TimingMontage = UGameplayFunctionLibrary::GetCharacterRelevantTimingMontage(ActiveWeaponAsset->HolsterMontageData);
				FTimerManager& TimerManager = GetWorld()->GetTimerManager();
				if (TimingMontage->GetNumSections() > 1)
				{
					float HolsterBlockDelay = (TimingMontage->GetSectionLength(0) - StartTime) * HolsterDuration;
					if (HolsterBlockDelay > 0.0f)
					{
						float HolsterBlockDuration = HolsterDuration - HolsterBlockDelay;
						TimerManager.SetTimer(HolsterBlockDelayHandle, FTimerDelegate::CreateLambda([this, EffectClass, HolsterBlockDuration]
						{
							HolsterEffectHandle = TryApplyGameplayEffectByClass(EffectClass, HolsterBlockDuration);
						}), HolsterBlockDelay, false);
					}
				}
				else
				{
					HolsterEffectHandle = TryApplyGameplayEffectByClass(EffectClass, HolsterDuration);
				}
				LastSwitchRequestedSlotIndex = InSlotIndex;
				//LastSwitchMontageStartTime = GetWorld()->GetTimeSeconds();
				//LastSwitchMontageEndTime = LastSwitchMontageStartTime + HolsterDuration;
				TimerManager.SetTimer(HolsterDelayHandle, this, &ThisClass::SwitchToRequestedSlotIndex, HolsterDuration, false);

				/* Skip playing montages for owner if owner is not local player(remote client, based on previous check) */
				NetMulticast_PlayHolsterCharacterMontages(!OwnerCharacter->IsLocallyPlayerControlled());
				return true;
			}
		}
		else
		{
			LastSwitchRequestedSlotIndex = InSlotIndex;
			PlayHolsterCharacterMontages_Local();
		}
	}
	if (IsOwnerActorAuthoritative())
	{
		LastSwitchRequestedSlotIndex = InSlotIndex;
		SwitchToRequestedSlotIndex();
	}
	else
	{
		Server_HolsterActiveWeaponAndRequestSwitch(InSlotIndex);
	}
	return true;
}

void UIDASC_Character::Server_HolsterActiveWeaponAndRequestSwitch_Implementation(int32 InSlotIndex)
{
	TryHolsterActiveWeaponAndRequestSwitch(InSlotIndex);
}

void UIDASC_Character::BP_GetWeaponEquipData_Implementation(const UWeaponDataAsset* InWeaponAsset, int32& OutMontageIndex, float& OutDurationMul) const
{
	check(InWeaponAsset);
	OutMontageIndex = 0;
	OutDurationMul = 1.0f;
}

void UIDASC_Character::BP_GetWeaponHolsterData_Implementation(const UWeaponDataAsset* InWeaponAsset, int32& OutMontageIndex, float& OutDurationMul) const
{
	check(InWeaponAsset);
	OutMontageIndex = 0;
	OutDurationMul = 1.0f;
}

void UIDASC_Character::SwitchToRequestedSlotIndex()
{
	check(IsOwnerActorAuthoritative());

	if (bInventoryDisabled)
	{
		return;
	}
	LastSwitchMontageStartTime = GetWorld()->GetTimeSeconds();
	LastSwitchMontageEndTime = LastSwitchMontageStartTime;

	ensure(InventoryData.ActiveSlotIndex != LastSwitchRequestedSlotIndex);	
	InventoryData.ActiveSlotIndex = LastSwitchRequestedSlotIndex;
	check(InventoryData.SlotArray.IsValidIndex(InventoryData.ActiveSlotIndex));

	UpdateWeaponData();
}

void UIDASC_Character::OnEquipNewWeapon()
{
	const UWeaponDataAsset* ActiveWeaponAsset = GetWeaponBySlotType(ESlotType::Active).Asset;

	if (IsOwnerActorAuthoritative())
	{
		auto TagContainer = FIDGameplayTags::Ability_CancelBy_EquipHolster.GetTag().GetSingleTagContainer();
		CancelAbilities(&TagContainer);

		TryRemoveAbility(Server_UsePrimaryAbilityHandle);
		TryRemoveAbility(Server_UseSecondaryAbilityHandle);
		TryRemoveAbility(Server_ShoveAbilityHandle);
		TryRemoveAbility(Server_ReloadAbilityHandle);
		TryRemoveAbility(Server_DropAbilityHandle);

		if (ActiveWeaponAsset)
		{
			Server_UsePrimaryAbilityHandle = AddInputAbility(EIDAbilityInputID::UsePrimary, ActiveWeaponAsset->AbilityPrimary);
			Server_UseSecondaryAbilityHandle = AddInputAbility(EIDAbilityInputID::UseSecondary, ActiveWeaponAsset->AbilitySecondary);
			Server_ReloadAbilityHandle = AddInputAbility(EIDAbilityInputID::Reload, ActiveWeaponAsset->AbilityReload);
			Server_ShoveAbilityHandle = AddInputAbility(EIDAbilityInputID::Shove, ActiveWeaponAsset->AbilityShove);
			Server_DropAbilityHandle = AddInputAbility(EIDAbilityInputID::Drop, ActiveWeaponAsset->AbilityDrop);
		}
	}
	ApplyEquipEffectsAndPlayMontages();
	OnActiveWeaponChangedDelegate.Broadcast();

	if (AIDAIController_Character* OwnerBotController = OwnerCharacter->GetBotController())
	{
		OwnerBotController->BP_HandleActiveWeaponChanged(ActiveWeaponAsset);
	}
}

void UIDASC_Character::ApplyEquipEffectsAndPlayMontages()
{
	auto TagContainer = FIDGameplayTags::Ability_CancelBy_EquipHolster.GetTag().GetSingleTagContainer();
	CancelAbilities(&TagContainer);

	if (HolsterEffectHandle.IsValid())
	{
		RemoveActiveGameplayEffect(HolsterEffectHandle);
	}
	HolsterEffectHandle.Invalidate();
	float EquipAdjustedDuration = 0.0f;

	if (const UWeaponDataAsset* ActiveWeaponAsset = GetWeaponBySlotType(ESlotType::Active).Asset)
	{
		const UIDAttributeSet_Character* AttributeSet = GetAttributeSet<UIDAttributeSet_Character>();
		check(AttributeSet);

		int32 MontageIndex = 0; float DurationMul = 1.0f;
		BP_GetWeaponEquipData(ActiveWeaponAsset, MontageIndex, DurationMul);
		// TODO: Use MontageIndex
		float EquipUnscaledDuration = UGameplayFunctionLibrary::GetCharacterMontagePlayLength(ActiveWeaponAsset->EquipMontageData);
		float EquipDuration = EquipUnscaledDuration * DurationMul;

		float StartTime = EquipUnscaledDuration * GetRelevantSwitchMontageCurrentFraction();
		EquipAdjustedDuration = EquipDuration - StartTime;

		UAnimationFunctionLibrary::ToggleCharacterHolsterStaticAnimationData(OwnerCharacter, false, EquipAdjustedDuration * 0.5f);

		if (EquipDuration > 0.0f)
		{
			ensure(EquipAdjustedDuration > 0.0f);
			StopCharacterMontages_Local(ActiveWeaponAsset->HolsterMontageData, 0.1f);
			PlayCharacterMontages_Local(ActiveWeaponAsset->EquipMontageData, StartTime, 1.0f, EquipDuration, StartTime == 0.0f);

			float AdjustedEquipBlockDuration = (UGameplayFunctionLibrary::GetCharacterMontageSectionLength(ActiveWeaponAsset->EquipMontageData, 0) - StartTime) * DurationMul;

			if (AdjustedEquipBlockDuration > 0.0f)
			{
				EquipEffectHandle = TryApplyGameplayEffectByClass(IDGameState->GetClassData().EquipHolsterEffectClass, AdjustedEquipBlockDuration);
			}
		}
	}
	LastSwitchMontageStartTime = GetWorld()->GetTimeSeconds();
	LastSwitchMontageEndTime = LastSwitchMontageStartTime + EquipAdjustedDuration;
}

float UIDASC_Character::GetRelevantSwitchMontageCurrentFraction() const
{
	float OutFraction = 0.0f;

	float TimeSeconds = GetWorld()->GetTimeSeconds();
	if (TimeSeconds < LastSwitchMontageEndTime)
	{
		ensure(LastSwitchMontageEndTime > LastSwitchMontageStartTime);
		float Duration = LastSwitchMontageEndTime - LastSwitchMontageStartTime;
		float PassedTime = TimeSeconds - LastSwitchMontageStartTime;
		OutFraction = 1.0f - PassedTime / Duration;
	}
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("%s UIDASC_Character::GetRelevantSwitchMontageCurrentFraction() OutStartTime == %.2f"), *GetName(), OutStartTime));
	return OutFraction;
}
//~ End Inventory | WeaponSwitch

//~ Begin Inventory | Disable
void UIDASC_Character::UpdateInventoryDisabledState()
{
	const bool bStumbled = HasMatchingGameplayTag(FIDGameplayTags::State_Stumbled);
	const bool bCaptured = HasMatchingGameplayTag(FIDGameplayTags::State_Captured);

	Local_SetInventoryDisabled(bStumbled || bCaptured);
}

void UIDASC_Character::Local_SetInventoryDisabled(const bool bInNewState)
{
	if (bInventoryDisabled == bInNewState)
	{
		return;
	}
	bInventoryDisabled = bInNewState;

	if (bInventoryDisabled)
	{
		if (!InventoryDisableEffectHandle.IsValid())
		{
			ensure(InventoryDisableEffectClass);
			InventoryDisableEffectHandle = TryApplyGameplayEffectByClass(InventoryDisableEffectClass);
		}
		if (const UWeaponDataAsset* ActiveWeaponAsset = GetWeaponBySlotType(ESlotType::Active).Asset)
		{
			float HolsterDuration = UGameplayFunctionLibrary::GetCharacterMontagePlayLength(ActiveWeaponAsset->HolsterMontageData) * 0.25f;
			UAnimationFunctionLibrary::ToggleCharacterHolsterStaticAnimationData(OwnerCharacter, true, HolsterDuration);

			if (HolsterDuration > 0.0f)
			{
				PlayCharacterMontages_Local(ActiveWeaponAsset->HolsterMontageData, 0.0f, 1.0f, HolsterDuration);
			}
			auto TagContainer = FIDGameplayTags::Ability_Weapon.GetTag().GetSingleTagContainer();
			CancelAbilities(&TagContainer);
		}
	}
	else
	{
		if (InventoryDisableEffectHandle.IsValid())
		{
			RemoveActiveGameplayEffect(InventoryDisableEffectHandle);
		}
		if (const UWeaponDataAsset* ActiveWeaponAsset = GetWeaponBySlotType(ESlotType::Active).Asset)
		{
			// Call this to stop DefaultGroup montages like Holster without auto blend out
			UAnimationFunctionLibrary::SetCharacterStaticAnimationData(OwnerCharacter, ActiveWeaponAsset);
			ApplyEquipEffectsAndPlayMontages(); // ToggleCharacterHolsterStaticAnimationData will be called here
		}
	}
}
//~ End Inventory | Disable

//~ Begin Scope
void UIDASC_Character::UpdateScopeMaterialState()
{
	check(OwnerCharacter && ScopeSceneCaptureComponent);

	const UFirearmDataAsset* ActiveFirearm = Cast<UFirearmDataAsset>(GetWeaponBySlotType(ESlotType::Active).Asset);

	if (OwnerCharacter->IsLocallyViewed() && ActiveFirearm && ActiveFirearm->bUseScopeMaterial)
	{
		EnableScopeMaterialUpdate(ActiveFirearm->ScopeFOV);
	}
	else
	{
		DisableScopeMaterialUpdate();
	}
}

void UIDASC_Character::InitializeScopeSceneCaptureComponent()
{
	if (ScopeSceneCaptureComponent)
	{
		ScopeSceneCaptureComponent->ConditionalBeginDestroy();
		ScopeSceneCaptureComponent = nullptr;
	}
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OwnerCharacter))
	{
		ScopeSceneCaptureComponent = NewObject<USceneCaptureComponent2D>(this);
		ScopeSceneCaptureComponent->TextureTarget = ScopeRenderTarget;
		ScopeSceneCaptureComponent->SetVisibility(false);
		ScopeSceneCaptureComponent->HideActorComponents(PlayerCharacter);
		ScopeSceneCaptureComponent->RegisterComponent();

		ScopeSceneCaptureComponent->AttachToComponent(PlayerCharacter->GetCameraComponent(), FAttachmentTransformRules(EAttachmentRule::KeepRelative, true));
	}
}

void UIDASC_Character::EnableScopeMaterialUpdate(float InScopeFOV)
{
	check(ScopeSceneCaptureComponent);
	ScopeSceneCaptureComponent->FOVAngle = InScopeFOV;
	ScopeSceneCaptureComponent->SetVisibility(true);
}

void UIDASC_Character::DisableScopeMaterialUpdate()
{
	check(ScopeSceneCaptureComponent);
	ScopeSceneCaptureComponent->SetVisibility(false);
}
//~ End Scope

//~ Begin Animation
void UIDASC_Character::PlayFirearmShootMontages_Local() // UIDASC_Base
{
	if (const UFirearmDataAsset* ActiveFirearm = Cast<UFirearmDataAsset>(GetWeaponBySlotType(ESlotType::Active).Asset))
	{
		float RecoilScale = ActiveFirearm->RecoilScale;
		if (HasMatchingGameplayTag(FIDGameplayTags::State_Aiming))
		{
			RecoilScale *= 0.5f;
		}
		PlayCharacterMontages_Local(ActiveFirearm->ShootMontageData, 0.0f, RecoilScale);
	}
}

void UIDASC_Character::PlayCharacterMontages_Replicated(const FCharacterMontageData& InMontageData, bool bInPredictIfOwner, float InStartTime, float InCameraShakeScale, float InOverrideTimeMul, const bool bInPlayImmediately)
{
	if (bInPredictIfOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		PlayCharacterMontages_Local(InMontageData, InStartTime, InCameraShakeScale, InOverrideTimeMul, bInPlayImmediately);
	}
	NetMulticast_PlayCharacterMontages(InMontageData, bInPredictIfOwner, InStartTime, InCameraShakeScale, InOverrideTimeMul, bInPlayImmediately);
}

void UIDASC_Character::PlayCharacterMontages_Local(const FCharacterMontageData& InMontageData, float InStartTime, float InCameraShakeScale, float InOverrideTimeMul, const bool bInPlayImmediately)
{
	//check(!IsRunningDedicatedServer());

	float TimeMul = InOverrideTimeMul != 0.0f ? InOverrideTimeMul : InMontageData.TimeMul;

	FMontageBlendSettings BlendInSettings = FMontageBlendSettings(0.0f);
	UAnimMontage* TimingMontage = InMontageData.GetRelevantTimingMontage();

	if (TimingMontage == nullptr)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%s UIDASC_Character::PlayCharacterMontages_Local() Invalid TimingMontage!"), *GetName()));
		return;
	}
	if (!bInPlayImmediately)
	{
		BlendInSettings.Blend = FMath::Min((TimingMontage->GetPlayLength() - InStartTime) * TimeMul, TimingMontage->GetDefaultBlendInTime());
		BlendInSettings.BlendMode = TimingMontage->BlendModeIn;
		BlendInSettings.BlendProfile = TimingMontage->BlendProfileIn;
	}
	if (OwnerCharacter->IsLocallyViewed()) // Support first-third person view toggle during montage play
	{
		if (UAnimMontage* FirstPersonMontage = InMontageData.FirstPersonMontage)
		{
			if (UIDAnimInstance_FirstPerson* FirstPersonAnimInstance = OwnerCharacter->GetFirstPersonAnimInstance())
			{
				FirstPersonAnimInstance->Montage_StopWithBlendSettings(BlendInSettings, FirstPersonMontage);
				FirstPersonAnimInstance->Montage_PlayWithBlendSettings(FirstPersonMontage, BlendInSettings, 1.0f / TimeMul, EMontagePlayReturnType::MontageLength, InStartTime, false);
			}
		}
		if (UAnimMontage* FirstPersonWeaponMontage = InMontageData.FirstPersonActiveWeaponMontage)
		{
			if (UIDAnimInstance_Weapon* FirstPersonActiveWeaponAnimInstance = GetFirstPersonActiveWeaponAnimInstance())
			{
				FirstPersonActiveWeaponAnimInstance->Montage_StopWithBlendSettings(BlendInSettings, FirstPersonWeaponMontage);
				FirstPersonActiveWeaponAnimInstance->Montage_PlayWithBlendSettings(FirstPersonWeaponMontage, BlendInSettings, 1.0f / TimeMul, EMontagePlayReturnType::MontageLength, InStartTime, false);
			}
		}
		if (APlayerCharacter* OwnerPlayerCharacter = Cast<APlayerCharacter>(OwnerCharacter))
		{
			if (TSubclassOf<UCameraShakeBase> FirstPersonCameraShake = InMontageData.FirstPersonCameraShake)
			{
				for (AIDPlayerController* SamleViewingPlayer : OwnerPlayerCharacter->GetLocalViewingPlayerArray())
				{
					if (AIDPlayerCameraManager* IDPlayerCameraManager = SamleViewingPlayer->GetIDPlayerCameraManager())
					{
						// Multiple camera shakes crash bug workaround
						if (!IDPlayerCameraManager->HasAnyActiveCameraShake())
						{
							IDPlayerCameraManager->StartCameraShake(FirstPersonCameraShake, InCameraShakeScale);
						}
					}
				}
			}
		}
	}
	if (OwnerCharacter->GetThirdPersonMesh()->ShouldRender())
	{
		if (UAnimMontage* ThirdPersonMontage = InMontageData.ThirdPersonMontage)
		{
			if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = OwnerCharacter->GetThirdPersonAnimInstance())
			{
				ThirdPersonAnimInstance->Montage_StopWithBlendSettings(BlendInSettings, ThirdPersonMontage);
				ThirdPersonAnimInstance->Montage_PlayWithBlendSettings(ThirdPersonMontage, BlendInSettings, 1.0f / TimeMul, EMontagePlayReturnType::MontageLength, InStartTime, false);
			}
		}
		if (UAnimMontage* ThirdPersonWeaponMontage = InMontageData.ThirdPersonActiveWeaponMontage)
		{
			if (UIDAnimInstance_Weapon* ThirdPersonActiveWeaponAnimInstance = GetThirdPersonActiveWeaponAnimInstance())
			{
				ThirdPersonActiveWeaponAnimInstance->Montage_StopWithBlendSettings(BlendInSettings, ThirdPersonWeaponMontage);
				ThirdPersonActiveWeaponAnimInstance->Montage_PlayWithBlendSettings(ThirdPersonWeaponMontage, BlendInSettings, 1.0f / TimeMul, EMontagePlayReturnType::MontageLength, InStartTime, false);
			}
		}
	}
}

void UIDASC_Character::NetMulticast_PlayCharacterMontages_Implementation(const FCharacterMontageData& InMontageData, bool bInSkipForOwner, float InStartTime, float InCameraShakeScale, float InOverrideTimeMul, const bool bInPlayImmediately)
{
	if (bInSkipForOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		return;
	}
	PlayCharacterMontages_Local(InMontageData, InStartTime, InCameraShakeScale, InOverrideTimeMul, bInPlayImmediately);
}

void UIDASC_Character::StopCharacterMontages_Replicated(const FCharacterMontageData& InMontageData, bool bInPredictIfOwner, float InBlendOutTime)
{
	if (bInPredictIfOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		StopCharacterMontages_Local(InMontageData, InBlendOutTime);
	}
	NetMulticast_StopCharacterMontages(InMontageData, bInPredictIfOwner, InBlendOutTime);
}

void UIDASC_Character::StopCharacterMontages_Local(const FCharacterMontageData& InMontageData, float InBlendOutTime)
{
	check(!IsRunningDedicatedServer());

	if (UAnimMontage* FirstPersonMontage = InMontageData.FirstPersonMontage)
	{
		if (UIDAnimInstance_FirstPerson* FirstPersonAnimInstance = OwnerCharacter->GetFirstPersonAnimInstance())
		{
			FirstPersonAnimInstance->Montage_Stop(InBlendOutTime, FirstPersonMontage);
		}
	}
	if (UAnimMontage* ThirdPersonWeaponMontage = InMontageData.ThirdPersonMontage)
	{
		if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = OwnerCharacter->GetThirdPersonAnimInstance())
		{
			ThirdPersonAnimInstance->Montage_Stop(InBlendOutTime, ThirdPersonWeaponMontage);
		}
	}
	if (UAnimMontage* ThirdPersonWeaponMontage = InMontageData.FirstPersonActiveWeaponMontage)
	{
		if (UIDAnimInstance_Weapon* FirstPersonActiveWeaponAnimInstance = GetFirstPersonActiveWeaponAnimInstance())
		{
			FirstPersonActiveWeaponAnimInstance->Montage_Stop(InBlendOutTime, ThirdPersonWeaponMontage);
		}
	}
	if (UAnimMontage* ThirdPersonWeaponMontage = InMontageData.ThirdPersonActiveWeaponMontage)
	{
		if (UIDAnimInstance_Weapon* ThirdPersonActiveWeaponAnimInstance = GetThirdPersonActiveWeaponAnimInstance())
		{
			ThirdPersonActiveWeaponAnimInstance->Montage_Stop(InBlendOutTime, ThirdPersonWeaponMontage);
		}
	}
	if (APlayerCharacter* OwnerPlayerCharacter = Cast<APlayerCharacter>(OwnerCharacter))
	{
		if (TSubclassOf<UCameraShakeBase> FirstPersonCameraShake = InMontageData.FirstPersonCameraShake)
		{
			for (AIDPlayerController* SamleViewingPlayer : OwnerPlayerCharacter->GetLocalViewingPlayerArray())
			{
				if (AIDPlayerCameraManager* IDPlayerCameraManager = SamleViewingPlayer->GetIDPlayerCameraManager())
				{
					IDPlayerCameraManager->StopAllInstancesOfCameraShake(FirstPersonCameraShake, InBlendOutTime <= 0.0f);
				}
			}
		}
	}
}

void UIDASC_Character::NetMulticast_StopCharacterMontages_Implementation(const FCharacterMontageData& InMontageData, bool bInSkipForOwner, float InBlendOutTime)
{
	if (bInSkipForOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		return;
	}
	StopCharacterMontages_Local(InMontageData, InBlendOutTime);
}

void UIDASC_Character::PlayHolsterCharacterMontages_Replicated(bool bInPredictIfOwner)
{
	if (bInPredictIfOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		PlayHolsterCharacterMontages_Local();
	}
	NetMulticast_PlayHolsterCharacterMontages(bInPredictIfOwner);
}

void UIDASC_Character::PlayHolsterCharacterMontages_Local()
{
	check(!IsRunningDedicatedServer());

	float HolsterAdjustedDuration = 0.0f;

	if (const UWeaponDataAsset* ActiveWeaponAsset = GetWeaponBySlotType(ESlotType::Active).Asset)
	{
		const UIDAttributeSet_Character* AttributeSet = GetAttributeSet<UIDAttributeSet_Character>();
		check(AttributeSet);

		int32 MontageIndex = 0; float HolsterDurationMul = 1.0f;
		BP_GetWeaponHolsterData(ActiveWeaponAsset, MontageIndex, HolsterDurationMul);
		// TODO: Use MontageIndex
		float HolsterUnscaledDuration = UGameplayFunctionLibrary::GetCharacterMontagePlayLength(ActiveWeaponAsset->HolsterMontageData);
		float HolsterDuration = HolsterUnscaledDuration * HolsterDurationMul;

		float StartTime = HolsterUnscaledDuration * GetRelevantSwitchMontageCurrentFraction();
		HolsterAdjustedDuration = HolsterDuration - StartTime;

		UAnimationFunctionLibrary::ToggleCharacterHolsterStaticAnimationData(OwnerCharacter, true, HolsterAdjustedDuration);

		if (HolsterDuration > 0.0f)
		{
			ensure(HolsterAdjustedDuration > 0.0f);
			StopCharacterMontages_Local(ActiveWeaponAsset->EquipMontageData, 0.1f);
			PlayCharacterMontages_Local(ActiveWeaponAsset->HolsterMontageData, StartTime, 1.0f, HolsterDuration);
		}
		if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
		{
			IDWidgetSubsystem->OnCharacterHolsterMontageToggleDelegate.Broadcast(OwnerCharacter);
		}
	}
	LastSwitchMontageStartTime = GetWorld()->GetTimeSeconds();
	LastSwitchMontageEndTime = LastSwitchMontageStartTime + HolsterAdjustedDuration;
}

void UIDASC_Character::NetMulticast_PlayHolsterCharacterMontages_Implementation(bool bInSkipForOwner)
{
	if (bInSkipForOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		return;
	}
	PlayHolsterCharacterMontages_Local();
}

void UIDASC_Character::UpdateLocalThirdPersonAnimationState()
{
	if (const UWeaponDataAsset* ActiveWeaponAsset = GetWeaponBySlotType(ESlotType::Active).Asset)
	{
		UAnimationFunctionLibrary::SetCharacterStaticAnimationData(OwnerCharacter, ActiveWeaponAsset);
	}
	UpdateLocalAimingState();
	UpdateLocalBlockingState();
}
//~ End Animation

//~ Begin Firearm
int32 UIDASC_Character::GetFirearmAmmo() const // UIDASC_Base
{
	if (CustomBehavior && CustomBehavior->IsGetFirearmAmmoImplemented())
	{
		return CustomBehavior->BP_GetFirearmAmmo(this);
	}
	else
	{
		const FInventoryWeapon& ActiveWeapon = GetWeaponBySlotType(ESlotType::Active);

		if (const UFirearmDataAsset* ActiveFirearm = Cast<UFirearmDataAsset>(ActiveWeapon.Asset))
		{
			check(!ActiveWeapon.AmmoData.IsEmpty());
			return ActiveWeapon.AmmoData[0];
		}
		return 0;
	}
}

float UIDASC_Character::GetFirearmSpread(const bool bInWithLastTimeShootAdditive) const
{
	if (CustomBehavior && CustomBehavior->IsGetFirearmSpreadImplemented())
	{
		return CustomBehavior->BP_GetFirearmSpread(this, bInWithLastTimeShootAdditive);
	}
	else if (const UFirearmDataAsset* ActiveFirearmAsset = GetRelevantWeaponAsset_Template<UFirearmDataAsset>())
	{
		return UGameplayFunctionLibrary::GetCharacterFirearmSpread(this, OwnerCharacter->GetCharacterMovement(), ActiveFirearmAsset, bInWithLastTimeShootAdditive);
	}
	return 0.0f;
}

void UIDASC_Character::AddFirearmAmmo(int32 InAmmo, const bool bInOverride) // UIDASC_Base
{
	if (CustomBehavior && CustomBehavior->IsAddFirearmAmmoImplemented())
	{
		CustomBehavior->BP_AddFirearmAmmo(this, InAmmo, bInOverride);
	}
	else
	{
		const FInventoryWeapon& ActiveWeapon = GetWeaponBySlotType(ESlotType::Active);

		if (const UFirearmDataAsset* ActiveFirearmAsset = Cast<UFirearmDataAsset>(ActiveWeapon.Asset))
		{
			check(!ActiveWeapon.AmmoData.IsEmpty());
			int32& TargetAmmo = const_cast<int32&>(ActiveWeapon.AmmoData[0]);
			// TODO: Ammo types with limits in ActiveFirearmAsset
			TargetAmmo = FMath::Clamp(bInOverride ? (InAmmo) : (TargetAmmo + InAmmo), 0, ActiveFirearmAsset->MagazineCapacity);
			TryUpdateInventoryWidget(InventoryData.ActiveSlotIndex);
		}
	}
}

FVector UIDASC_Character::GetShootLocation() const // UIDASC_Base
{
	return OwnerCharacter ? OwnerCharacter->GetViewLocation() : Super::GetShootLocation();
}

FRotator UIDASC_Character::GetShootRotation() const // UIDASC_Base
{
	return OwnerCharacter ? OwnerCharacter->GetAimRotation() : Super::GetShootRotation();
}

void UIDASC_Character::HandlePostShoot()
{
	Super::HandlePostShoot();

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnCharacterShoot.Broadcast(OwnerCharacter);
	}
	if (const UFirearmDataAsset* ActiveFirearmAsset = GetRelevantWeaponAsset_Template<UFirearmDataAsset>())
	{
		float AdjustedRecoilScale = ActiveFirearmAsset->RecoilScale;
		if (HasMatchingGameplayTag(FIDGameplayTags::State_Aiming))
		{
			AdjustedRecoilScale *= 0.5f;
		}
		FRotator RecoilRotation = FRotator(2.0f, 1.0f, 0.0f) * AdjustedRecoilScale;
		UGameplayFunctionLibrary::AddControllerViewRotation(OwnerController, RecoilRotation);
	}
}

void UIDASC_Character::HandleFirearmAmmoDepleted()
{
	if (bTryReloadOnFirearmAmmoDepleted && Server_ReloadAbilityHandle.IsValid())
	{
		TryActivateAbility(Server_ReloadAbilityHandle);
	}
}
//~ End Firearm

//~ Begin Melee
float UIDASC_Character::GetMeleeSwingDamage(const UMeleeDataAsset* InMeleeAsset, const FHitResult& InHitResult) const
{
	float OutDamage = 0.0f;

	if (CharacterCustomBehavior && CharacterCustomBehavior->IsGetMeleeSwingDamageImplemented())
	{
		OutDamage = CharacterCustomBehavior->BP_GetMeleeSwingDamage(this, InMeleeAsset, InHitResult);
	}
	else if (InMeleeAsset)
	{
		OutDamage = InMeleeAsset->SwingDamage;

		if (HasMatchingGameplayTag(FIDGameplayTags::State_Riposting))
		{
			OutDamage *= 2.0f;
		}
	}
	return OutDamage;
}
//~ End Melee

//~ Begin Tracers
FVector UIDASC_Character::GetTracerShootMuzzleFlashLocation() const
{
	USkeletalMeshComponent* ActiveWeaponMesh = OwnerCharacter->IsLocallyViewedFirstPerson() ? GetFirstPersonActiveWeaponMesh() : GetThirdPersonActiveWeaponMesh();
	check(ActiveWeaponMesh);

	FVector MuzzleFlashLocation = ActiveWeaponMesh->GetSocketLocation(TEXT("MuzzleFlashAttachment"));
	return MuzzleFlashLocation;
}
//~ End Tracers

//~ Begin Flashlight
void UIDASC_Character::UpdateFlashlightAttachment()
{
	if (USpotLightComponent* FlashlightComponent = OwnerCharacter->GetFlashlightComponent())
	{
		USkeletalMeshComponent* AttachmentComponent = nullptr;

		const UWeaponDataAsset* ActiveWeaponAsset = GetWeaponBySlotType(ESlotType::Active).Asset;

		if (ActiveWeaponAsset && ActiveWeaponAsset->bAttachFlashlight)
		{
			AttachmentComponent = OwnerCharacter->IsLocallyViewedFirstPerson() ? GetFirstPersonActiveWeaponMesh() : GetThirdPersonActiveWeaponMesh();
			OwnerCharacter->SetFlashlightRotateToView(false);
		}
		else
		{
			AttachmentComponent = OwnerCharacter->GetThirdPersonMesh();
			OwnerCharacter->SetFlashlightRotateToView(true);
		}
		ensure(AttachmentComponent);

		if (AttachmentComponent && AttachmentComponent->GetSkeletalMeshAsset())
		{
			FlashlightComponent->AttachToComponent(AttachmentComponent, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("FlashlightAttachment"));
		}
	}
}

bool UIDASC_Character::TryActivateFlashlightAbility()
{
	if (Server_FlashlightAbilityHandle.IsValid())
	{
		return TryActivateAbility(Server_FlashlightAbilityHandle);
	}
	else
	{
		return false;
	}
}

bool UIDASC_Character::TryCancelFlashlightAbility()
{
	if (Server_FlashlightAbilityHandle.IsValid())
	{
		CancelAbilityHandle(Server_FlashlightAbilityHandle);
		return true;
	}
	else
	{
		return false;
	}
}

void UIDASC_Character::OnFlashlightOnTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	const bool bNewFlashlightOn = InNewCount > 0;

	if (bNewFlashlightOn != bFlashlightOn)
	{
		bFlashlightOn = bNewFlashlightOn;

		if (bFlashlightOn)
		{
			check(InNewCount == 1);
			OnFlashligtOn();
		}
		else
		{
			OnFlashligtOff();
		}
	}
}

void UIDASC_Character::OnFlashligtOn()
{
	USpotLightComponent* FlashlightComponent = OwnerCharacter->GetFlashlightComponent();
	check(FlashlightComponent);

	FlashlightComponent->SetVisibility(true);
}

void UIDASC_Character::OnFlashligtOff()
{
	USpotLightComponent* FlashlightComponent = OwnerCharacter->GetFlashlightComponent();

	if (FlashlightComponent == nullptr)
	{
		return;
	}
	FlashlightComponent->SetVisibility(false);
}
//~ End Flashlight

//~ Begin Ladder
bool UIDASC_Character::TryActivateLadderAbility()
{
	if (Server_LadderAbilityHandle.IsValid())
	{
		return TryActivateAbility(Server_LadderAbilityHandle);
	}
	else
	{
		return false;
	}
}

bool UIDASC_Character::TryCancelLadderAbility()
{
	if (Server_LadderAbilityHandle.IsValid())
	{
		CancelAbilityHandle(Server_LadderAbilityHandle);
		return true;
	}
	else
	{
		return false;
	}
}
//~ End Ladder
