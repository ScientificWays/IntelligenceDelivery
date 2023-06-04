// Scientific Ways

#include "GAS/IDASC_Character.h"

#include "Animation/IDAnimInstance_Item.h"
#include "Animation/AnimationFunctionLibrary.h"
#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"

#include "Camera/IDPlayerCameraManager.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/PlayerCharacter.h"
#include "Gameplay/Characters/FirstPersonMeshComponent.h"

#include "GAS/IDGA_Base.h"
#include "GAS/IDGameplayTags.h"
#include "GAS/IDAttributeSet_Character.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"

#include "Widgets/IDWidgetSubsystem.h"

UIDASC_Character::UIDASC_Character()
{
	AttributeSetClass = UIDAttributeSet_Character::StaticClass();

	MaxRelevantItemNum = 5;

	bInventoryBased = false;
	bDelayedInventoryInitialize = false;
	InventoryType = EInventoryType::Array;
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
	OwnerCharacter = Cast<AIDCharacter_Base>(InAvatarActor);
	check(OwnerCharacter);

	UpdateInventoryCacheAndItemMeshData();
	InitializeScopeSceneCaptureComponent();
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

	MaxWalkSpeedChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetMaxWalkSpeedAttribute()).AddUObject(this, &UIDASC_Character::OnMaxWalkSpeedChanged);
	MaxWalkSpeedCrouchedChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetMaxWalkSpeedCrouchedAttribute()).AddUObject(this, &UIDASC_Character::OnMaxWalkSpeedCrouchedChanged);
	MaxAccelerationChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetMaxAccelerationAttribute()).AddUObject(this, &UIDASC_Character::OnMaxAccelerationChanged);
	BrakingDecelerationWalkingChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetBrakingDecelerationWalkingAttribute()).AddUObject(this, &UIDASC_Character::OnBrakingDecelerationWalkingChanged);
	GravityScaleChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetGravityScaleAttribute()).AddUObject(this, &UIDASC_Character::OnGravityScaleChanged);
	AirControlChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetAirControlAttribute()).AddUObject(this, &UIDASC_Character::OnAirControlChanged);

	RegisterGameplayTagEvent(FIDGameplayTags::Get().State_Aiming, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &UIDASC_Character::OnAimTagCharged);
	RegisterGameplayTagEvent(FIDGameplayTags::Get().State_Blocking, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &UIDASC_Character::OnMeleeBlockingTagChanged);

	RegisterGameplayTagEvent(FIDGameplayTags::Get().State_FlashlightOn, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &UIDASC_Character::OnFlashlightOnTagChanged);
}

void UIDASC_Character::BeginPlay() // UActorComponent
{
	Super::BeginPlay();

	if (GetOwnerRole() == ENetRole::ROLE_Authority)
	{
		const FGameStateClassData& GameStateClassData = IDGameState->GetClassData();

		SetInputAbilities(EIDAbilityInputID::Interact, { GameStateClassData.InteractAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Walk, { GameStateClassData.WalkAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Sprint, { GameStateClassData.SprintAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Jump, { GameStateClassData.JumpAbilityClass, GameStateClassData.ClingAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Crouch, { GameStateClassData.CrouchAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Drop, { GameStateClassData.DropAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Flashlight, { GameStateClassData.FlashlightAbilityClass });

		LadderAbilityHandle = AddInputAbility(static_cast<EIDAbilityInputID>(INDEX_NONE), GameStateClassData.LadderAbilityClass);

		InitializeDefaultStaticAnimationData();

		if (bInventoryBased && !bDelayedInventoryInitialize)
		{
			InitializeInventoryData();
		}
	}
	UpdateInventoryCacheAndItemMeshData();
}
//~ End Initialize

//~ Begin Team
const FTeamIdentity& UIDASC_Character::GetTeamIdentity() const
{
	check(OwnerCharacter);

	return OwnerCharacter->GetTeamIdentity();
}
//~ End Team
	
//~ Begin Info
void UIDASC_Character::UpdateRelevantItemArray()
{
	check(OwnerCharacter);

	RelevantItemArray.Empty();

	if (MaxRelevantItemNum < 1 || InventoryData.SlotArray.Num() <= 0)
	{
		UIDWidgetSubsystem::NotifyCharacterRelevantItemArrayChanged(OwnerCharacter);
		return;
	}
	check(InventoryData.SlotArray.IsValidIndex(InventoryData.ActiveSlotIndex));

	const FName& ActiveItemName = InventoryData.SlotArray[InventoryData.ActiveSlotIndex].Item.ItemName;

	if (!ActiveItemName.IsNone())
	{
		RelevantItemArray.Add(ActiveItemName);

		if (MaxRelevantItemNum == 1)
		{
			UIDWidgetSubsystem::NotifyCharacterRelevantItemArrayChanged(OwnerCharacter);
			return;
		}
	}
	if (InventoryType == EInventoryType::Array || InventoryType == EInventoryType::DeliveryStatic)
	{
		for (const FInventorySlot& SampleSlot : InventoryData.SlotArray)
		{
			if (!SampleSlot.Item.ItemName.IsNone())
			{
				RelevantItemArray.AddUnique(SampleSlot.Item.ItemName);

				if (RelevantItemArray.Num() >= MaxRelevantItemNum)
				{
					break;
				}
			}
		}
	}
	UIDWidgetSubsystem::NotifyCharacterRelevantItemArrayChanged(OwnerCharacter);
}
//~ End Info

//~ Begin Attributes
void UIDASC_Character::OnHealthChanged(const FOnAttributeChangeData& InData) // UIDASC_Base
{
	Super::OnHealthChanged(InData);
	OwnerCharacter->OnHealthChanged(InData.NewValue);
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
void UIDASC_Character::OnAimTagCharged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	UpdateLocalAimingState();
}

void UIDASC_Character::OnMeleeBlockingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	UpdateLocalBlockingState();
}
//~ End Tags

//~ Begin Damage
void UIDASC_Character::PostReceiveDamage(const bool bBlocked, float InDamage, const TSubclassOf<UDamageType>& InDamageTypeClass, AController* InInstigator, AActor* InSource) // UIDASC_Base
{
	check(GetOwnerRole() == ENetRole::ROLE_Authority);

	if (bBlocked)
	{
		IDGameState->OnCharacterBlockedDamage(OwnerCharacter, InDamage);
	}
	else
	{
		IDGameState->OnCharacterReceivedDamage(OwnerCharacter, Cast<AIDCharacter_Base>(InSource), InDamage);
	}
}
//~ End Damage

//~ Begin ViewTarget
void UIDASC_Character::NotifyBecomeViewTarget(APlayerController* InPlayerController) // UIDASC_Base
{
	if (InPlayerController->IsLocalController())
	{
		UpdateInventoryCacheAndItemMeshData();
	}
}

void UIDASC_Character::NotifyEndViewTarget(APlayerController* InPlayerController) // UIDASC_Base
{
	if (InPlayerController->IsLocalController())
	{
		UpdateInventoryCacheAndItemMeshData();
	}
}
//~ End ViewTarget

//~ Begin Invetory | Common
void UIDASC_Character::InitializeInventoryData()
{
	TryRemoveAbility(ShoveAbilityHandle);
	TryRemoveAbility(ReloadAbilityHandle);

	if (InventorySlotNum > 0)
	{
		ShoveAbilityHandle = AddInputAbility(EIDAbilityInputID::Shove, IDGameState->GetClassData().ShoveAbilityClass);
		ReloadAbilityHandle = AddInputAbility(EIDAbilityInputID::Reload, IDGameState->GetClassData().ReloadAbilityClass);
	}
	if (InventoryData.FirstPersonActiveItemMesh)
	{
		InventoryData.FirstPersonActiveItemMesh->ConditionalBeginDestroy();
		InventoryData.FirstPersonActiveItemMesh = nullptr;
	}
	for (FInventorySlot& SampleSlot : InventoryData.SlotArray)
	{
		if (SampleSlot.InactiveItemMesh)
		{
			SampleSlot.InactiveItemMesh->ConditionalBeginDestroy();
			SampleSlot.InactiveItemMesh = nullptr;
		}
	}
	InventoryData.SlotArray.Init(FInventorySlot(), InventorySlotNum);

	for (int32 SampleIndex = 0; SampleIndex < InitialItemArray.Num(); ++SampleIndex)
	{
		if (!InventoryData.SlotArray.IsValidIndex(SampleIndex))
		{
			break;
		}
		const FName& SampleItem = InitialItemArray[SampleIndex];
		SetInventoryItemBySlotIndex(SampleIndex, FInventoryItem({ SampleItem, UGameplayFunctionLibrary::GetExtraDataForItem(this, SampleItem) }));
	}
	UpdateInventoryCacheAndItemMeshData();
}

const FInventorySlot& UIDASC_Character::GetSlotDataBySlotIndex(int32 InIndex) const
{
	return InventoryData.SlotArray.IsValidIndex(InIndex) ? InventoryData.SlotArray[InIndex] : FDefaultInventorySlot::Empty;
}

const FInventorySlot& UIDASC_Character::GetSlotDataBySlotType(ESlotType InType) const
{
	int32 SampleIndex = InType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InType);
	return GetSlotDataBySlotIndex(SampleIndex);
}

const FInventoryItem& UIDASC_Character::GetItemBySlotIndex(int32 InIndex) const
{
	return GetSlotDataBySlotIndex(InIndex).Item;
}

const FInventoryItem& UIDASC_Character::GetItemBySlotType(ESlotType InType) const
{
	return GetSlotDataBySlotType(InType).Item;
}

const FItemCache& UIDASC_Character::GetItemCacheBySlotIndex(int32 InIndex) const
{
	return GetSlotDataBySlotIndex(InIndex).ItemCache;
}

const FItemCache& UIDASC_Character::GetItemCacheBySlotType(ESlotType InType) const
{
	return GetSlotDataBySlotType(InType).ItemCache;
}

UStaticMeshComponent* UIDASC_Character::GetInactiveItemMeshBySlotIndex(int32 InIndex) const
{
	return GetSlotDataBySlotIndex(InIndex).InactiveItemMesh;
}

UFirstPersonMeshComponent* UIDASC_Character::GetFirstPersonActiveItemMesh() const
{
	return InventoryData.FirstPersonActiveItemMesh;
}

USkeletalMeshComponent* UIDASC_Character::GetThirdPersonActiveItemMesh() const
{
	return InventoryData.ThirdPersonActiveItemMesh;
}

UIDAnimInstance_Item* UIDASC_Character::GetFirstPersonActiveItemAnimInstance() const
{
	UFirstPersonMeshComponent* ItemMeshComponent = GetFirstPersonActiveItemMesh();
	return ItemMeshComponent ? Cast<UIDAnimInstance_Item>(ItemMeshComponent->GetAnimInstance()) : nullptr;
}

UIDAnimInstance_Item* UIDASC_Character::GetThirdPersonActiveItemAnimInstance() const
{
	USkeletalMeshComponent* ItemMeshComponent = GetThirdPersonActiveItemMesh();
	return ItemMeshComponent ? Cast<UIDAnimInstance_Item>(ItemMeshComponent->GetAnimInstance()) : nullptr;
}

void UIDASC_Character::SetInventoryItemBySlotType(ESlotType InSlotType, const FInventoryItem& InNewItem)
{
	int32 SampleIndex = InSlotType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InSlotType);
	check(InventoryData.SlotArray.IsValidIndex(SampleIndex));

	SetInventoryItemBySlotIndex(SampleIndex, InNewItem);
}

void UIDASC_Character::SetInventoryItemBySlotIndex(int32 InSlotIndex, const FInventoryItem& InNewItem)
{
	if (InventoryData.SlotArray.IsValidIndex(InSlotIndex))
	{
		InventoryData.SlotArray[InSlotIndex].Item = InNewItem;

		UpdateInventoryCacheAndItemMeshData();
	}
}

void UIDASC_Character::GetConsumableCharges(ESlotType InSlotType, int32& OutCharges, int32& OutMaxCharges)
{
	const FInventoryItem& ConsumableItem = GetItemBySlotType(InSlotType);
	check(!ConsumableItem.ItemName.IsNone());

	const FConsumableData* ConsumableData = GetItemCacheBySlotType(InSlotType).ConsumableData;
	check(ConsumableData);

	OutCharges = ConsumableItem.ExtraData[0];
	OutMaxCharges = ConsumableData->MaxCharges;
}

void UIDASC_Character::SetConsumableCharges(ESlotType InSlotType, const bool bOverride, int32 InCharges)
{
	int32 TargetSlotIndex = InSlotType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InSlotType);

	FInventoryItem& ConsumableItem = InventoryData.SlotArray[TargetSlotIndex].Item;
	int32& Charges = ConsumableItem.ExtraData[0];

	const FConsumableData* ConsumableData = GetItemCacheBySlotType(InSlotType).ConsumableData;
	check(ConsumableData);
	Charges = FMath::Clamp(bOverride ? InCharges : Charges + InCharges, 0, ConsumableData->MaxCharges);

	TryUpdateInventoryWidget(TargetSlotIndex);
}

void UIDASC_Character::GetPlaceableCharges(ESlotType InSlotType, int32& OutCharges, int32& OutMaxCharges)
{
	const FInventoryItem& PlaceableItem = GetItemBySlotType(InSlotType);
	check(!PlaceableItem.ItemName.IsNone());

	const FPlaceableData* PlaceableData = GetItemCacheBySlotType(InSlotType).PlaceableData;
	check(PlaceableData);

	OutCharges = PlaceableItem.ExtraData[0];
	OutMaxCharges = PlaceableData->PlaceMaxCharges;
}

void UIDASC_Character::SetPlaceableCharges(ESlotType InSlotType, const bool bOverride, int32 InCharges)
{
	int32 TargetSlotIndex = InSlotType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InSlotType);

	FInventoryItem& PlaceableItem = InventoryData.SlotArray[TargetSlotIndex].Item;
	int32& Charges = PlaceableItem.ExtraData[0];

	const FPlaceableData* PlaceableData = GetItemCacheBySlotType(InSlotType).PlaceableData;
	check(PlaceableData);
	Charges = FMath::Clamp(bOverride ? InCharges : Charges + InCharges, 0, PlaceableData->PlaceMaxCharges);

	TryUpdateInventoryWidget(TargetSlotIndex);
}

bool UIDASC_Character::CanPickUpItem(const FInventoryItem& InNewItem, int32 InTargetSlotIndex) const
{
	if (InTargetSlotIndex == INDEX_NONE)
	{
		if (InventoryType == EInventoryType::DeliveryStatic)
		{
			const UDataTable* ItemDataTable = IDGameState->GetClassData().ItemDataTable;
			check(ItemDataTable);

			const FItemData* NewItemData = ItemDataTable->FindRow<FItemData>(InNewItem.ItemName, FString());
			checkf(NewItemData, TEXT("UIDASC_Character::CanPickUpItem() Checking invalid item! (%s)"), *InNewItem.ItemName.ToString());

			ESlotType SlotType = NewItemData->SlotType;
			InTargetSlotIndex = static_cast<int32>(SlotType);
		}
		else
		{
			return false;
			//checkf(false, TEXT("UIDASC_Character::CanPickUpItem() Only EInventoryType::DeliveryStatic is supported for now!"));
			//InTargetSlotIndex = GetFreeSlotIndex(InNewItem);
		}
	}
	const FInventoryItem& CurrentItem = GetItemBySlotIndex(InTargetSlotIndex);
	return CurrentItem.ItemName != InNewItem.ItemName;
}

bool UIDASC_Character::TryGiveItem(const FInventoryItem& InNewItem)
{
	if (!CanPickUpItem(InNewItem))
	{
		return false;
	}
	const UDataTable* ItemDataTable = IDGameState->GetClassData().ItemDataTable;
	check(ItemDataTable);

	const FItemData* NewItemData = ItemDataTable->FindRow<FItemData>(InNewItem.ItemName, FString());

	if (!NewItemData)
	{
		UE_LOG(LogServer, Error, TEXT("%s TryGiveItem() invalid item name"), *GetName());

		return false;
	}
	if (GetOwnerRole() == ENetRole::ROLE_Authority)
	{
		ESlotType SlotType = NewItemData->SlotType;
		int32 SlotIndex = static_cast<int32>(SlotType);

		TryDropItem(SlotType);
		SetInventoryItemBySlotIndex(SlotIndex, InNewItem);

		// If updated slot index is not active slot index, switch to it
		if (SlotIndex != InventoryData.ActiveSlotIndex)
		{
			HandleEquipItem(SlotIndex);
		}
		OwnerCharacter->K2_OnPickupItem(InNewItem);
	}
	else
	{
		ServerTryGiveItem(InNewItem);
	}
	return true;
}

void UIDASC_Character::ServerTryGiveItem_Implementation(const FInventoryItem& InNewItem)
{
	TryGiveItem(InNewItem);
}

void UIDASC_Character::TryDropItem(ESlotType InSlotType)
{
	check(GetOwnerRole() == ENetRole::ROLE_Authority);

	const FInventoryItem& SampleItem = GetItemBySlotType(InSlotType);

	if (SampleItem.ItemName.IsNone() || bInventoryDisabled)
	{
		return;
	}
	OnDropItemDelegate.Broadcast(SampleItem);

	SetInventoryItemBySlotType(InSlotType, FDefaultInventoryItem::None);
}

void UIDASC_Character::ServerTryDropItem_Implementation(ESlotType InSlotType)
{
	TryDropItem(InSlotType);
}

void UIDASC_Character::RemoveAllItems(const bool bDrop)
{
	for (FInventorySlot& InventorySlot : InventoryData.SlotArray)
	{
		if (!InventorySlot.Item.ItemName.IsNone())
		{
			OnDropItemDelegate.Broadcast(InventorySlot.Item);
		}
		InventorySlot.Item = FInventoryItem();
	}
	UpdateInventoryCacheAndItemMeshData();
}

void UIDASC_Character::TryUpdateInventoryWidget(int32 InTargetSlotIndex)
{
	if (GetWorld()->bIsTearingDown)
	{
		return;
	}
	if (OwnerPlayerController && OwnerPlayerController->IsLocalPlayerController())
	{
		UIDWidgetSubsystem::NotifyLocalInventoryChanged(InTargetSlotIndex);

		if (InTargetSlotIndex == InventoryData.ActiveSlotIndex)
		{
			UIDWidgetSubsystem::NotifyLocalActiveItemInfoChanged();
		}
	}
}

void UIDASC_Character::OnRep_InventoryData()
{
	UpdateInventoryCacheAndItemMeshData();
}
//~ End Inventory | Common

//~ Begin Inventory | Cache
void UIDASC_Character::UpdateInventoryCacheAndItemMeshData()
{
	if (IDGameState == nullptr)
	{
		return;
	}
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		FInventorySlot& SampleSlot = InventoryData.SlotArray[SampleIndex];
		const FName& SampleItemName = SampleSlot.ItemCache.ItemName;

		if (SampleItemName != SampleSlot.Item.ItemName
			|| (SampleIndex == InventoryData.ActiveSlotIndex && InventoryData.ActiveSlotItemName != SampleItemName))
		{
			UpdateItemCacheByIndex(SampleIndex);

			if (SampleIndex == InventoryData.ActiveSlotIndex)
			{
				if (InventoryData.FirstPersonActiveItemMesh == nullptr)
				{
					CreateFirstPersonActiveItemMeshComponent(InventoryData.FirstPersonActiveItemMesh);
					check(InventoryData.FirstPersonActiveItemMesh);
				}
				if (InventoryData.ThirdPersonActiveItemMesh == nullptr)
				{
					CreateThirdPersonActiveItemMeshComponent(InventoryData.ThirdPersonActiveItemMesh);
					check(InventoryData.ThirdPersonActiveItemMesh);
				}
				InventoryData.ActiveSlotItemName = SampleItemName;

				UpdateFirstThirdPersonActiveItemMesh();

				UAnimationFunctionLibrary::SetCharacterStaticAnimationData(OwnerCharacter, SampleSlot.ItemCache.ItemData);

				OnEquipNewItem();

				UpdateLocalAimingState();
				UpdateLocalBlockingState();

				if (OwnerCharacter->GetFlashlightComponent())
				{
					UpdateFlashlightAttachment();
				}
			}
			else
			{
				if (SampleSlot.InactiveItemMesh == nullptr)
				{
					CreateIncativeItemMeshComponent(SampleSlot.InactiveItemMesh);
					check(SampleSlot.InactiveItemMesh);
				}
				UpdateThirdPersonInactiveItemMesh(SampleIndex);
			}
		}
	}
	if (ScopeSceneCaptureComponent)
	{
		UpdateScopeMaterialState();
	}
	TryUpdateInventoryWidget();

	UpdateRelevantItemArray();
}

void UIDASC_Character::UpdateItemCacheByIndex(int32 InSlotIndex)
{
	if (IDGameState == nullptr)
	{
		return;
	}
	FInventorySlot& InventorySlot = InventoryData.SlotArray[InSlotIndex];

	FItemCache& SampleItemCache = InventorySlot.ItemCache;

	SampleItemCache.ItemName = InventorySlot.Item.ItemName;
	SampleItemCache.ItemData = nullptr;
	SampleItemCache.FirearmData = nullptr;
	SampleItemCache.ThrowableData = nullptr;
	SampleItemCache.ConsumableData = nullptr;

	if (!InventorySlot.Item.ItemName.IsNone())
	{
		const UDataTable* ItemDataTable = IDGameState->GetClassData().ItemDataTable;
		check(ItemDataTable);

		SampleItemCache.ItemData = ItemDataTable->FindRow<FItemData>(SampleItemCache.ItemName, FString());
		check(SampleItemCache.ItemData);

		switch (SampleItemCache.ItemData->ItemType)
		{
			case EItemType::Firearm:
			{
				const UDataTable* FirearmDataTable = IDGameState->GetClassData().FirearmDataTable;
				check(FirearmDataTable);

				SampleItemCache.FirearmData = FirearmDataTable->FindRow<FFirearmData>(SampleItemCache.ItemData->ExtraDataTableRow, FString());
				check(SampleItemCache.FirearmData);
				break;
			}
			case EItemType::Melee:
			{
				const UDataTable* MeleeDataTable = IDGameState->GetClassData().MeleeDataTable;
				check(MeleeDataTable);

				SampleItemCache.MeleeData = MeleeDataTable->FindRow<FMeleeData>(SampleItemCache.ItemData->ExtraDataTableRow, FString());
				check(SampleItemCache.MeleeData);
				break;
			}
			case EItemType::Throwable:
			{
				const UDataTable* ThrowableDataTable = IDGameState->GetClassData().ThrowableDataTable;
				check(ThrowableDataTable);

				SampleItemCache.ThrowableData = ThrowableDataTable->FindRow<FThrowableData>(SampleItemCache.ItemData->ExtraDataTableRow, FString());
				check(SampleItemCache.ThrowableData);

				break;
			}
			case EItemType::Consumable:
			{
				const UDataTable* ConsumableDataTable = IDGameState->GetClassData().ConsumableDataTable;
				check(ConsumableDataTable);

				SampleItemCache.ConsumableData = ConsumableDataTable->FindRow<FConsumableData>(SampleItemCache.ItemData->ExtraDataTableRow, FString());
				check(SampleItemCache.ConsumableData);

				break;
			}
			case EItemType::Placeable:
			{
				const UDataTable* PlaceableDataTable = IDGameState->GetClassData().PlaceableDataTable;
				check(PlaceableDataTable);

				SampleItemCache.PlaceableData = PlaceableDataTable->FindRow<FPlaceableData>(SampleItemCache.ItemData->ExtraDataTableRow, FString());
				check(SampleItemCache.PlaceableData);

				break;
			}
			case EItemType::Custom:
			{
				// TODO: overridable implementation somewhere for custom type

				break;
			}
			default:
			{
				checkNoEntry();

				break;
			}
		}
	}
}

void UIDASC_Character::CreateFirstPersonActiveItemMeshComponent(TObjectPtr<UFirstPersonMeshComponent>& InMeshComponent)
{
	InMeshComponent = NewObject<UFirstPersonMeshComponent>(this);

	InMeshComponent->CastShadow = false;
	InMeshComponent->bCastHiddenShadow = false;
	InMeshComponent->SetOwnerNoSee(false);
	InMeshComponent->SetOnlyOwnerSee(true);
	InMeshComponent->SetCollisionProfileName(TEXT("CharacterMesh"));
	InMeshComponent->RegisterComponent();
}

void UIDASC_Character::CreateThirdPersonActiveItemMeshComponent(TObjectPtr<USkeletalMeshComponent>& InMeshComponent)
{
	InMeshComponent = NewObject<USkeletalMeshComponent>(this);

	InMeshComponent->CastShadow = true;
	InMeshComponent->bCastHiddenShadow = true;
	InMeshComponent->SetOwnerNoSee(true);
	InMeshComponent->SetOnlyOwnerSee(false);
	InMeshComponent->SetCollisionProfileName(TEXT("CharacterMesh"));
	InMeshComponent->RegisterComponent();
}

void UIDASC_Character::CreateIncativeItemMeshComponent(TObjectPtr<UStaticMeshComponent>& InMeshComponent)
{
	InMeshComponent = NewObject<UStaticMeshComponent>(this);

	InMeshComponent->CastShadow = true;
	InMeshComponent->bCastHiddenShadow = true;
	InMeshComponent->SetOwnerNoSee(true);
	InMeshComponent->SetOnlyOwnerSee(false);
	InMeshComponent->SetCollisionProfileName(TEXT("CharacterMesh"));
	InMeshComponent->RegisterComponent();
}

void UIDASC_Character::UpdateFirstThirdPersonActiveItemMesh()
{
	const FInventorySlot& ActiveSlot = GetSlotDataBySlotType(ESlotType::Active);

	if (ActiveSlot.Item.ItemName.IsNone())
	{
		InventoryData.FirstPersonActiveItemMesh->SetSkeletalMesh(nullptr);
		InventoryData.ThirdPersonActiveItemMesh->SetSkeletalMesh(nullptr);
	}
	else
	{
		const FItemData* ItemData = ActiveSlot.ItemCache.ItemData;
		check(ItemData);

		InventoryData.FirstPersonActiveItemMesh->SetSkeletalMesh(ItemData->SkeletalMesh);
		InventoryData.ThirdPersonActiveItemMesh->SetSkeletalMesh(ItemData->SkeletalMesh);

		InventoryData.FirstPersonActiveItemMesh->AttachToComponent(OwnerCharacter->GetFirstPersonMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("ActiveItemAttachment"));
		InventoryData.ThirdPersonActiveItemMesh->AttachToComponent(OwnerCharacter->GetThirdPersonMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("ActiveItemAttachment"));

		InventoryData.FirstPersonActiveItemMesh->SetAnimClass(ItemAnimInstanceClass);
		InventoryData.ThirdPersonActiveItemMesh->SetAnimClass(ItemAnimInstanceClass);
	}
}

void UIDASC_Character::UpdateThirdPersonInactiveItemMesh(int32 InSlotIndex)
{
	FInventorySlot& InventorySlot = InventoryData.SlotArray[InSlotIndex];

	if (InventorySlot.Item.ItemName.IsNone() || InSlotIndex == InventoryData.ActiveSlotIndex)
	{
		InventorySlot.InactiveItemMesh->SetStaticMesh(nullptr);
	}
	else
	{
		const FItemData* ItemData = InventorySlot.ItemCache.ItemData;
		check(ItemData);

		InventorySlot.InactiveItemMesh->SetStaticMesh(ItemData->StaticMesh);
		InventorySlot.InactiveItemMesh->AttachToComponent(OwnerCharacter->GetThirdPersonMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), ItemData->ThirdPersonInactiveAttachmentPoint);
		InventorySlot.InactiveItemMesh->SetRelativeTransform(ItemData->ThirdPersonInactiveAttachmentTransform);
	}
}

void UIDASC_Character::UpdateLocalAimingState()
{
	const FFirearmData* FirearmData = GetItemCacheBySlotIndex(InventoryData.ActiveSlotIndex).FirearmData;

	if (FirearmData == nullptr)
	{
		return;
	}
	if (GetGameplayTagCount(FIDGameplayTags::Get().State_Aiming))
	{
		UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(OwnerCharacter, true, FirearmData->AimToggleTime, true, true);
		UAnimationFunctionLibrary::ToggleCharacterEnableIdleAnimation(OwnerCharacter, !FirearmData->bUseScopeMaterial, true, false);
	}
	else
	{
		UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(OwnerCharacter, false, FirearmData->AimToggleTime, true, true);
		UAnimationFunctionLibrary::ToggleCharacterEnableIdleAnimation(OwnerCharacter, true, true, false);
	}
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OwnerCharacter))
	{
		PlayerCharacter->UpdateViewingPlayerAimingState(OwnerPlayerController);
	}
}

void UIDASC_Character::UpdateLocalBlockingState()
{
	const FMeleeData* MeleeData = GetItemCacheBySlotIndex(InventoryData.ActiveSlotIndex).MeleeData;

	if (MeleeData == nullptr)
	{
		return;
	}
	if (GetGameplayTagCount(FIDGameplayTags::Get().State_Blocking))
	{
		UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(OwnerCharacter, true, MeleeData->BlockData.EnterPoseDelay, true, true);
	}
	else
	{
		UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(OwnerCharacter, false, MeleeData->BlockData.LeavePoseDelay, true, true);
	}
}
//~ End Inventory | Cache

//~ Begin Inventory | ItemSwitch
bool UIDASC_Character::TrySwitchToValidItem()
{
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		if (!InventoryData.SlotArray[SampleIndex].Item.ItemName.IsNone())
		{
			return HolsterActiveItemAndRequestSwitch(SampleIndex);
		}
	}
	return false;
}

bool UIDASC_Character::TrySwitchToItemBySlotIndex(int32 InSlotIndex)
{
	return HolsterActiveItemAndRequestSwitch(InSlotIndex);
}

bool UIDASC_Character::TrySwitchToItemBySlotType(ESlotType InSlotType)
{
	return TrySwitchToItemBySlotIndex(InSlotType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InSlotType));
}

bool UIDASC_Character::TrySwitchToItemByItemType(EItemType InItemType)
{
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		if (InventoryData.SlotArray[SampleIndex].ItemCache.ItemData->ItemType == InItemType)
		{
			return HolsterActiveItemAndRequestSwitch(SampleIndex);
		}
	}
	return false;
}

bool UIDASC_Character::TrySwitchItemScroll(const bool bScrollUp)
{
	int32 NewSlotIndex = InventoryData.ActiveSlotIndex;

	if (bScrollUp)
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
	return TrySwitchToItemBySlotIndex(NewSlotIndex);
}

bool UIDASC_Character::CanHolsterActiveItemAndRequestSwitch(int32 InSlotIndex)
{
	// Reject when index is invalid, trying to select active slot or items are blocked
	return InventoryData.SlotArray.IsValidIndex(InSlotIndex)
		&& InventoryData.ActiveSlotIndex != InSlotIndex
		&& GetGameplayTagCount(FIDGameplayTags::Get().Effect_BlockActivation_Item) == 0;
}

void UIDASC_Character::InputItemSwitchScroll(const FInputActionInstance& InActionInstance)
{
	float InputValue = InActionInstance.GetValue().Get<float>();
	TrySwitchItemScroll(InputValue > 0.0f);
}

void UIDASC_Character::InputItemSwitchDirect(const FInputActionInstance& InActionInstance)
{
	float InputValue = InActionInstance.GetValue().Get<float>();
	TrySwitchToItemBySlotIndex((int32)InputValue - 1);
}

bool UIDASC_Character::HolsterActiveItemAndRequestSwitch(int32 InSlotIndex)
{
	if (!CanHolsterActiveItemAndRequestSwitch(InSlotIndex))
	{
		return false;
	}
	if (const FItemData* ActiveItemData = GetItemCacheBySlotType(ESlotType::Active).ItemData)
	{
		const UIDAttributeSet_Character* AttributeSet = GetAttributeSet<UIDAttributeSet_Character>();
		check(AttributeSet);

		float HolsterDuration = ActiveItemData->HolsterDuration / AttributeSet->GetItemSwitchSpeedMul();
		UAnimationFunctionLibrary::ToggleCharacterHolsterStaticAnimationData(OwnerCharacter, true, HolsterDuration);

		if (GetOwnerRole() == ENetRole::ROLE_Authority)
		{
			if (HolsterDuration > 0.0f)
			{
				// Skip playing montages for owner if owner is not server local player controller
				NetMulticast_PlayCharacterMontages(!OwnerCharacter->IsLocallyPlayerControlled(), ActiveItemData->HolsterMontageData, HolsterDuration);
				TryApplyGameplayEffectByClass(IDGameState->GetClassData().BlockItemEffectClass, HolsterDuration);

				FTimerManager& TimerManager = GetWorld()->GetTimerManager();
				check(!TimerManager.TimerExists(HolsterDelayHandle));

				TimerManager.SetTimer(HolsterDelayHandle, FTimerDelegate::CreateLambda([this, InSlotIndex]
				{
					HandleEquipItem(InSlotIndex);
				}), HolsterDuration, false);

				return true;
			}
		}
		else
		{
			if (HolsterDuration > 0.0f)
			{
				PlayCharacterMontages_Local(ActiveItemData->HolsterMontageData, HolsterDuration);
			}
		}
	}
	if (GetOwnerRole() != ENetRole::ROLE_Authority)
	{
		ServerHolsterAndSwitchActiveItem(InSlotIndex);
	}
	else
	{
		HandleEquipItem(InSlotIndex);
	}
	return true;
}

void UIDASC_Character::ServerHolsterAndSwitchActiveItem_Implementation(int32 InSlotIndex)
{
	HolsterActiveItemAndRequestSwitch(InSlotIndex);
}

void UIDASC_Character::HandleEquipItem(int32 InSlotIndex)
{
	check(GetOwnerRole() == ENetRole::ROLE_Authority);

	if (bInventoryDisabled)
	{
		return;
	}
	InventoryData.ActiveSlotIndex = InSlotIndex;

	UpdateInventoryCacheAndItemMeshData();

	//InventoryData.ActiveSlotItemName = GetItemBySlotIndex(InventoryData.ActiveSlotIndex).ItemName;

	OnEquipNewItem();
}

void UIDASC_Character::OnEquipNewItem()
{
	if (GetOwnerRole() == ENetRole::ROLE_Authority)
	{
		CancelAbilities(&FIDGameplayTags::Get().Ability_Item.GetSingleTagContainer());

		TryRemoveAbility(UsePrimaryAbilityHandle);
		TryRemoveAbility(UseSecondaryAbilityHandle);

		if (const FItemData* ActiveItemData = GetItemCacheBySlotIndex(InventoryData.ActiveSlotIndex).ItemData)
		{
			UsePrimaryAbilityHandle = AddInputAbility(EIDAbilityInputID::UsePrimary, ActiveItemData->AbilityPrimary);
			UseSecondaryAbilityHandle = AddInputAbility(EIDAbilityInputID::UseSecondary, ActiveItemData->AbilitySecondary);
		}
	}
	ApplyEquipEffectsAndPlayMontages();

	OnEquipNewItemDelegate.Broadcast();
}

bool UIDASC_Character::ApplyEquipEffectsAndPlayMontages()
{
	if (const FItemData* ActiveItemData = GetItemCacheBySlotIndex(InventoryData.ActiveSlotIndex).ItemData)
	{
		const UIDAttributeSet_Character* AttributeSet = GetAttributeSet<UIDAttributeSet_Character>();
		check(AttributeSet);

		float EquipDuration = ActiveItemData->EquipDuration / AttributeSet->GetItemSwitchSpeedMul();
		UAnimationFunctionLibrary::ToggleCharacterHolsterStaticAnimationData(OwnerCharacter, false, EquipDuration * 0.5f);

		if (EquipDuration > 0.0f)
		{
			PlayCharacterMontages_Local(ActiveItemData->EquipMontageData, EquipDuration);
			TryApplyGameplayEffectByClass(IDGameState->GetClassData().BlockItemEffectClass, EquipDuration * 0.75f);
		}
		return true;
	}
	return false;
}
//~ End Inventory | ItemSwitch

//~ Begin Inventory | Disabled
void UIDASC_Character::UpdateInventoryDisabledState()
{
	const bool bStumbled = GetGameplayTagCount(FIDGameplayTags::Get().State_Stumbled) > 0;
	const bool bCaptured = GetGameplayTagCount(FIDGameplayTags::Get().State_Captured) > 0;

	SetInventoryDisabled(bStumbled || bCaptured);
}

void UIDASC_Character::SetInventoryDisabled(const bool bNewState)
{
	if (bInventoryDisabled == bNewState)
	{
		return;
	}
	bInventoryDisabled = bNewState;

	if (bInventoryDisabled)
	{
		if (!InventoryDisableEffectHandle.IsValid())
		{
			check(InventoryDisableEffectClass);
			InventoryDisableEffectHandle = TryApplyGameplayEffectByClass(InventoryDisableEffectClass);
		}
		if (const FItemData* ActiveItemData = GetItemCacheBySlotIndex(InventoryData.ActiveSlotIndex).ItemData)
		{
			float HolsterDuration = ActiveItemData->HolsterDuration * 0.5f;
			UAnimationFunctionLibrary::ToggleCharacterHolsterStaticAnimationData(OwnerCharacter, true, HolsterDuration);

			if (HolsterDuration > 0.0f)
			{
				PlayCharacterMontages_Local(ActiveItemData->HolsterMontageData, HolsterDuration);
			}
			CancelAbilities(&FIDGameplayTags::Get().Ability_Item.GetSingleTagContainer());
		}
	}
	else
	{
		if (InventoryDisableEffectHandle.IsValid())
		{
			RemoveActiveGameplayEffect(InventoryDisableEffectHandle);
		}
		if (const FItemData* ActiveItemData = GetItemCacheBySlotIndex(InventoryData.ActiveSlotIndex).ItemData)
		{
			// Call this to stop DefaultGroup montages like Holster without auto blend out
			UAnimationFunctionLibrary::SetCharacterStaticAnimationData(OwnerCharacter, ActiveItemData);
			ApplyEquipEffectsAndPlayMontages();
		}
	}
}

void UIDASC_Character::OnRep_InventoryDisabled()
{
	SetInventoryDisabled(bInventoryDisabled);
}
//~ End Inventory | Disabled

//~ Begin Aim
//~ End Aim

//~ Begin Scope
void UIDASC_Character::UpdateScopeMaterialState()
{
	check(OwnerCharacter && ScopeSceneCaptureComponent);

	const FFirearmData* ActiveItemFirearmData = GetItemCacheBySlotType(ESlotType::Active).FirearmData;

	if (OwnerCharacter->IsLocallyViewedFirstPerson() && ActiveItemFirearmData && ActiveItemFirearmData->bUseScopeMaterial)
	{
		EnableScopeMaterialUpdate(ActiveItemFirearmData->ScopeFOV);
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
/*void UIDASC_Character::TryPlayAnimation(int32 InSlotIndex, const FCharacterMontageData_Replicated& InReplicatedData)
{
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Cyan, TEXT("TryPlayAnimation()"));

	if (InReplicatedData.TimeMul != 0.0f)
	{
		MulticastPlayAnimation(InSlotIndex, InReplicatedData);
	}
}

void UIDASC_Character::TryStopActiveAnimation(int32 InSlotIndex, float InBlendOutTime)
{
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Cyan, TEXT("TryStopActiveAnimation()"));

	MulticastStopAnimation(InSlotIndex, InBlendOutTime);
}

void UIDASC_Character::TryClearReplicatedAnimationSlot(int32 InSlotIndex)
{
	check(!IsRunningDedicatedServer());

	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Cyan, TEXT("TryClearReplicatedAnimationSlot()"));

	if (FCharacterMontageSlotData* AnimationSlot = ReplicatedAnimationSlotMap.Find(InSlotIndex))
	{
		FTimerManager& TimerManager = GetWorld()->GetTimerManager();
		TimerManager.ClearTimer(AnimationSlot->AutoRemoveHandle);
		ReplicatedAnimationSlotMap.Remove(InSlotIndex);
	}
}*/

void UIDASC_Character::PlayCharacterMontages_Replicated(bool bPredictIfOwner, const FCharacterMontageData& InMontageData, float InTimeMul, float InStartTime, float InCameraShakeScale)
{
	if (bPredictIfOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		PlayCharacterMontages_Local(InMontageData, InTimeMul, InStartTime, InCameraShakeScale);
	}
	NetMulticast_PlayCharacterMontages(bPredictIfOwner, InMontageData, InTimeMul, InStartTime, InCameraShakeScale);
}

void UIDASC_Character::PlayCharacterMontages_Local(const FCharacterMontageData& InMontageData, float InTimeMul, float InStartTime, float InCameraShakeScale)
{
	check(!IsRunningDedicatedServer());

	if (OwnerCharacter->IsLocallyViewedFirstPerson())
	{
		if (InMontageData.FirstPersonMontage)
		{
			if (UIDAnimInstance_FirstPerson* FirstPersonAnimInstance = OwnerCharacter->GetFirstPersonAnimInstance())
			{
				FirstPersonAnimInstance->Montage_Play(InMontageData.FirstPersonMontage, 1.0f / InTimeMul, EMontagePlayReturnType::Duration, InStartTime, false);
			}
		}
		if (InMontageData.FirstPersonActiveItemMontage)
		{
			if (UIDAnimInstance_Item* FirstPersonActiveItemAnimInstance = GetFirstPersonActiveItemAnimInstance())
			{
				FirstPersonActiveItemAnimInstance->Montage_Play(InMontageData.FirstPersonActiveItemMontage, 1.0f / InTimeMul, EMontagePlayReturnType::Duration, InStartTime, false);
			}
		}
		if (InMontageData.FirstPersonCameraShake && OwnerPlayerController)
		{
			if (AIDPlayerCameraManager* IDPlayerCameraManager = OwnerPlayerController->GetIDPlayerCameraManager())
			{
				// Multiple camera shakes crash bug workaround
				if (!IDPlayerCameraManager->HasAnyActiveCameraShake())
				{
					IDPlayerCameraManager->StartCameraShake(InMontageData.FirstPersonCameraShake, InCameraShakeScale);
				}
			}
		}
	}
	if (true)
	{
		if (InMontageData.ThirdPersonMontage)
		{
			if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = OwnerCharacter->GetThirdPersonAnimInstance())
			{
				ThirdPersonAnimInstance->Montage_Play(InMontageData.ThirdPersonMontage, 1.0f / InTimeMul, EMontagePlayReturnType::Duration, InStartTime, false);
			}
		}
		if (InMontageData.ThirdPersonActiveItemMontage)
		{
			if (UIDAnimInstance_Item* ThirdPersonActiveItemAnimInstance = GetThirdPersonActiveItemAnimInstance())
			{
				ThirdPersonActiveItemAnimInstance->Montage_Play(InMontageData.ThirdPersonActiveItemMontage, 1.0f / InTimeMul, EMontagePlayReturnType::Duration, InStartTime, false);
			}
		}
	}
}

void UIDASC_Character::NetMulticast_PlayCharacterMontages_Implementation(bool bSkipForOwner, const FCharacterMontageData& InMontageData, float InTimeMul, float InStartTime, float InCameraShakeScale)
{
	if (bSkipForOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		return;
	}
	PlayCharacterMontages_Local(InMontageData, InTimeMul, InStartTime, InCameraShakeScale);
}

void UIDASC_Character::StopCharacterMontages_Replicated(bool bPredictIfOwner, const FCharacterMontageData& InMontageData, float InBlendOutTime)
{
	if (bPredictIfOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		StopCharacterMontages_Local(InMontageData, InBlendOutTime);
	}
	NetMulticast_StopCharacterMontages(bPredictIfOwner, InMontageData, InBlendOutTime);
}

void UIDASC_Character::StopCharacterMontages_Local(const FCharacterMontageData& InMontageData, float InBlendOutTime)
{
	check(!IsRunningDedicatedServer());

	if (InMontageData.FirstPersonMontage)
	{
		if (UIDAnimInstance_FirstPerson* FirstPersonAnimInstance = OwnerCharacter->GetFirstPersonAnimInstance())
		{
			FirstPersonAnimInstance->Montage_Stop(InBlendOutTime, InMontageData.FirstPersonMontage);
		}
	}
	if (InMontageData.ThirdPersonMontage)
	{
		if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = OwnerCharacter->GetThirdPersonAnimInstance())
		{
			ThirdPersonAnimInstance->Montage_Stop(InBlendOutTime, InMontageData.ThirdPersonMontage);
		}
	}
	if (InMontageData.FirstPersonActiveItemMontage)
	{
		if (UIDAnimInstance_Item* FirstPersonActiveItemAnimInstance = GetFirstPersonActiveItemAnimInstance())
		{
			FirstPersonActiveItemAnimInstance->Montage_Stop(InBlendOutTime, InMontageData.FirstPersonActiveItemMontage);
		}
	}
	if (InMontageData.ThirdPersonActiveItemMontage)
	{
		if (UIDAnimInstance_Item* ThirdPersonActiveItemAnimInstance = GetThirdPersonActiveItemAnimInstance())
		{
			ThirdPersonActiveItemAnimInstance->Montage_Stop(InBlendOutTime, InMontageData.ThirdPersonActiveItemMontage);
		}
	}
	if (InMontageData.FirstPersonCameraShake && OwnerPlayerController)
	{
		if (AIDPlayerCameraManager* IDPlayerCameraManager = OwnerPlayerController->GetIDPlayerCameraManager())
		{
			IDPlayerCameraManager->StopAllInstancesOfCameraShake(InMontageData.FirstPersonCameraShake, InBlendOutTime == 0.0f);
		}
	}
}

void UIDASC_Character::NetMulticast_StopCharacterMontages_Implementation(bool bSkipForOwner, const FCharacterMontageData& InMontageData, float InBlendOutTime)
{
	if (bSkipForOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		return;
	}
	StopCharacterMontages_Local(InMontageData, InBlendOutTime);
}

void UIDASC_Character::InitializeDefaultStaticAnimationData()
{
	UAnimationFunctionLibrary::SetCharacterDefaultStaticAnimationData(OwnerCharacter, DefaultFirstPersonStaticAnimationData, DefaultThirdPersonStaticAnimationData, true);
}
//~ End Animation

//~ Begin Firearm
FVector UIDASC_Character::GetShootLocation() const
{
	return OwnerCharacter ? OwnerCharacter->GetViewLocation() : Super::GetShootLocation();
}

FRotator UIDASC_Character::GetShootRotation() const
{
	return OwnerCharacter ? OwnerCharacter->GetAimRotation() : Super::GetShootRotation();
}

const FFirearmData& UIDASC_Character::GetRelevantFirearmData() const // UIDASC_Base
{
	if (const FFirearmData* FirearmData = GetItemCacheBySlotType(ESlotType::Active).FirearmData)
	{
		return *FirearmData;
	}
	else
	{
		return Super::GetRelevantFirearmData();
	}
}

void UIDASC_Character::GetActiveFirearmAmmo(int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) // UIDASC_Base
{
	return GetFirearmAmmoBySlotType(ESlotType::Active, OutMagazineAmmo, OutMaxMagazineAmmo, OutReserveAmmo, OutMaxReserveAmmo);
}

void UIDASC_Character::SetActiveFirearmAmmo(const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp) // UIDASC_Base
{
	SetFirearmAmmoBySlotIndex(InventoryData.ActiveSlotIndex, bMagazineOverride, InMagazineAmmo, bReserveOverride, InReserveAmmo, bClamp);
}

void UIDASC_Character::GetFirearmAmmoBySlotIndex(int32 InIndex, int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo)
{
	const FInventoryItem& FirearmItem = GetItemBySlotIndex(InIndex);
	check(!FirearmItem.ItemName.IsNone());

	const FFirearmData* FirearmData = GetItemCacheBySlotIndex(InIndex).FirearmData;
	check(FirearmData);

	OutMagazineAmmo = FirearmItem.ExtraData[0];
	OutMaxMagazineAmmo = FirearmData->MaxMagazineAmmo;
	OutReserveAmmo = FirearmItem.ExtraData[1];
	OutMaxReserveAmmo = FirearmData->MaxReserveAmmo;
}

void UIDASC_Character::GetFirearmAmmoBySlotType(ESlotType InType, int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo)
{
	int32 SlotIndex = InType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InType);
	GetFirearmAmmoBySlotIndex(SlotIndex, OutMagazineAmmo, OutMaxMagazineAmmo, OutReserveAmmo, OutMaxReserveAmmo);
}

void UIDASC_Character::SetFirearmAmmoBySlotIndex(int32 InIndex, const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp)
{
	FInventoryItem& FirearmItem = InventoryData.SlotArray[InIndex].Item;

	int32& MagazineAmmo = FirearmItem.ExtraData[0];
	int32& ReserveAmmo = FirearmItem.ExtraData[1];

	const FFirearmData* FirearmData = GetItemCacheBySlotIndex(InIndex).FirearmData;
	check(FirearmData);

	MagazineAmmo = bMagazineOverride ? InMagazineAmmo : MagazineAmmo + InMagazineAmmo;

	const int32& MaxReserveAmmoAdjusted = FirearmData->MaxReserveAmmo + (FirearmData->MaxMagazineAmmo - MagazineAmmo);
	ReserveAmmo = bReserveOverride ? InReserveAmmo : ReserveAmmo + InReserveAmmo;

	if (bClamp)
	{
		MagazineAmmo = FMath::Clamp(MagazineAmmo, 0, FirearmData->MaxMagazineAmmo);
		ReserveAmmo = FMath::Clamp(ReserveAmmo, 0, MaxReserveAmmoAdjusted);
	}
	TryUpdateInventoryWidget(InIndex);
}

void UIDASC_Character::SetFirearmAmmoBySlotType(ESlotType InType, const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp)
{
	int32 SlotIndex = InType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InType);
	SetFirearmAmmoBySlotIndex(SlotIndex, bMagazineOverride, InMagazineAmmo, bReserveOverride, InReserveAmmo, bClamp);
}

float UIDASC_Character::GetCurrentFirearmSpread(const bool bWithLastTimeShootAdditive) const
{
	return UGameplayFunctionLibrary::GetCharacterFirearmSpread(this, OwnerCharacter->GetCharacterMovement(), GetRelevantFirearmData(), bWithLastTimeShootAdditive);
}

void UIDASC_Character::OnShoot()
{
	Super::OnShoot();

	const FFirearmData& RelevantFirearmData = GetRelevantFirearmData();
	float RecoilScale = RelevantFirearmData.RecoilScale;

	if (HasMatchingGameplayTag(FIDGameplayTags::Get().State_Aiming))
	{
		RecoilScale *= 0.5f;
	}
	FRotator RecoilRotation = FRotator(2.0f, 1.0f, 0.0f) * RecoilScale;
	UGameplayFunctionLibrary::AddControllerViewRotation(OwnerController, RecoilRotation);
}

bool UIDASC_Character::HasFullFirearmAmmo(const TSet<ESlotType>& InSlotTypeFilterSet, const TSet<int32>& InSlotIndexFilterSet)
{
	const bool bNoFilters = InSlotIndexFilterSet.Num() == 0 && InSlotTypeFilterSet.Num() == 0;

	for (int32 SampleSlotIndex = 0; SampleSlotIndex < InventoryData.SlotArray.Num(); ++SampleSlotIndex)
	{
		if (GetItemCacheBySlotIndex(SampleSlotIndex).FirearmData == nullptr)
		{
			continue;
		}
		if (bNoFilters
			|| InSlotIndexFilterSet.Contains(SampleSlotIndex)
			|| (SampleSlotIndex < 255 ? InSlotTypeFilterSet.Contains(static_cast<ESlotType>(SampleSlotIndex)) : false)
			|| (SampleSlotIndex == InventoryData.ActiveSlotIndex && InSlotTypeFilterSet.Contains(ESlotType::Active)))
		{
			int32 MagazineAmmo;
			int32 MaxMagazineAmmo;
			int32 ReserveAmmo;
			int32 MaxReserveAmmo;

			GetFirearmAmmoBySlotIndex(SampleSlotIndex, MagazineAmmo, MaxMagazineAmmo, ReserveAmmo, MaxReserveAmmo);
			
			if (MagazineAmmo < MaxMagazineAmmo || ReserveAmmo < MaxReserveAmmo)
			{
				return false;
			}
		}
	}
	return true;
}

void UIDASC_Character::RefillFirearmAmmo(const TSet<ESlotType>& InSlotTypeFilterSet, const TSet<int32>& InSlotIndexFilterSet, const float InReservePercentage)
{
	const bool bNoFilters = InSlotIndexFilterSet.Num() == 0 && InSlotTypeFilterSet.Num() == 0;

	for (int32 SampleSlotIndex = 0; SampleSlotIndex < InventoryData.SlotArray.Num(); ++SampleSlotIndex)
	{
		if (GetItemCacheBySlotIndex(SampleSlotIndex).FirearmData == nullptr)
		{
			continue;
		}
		if (bNoFilters
			|| InSlotIndexFilterSet.Contains(SampleSlotIndex)
			|| (SampleSlotIndex < 255 ? InSlotTypeFilterSet.Contains(static_cast<ESlotType>(SampleSlotIndex)) : false)
			|| (SampleSlotIndex == InventoryData.ActiveSlotIndex && InSlotTypeFilterSet.Contains(ESlotType::Active)))
		{
			int32 MagazineAmmo;
			int32 MaxMagazineAmmo;
			int32 ReserveAmmo;
			int32 MaxReserveAmmo;

			GetFirearmAmmoBySlotIndex(SampleSlotIndex, MagazineAmmo, MaxMagazineAmmo, ReserveAmmo, MaxReserveAmmo);
			SetFirearmAmmoBySlotIndex(SampleSlotIndex, true, MaxMagazineAmmo, false, MaxReserveAmmo * InReservePercentage);
		}
	}
}
//~ End Firearm
	
//~ Begin Tracers
FVector UIDASC_Character::GetTracerShootMuzzleFlashLocation() const
{
	USkeletalMeshComponent* ActiveItemMesh = OwnerCharacter->IsLocallyViewedFirstPerson() ? GetFirstPersonActiveItemMesh() : GetThirdPersonActiveItemMesh();
	check(ActiveItemMesh);

	FVector MuzzleFlashLocation = ActiveItemMesh->GetSocketLocation(TEXT("MuzzleFlash"));
	return MuzzleFlashLocation;
}
//~ End Tracers

//~ Begin Flashlight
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

void UIDASC_Character::UpdateFlashlightAttachment()
{
	USpotLightComponent* FlashlightComponent = OwnerCharacter->GetFlashlightComponent();
	check(FlashlightComponent);

	USceneComponent* AttachmentComponent = nullptr;

	const FItemData* ActiveItemData = GetItemCacheBySlotIndex(InventoryData.ActiveSlotIndex).ItemData;

	if (ActiveItemData && ActiveItemData->bAttachFlashlight)
	{
		AttachmentComponent = OwnerCharacter->IsLocallyViewedFirstPerson() ? GetFirstPersonActiveItemMesh() : GetThirdPersonActiveItemMesh();
		OwnerCharacter->SetFlashlightRotateToView(false);
	}
	else
	{
		AttachmentComponent = OwnerCharacter->GetThirdPersonMesh();
		OwnerCharacter->SetFlashlightRotateToView(true);
	}
	check(AttachmentComponent);
	FlashlightComponent->AttachToComponent(AttachmentComponent, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("FlashlightAttachment"));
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
	if (LadderAbilityHandle.IsValid())
	{
		return TryActivateAbility(LadderAbilityHandle);
	}
	else
	{
		return false;
	}
}

bool UIDASC_Character::TryCancelLadderAbility()
{
	if (LadderAbilityHandle.IsValid())
	{
		CancelAbilityHandle(LadderAbilityHandle);

		return true;
	}
	else
	{
		return false;
	}
}
//~ End Ladder

//~ Begin Movement
bool UIDASC_Character::CanCling(float InCharacterToClingedClawsHeight, float InMaxDistanceToBringOnPlace, FAheadObstacleData& OutAheadObstacleData)
{
	if (GetAheadObstacleData(InCharacterToClingedClawsHeight, OutAheadObstacleData))
	{
		if (!OwnerCharacter->GetWorld()->LineTraceTestByChannel(OwnerCharacter->GetActorLocation(), OutAheadObstacleData.OutClingedCharacterLocation, ECC_OnlyCharacterIgnore))
		{
			if (OutAheadObstacleData.OutClingedCharacterToGroundDistance > OwnerCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight())
			{
				return (OwnerCharacter->GetActorLocation() - OutAheadObstacleData.OutClingedCharacterLocation).SizeSquared() < InMaxDistanceToBringOnPlace * InMaxDistanceToBringOnPlace;
			}
		}
	}
	return false;
}

bool UIDASC_Character::CanClimb(float InCharacterToClingedClawsHeight, float InMaxDistanceToBringOnPlace, bool& bNeedCrouchAfterCling, FAheadObstacleData& OutAheadObstacleData)
{
	bool bCanCling = CanCling(InCharacterToClingedClawsHeight, InMaxDistanceToBringOnPlace, OutAheadObstacleData);

	if (!OutAheadObstacleData.bObstacleFound)
	{
		return false;
	}
	if (bCanCling && !OwnerCharacter->IsClinging())
	{
		return false;
	}
	float CapsuleHalfHeight = OwnerCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	bool bCanClimb = CapsuleHalfHeight <= OutAheadObstacleData.OutClearanceAboveObstacle && !OutAheadObstacleData.bHasCloseWallOnFoundLedge;

	if (!bCanCling)
	{
		float OwnerToClingedClaws = OutAheadObstacleData.OutClingedClawsLocation.Z - OwnerCharacter->GetActorLocation().Z;

		if (OwnerToClingedClaws >= 0)
		{
			bCanClimb |= OwnerToClingedClaws < InCharacterToClingedClawsHeight;
		}
		else
		{
			bCanClimb |= (OutAheadObstacleData.OutStandOnCharacterLocation - OwnerCharacter->GetActorLocation()).SizeSquared() < InMaxDistanceToBringOnPlace * InMaxDistanceToBringOnPlace;
		}
	}
	return bCanClimb;
}

//bool UIDASC_Character::CanClimbOver(float InCharacterToClingedClawsHeight, FAheadObstacleData& OutAheadObstacleData)
//{
//	bool bNeedCrouchAfterClimb;
//
//	if (CanClimb(InCharacterToClingedClawsHeight, bNeedCrouchAfterClimb, OutAheadObstacleData))
//	{
//		return OutAheadObstacleData.bLedgeLengthLessCapsuleRadius;
//	}
//	return false;
//}

bool UIDASC_Character::GetAheadObstacleData(float InCharacterToClingedClawsHeight, FAheadObstacleData& OutAheadObstacleData)
{
	UCapsuleComponent* CapsuleComponent = OwnerCharacter->GetCapsuleComponent();

	float CapsuleRadius = CapsuleComponent->GetScaledCapsuleRadius();
	float CapsuleHalfHeight = CapsuleComponent->GetScaledCapsuleHalfHeight();

	UCharacterMovementComponent* BaseCMC = OwnerCharacter->GetCharacterMovement();

	FVector ViewLocation = OwnerCharacter->GetViewLocation();
	FVector ViewDirection2D = CapsuleComponent->GetForwardVector();

	UWorld* World = OwnerCharacter->GetWorld();

	TArray<AActor*> ArrayWithCharacter;
	ArrayWithCharacter.Add(OwnerCharacter);

	TArray<AActor*> IgnoreObstacleArray;

	FHitResult FirstHitResult;
	FHitResult HitResult;

	FVector Start = OwnerCharacter->GetActorLocation();
	Start.Z += ((InCharacterToClingedClawsHeight - CapsuleHalfHeight) / 2) + 20.0f;

	FVector End = ViewDirection2D * (BaseCMC->Velocity.Size() * 0.5f + 20.0f) + Start;

#if WITH_EDITORONLY_DATA
	EDrawDebugTrace::Type DrawDebugTrace = bDrawClingDebug ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None;
#else
	EDrawDebugTrace::Type DrawDebugTrace = EDrawDebugTrace::None;
#endif // WITH_EDITORONLY_DATA
	if (UKismetSystemLibrary::CapsuleTraceSingle(World, Start, End, CapsuleRadius, (InCharacterToClingedClawsHeight + CapsuleHalfHeight + 60.0f) / 2, TraceTypeQuery_OnlyCharacterIgnore, false, ArrayWithCharacter, DrawDebugTrace, HitResult, true))
	{
		OutAheadObstacleData.bObstacleFound = true;

		FirstHitResult = HitResult;
		IgnoreObstacleArray.Add(FirstHitResult.GetActor());
		OutAheadObstacleData.OutDirectionToObstacle = -FirstHitResult.ImpactNormal;

		Start = FirstHitResult.ImpactNormal * -5.0f + FirstHitResult.ImpactPoint;
		End = Start + FVector(0.0f, 0.0f, 3000.0f);

		AnotherOne:

		if (UKismetSystemLibrary::LineTraceSingle(World, Start, End, TraceTypeQuery_OnlyCharacterIgnore, false, IgnoreObstacleArray, EDrawDebugTrace::None, HitResult, true))
		{
			if (World->LineTraceTestByChannel(HitResult.ImpactPoint, HitResult.ImpactPoint + FVector(0.0f, 0.0f, -10.0f), ECC_OnlyCharacterIgnore))
			{
				IgnoreObstacleArray.Add(HitResult.GetActor());
				goto AnotherOne;
			}
			else
			{
				End = Start;
				Start = HitResult.ImpactPoint;
			}
		}
		else
		{
			End = Start;
			Start += FVector(0.0f, 0.0f, 3000.0f);
		}
		if (World->LineTraceSingleByChannel(HitResult, Start, End, ECC_OnlyCharacterIgnore))
		{
			OutAheadObstacleData.OutClingedClawsLocation = HitResult.ImpactPoint;
			OutAheadObstacleData.OutClingedCharacterLocation = FirstHitResult.ImpactNormal * CapsuleRadius + FirstHitResult.ImpactPoint;
			OutAheadObstacleData.OutClingedCharacterLocation.Z = OutAheadObstacleData.OutClingedClawsLocation.Z - InCharacterToClingedClawsHeight;
			OutAheadObstacleData.OutClearanceAboveObstacle = Start.Z - OutAheadObstacleData.OutClingedClawsLocation.Z;
		}
		Start = OutAheadObstacleData.OutClingedClawsLocation + FVector(0.0f, 0.0f, 20.0f);
		End = FirstHitResult.ImpactNormal * -CapsuleRadius + Start;

		OutAheadObstacleData.bHasCloseWallOnFoundLedge = World->LineTraceTestByChannel(Start, End, ECC_OnlyCharacterIgnore);
		OutAheadObstacleData.OutStandOnCharacterLocation = FirstHitResult.ImpactNormal * -CapsuleRadius + OutAheadObstacleData.OutClingedClawsLocation + FVector(0.0f, 0.0f, CapsuleHalfHeight);

		Start = End;
		End = Start + FVector(0.0f, 0.0f, -40.0f);

		OutAheadObstacleData.bLedgeDepthLessCapsuleRadius = OutAheadObstacleData.bHasCloseWallOnFoundLedge ? true : !World->LineTraceTestByChannel(Start, End, ECC_OnlyCharacterIgnore);

		Start = OutAheadObstacleData.OutClingedCharacterLocation;
		Start.Z = OutAheadObstacleData.OutClingedClawsLocation.Z;
		End = Start + FVector(0.0f, 0.0f, -3000.f);

		if (World->LineTraceSingleByChannel(HitResult, Start, End, ECC_OnlyCharacterIgnore))
		{
			OutAheadObstacleData.OutClingedCharacterToGroundDistance = OutAheadObstacleData.OutClingedCharacterLocation.Z - HitResult.ImpactPoint.Z;
		}
		else
		{
			OutAheadObstacleData.OutClingedCharacterToGroundDistance = 10e6;
		}
#if WITH_EDITORONLY_DATA
		if (bDrawClingDebug)
		{
			DrawDebugBox(World, OutAheadObstacleData.OutClingedCharacterLocation, FVector(CapsuleRadius, CapsuleRadius, CapsuleHalfHeight), FirstHitResult.ImpactNormal.ToOrientationQuat(), FColor(255, 0, 234), false, 10.0f, 0, 15.0f);
			DrawDebugBox(World, OutAheadObstacleData.OutClingedClawsLocation, FVector(3.0f, 40.0f, 3.0f), FirstHitResult.ImpactNormal.ToOrientationQuat(), FColor::Yellow, false, 10.0f, 0, 15.0f);
			DrawDebugBox(World, OutAheadObstacleData.OutStandOnCharacterLocation, FVector(CapsuleRadius, CapsuleRadius, CapsuleHalfHeight), FirstHitResult.ImpactNormal.ToOrientationQuat(), FColor::Green, false, 10.0f, 0, 15.0f);
		}
#endif // WITH_EDITORONLY_DATA
		return true;
	}
	else
	{
		OutAheadObstacleData.bObstacleFound = false;
		return false;
	}
}
//~ End Movement
