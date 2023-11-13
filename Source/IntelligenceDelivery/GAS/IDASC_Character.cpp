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
#include "Framework/IDPlayerState.h"
#include "Framework/IDPlayerController.h"

#include "Widgets/IDWidgetSubsystem.h"

UIDASC_Character::UIDASC_Character()
{
	AttributeSetClass = UIDAttributeSet_Character::StaticClass();

	MaxRelevantItemNum = 5;

	bInventoryBased = false;
	bDelayedInventoryInitialize = false;
	InventoryType = EInventoryType::Array;
	InventorySlotNum = 1;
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

	//UpdateInventoryCacheAndItemMeshData();
	//InitializeScopeSceneCaptureComponent();
}

void UIDASC_Character::DestroyActiveState() // UAbilitySystemComponent
{
	Super::DestroyActiveState();


}

void UIDASC_Character::InitializeComponent() // UActorComponent
{
	Super::InitializeComponent();

	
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
	
	if (IsOwnerActorAuthoritative())
	{
		const FGameStateClassData& GameStateClassData = IDGameState->GetClassData();
		SetInputAbilities(EIDAbilityInputID::Interact, { GameStateClassData.InteractAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Walk, { GameStateClassData.WalkAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Sprint, { GameStateClassData.SprintAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Jump, { GameStateClassData.JumpAbilityClass, GameStateClassData.ClingAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Crouch, { GameStateClassData.CrouchAbilityClass });
		SetInputAbilities(EIDAbilityInputID::Drop, { GameStateClassData.DropAbilityClass });
		Server_FlashlightAbilityHandle = AddInputAbility(EIDAbilityInputID::Flashlight, GameStateClassData.FlashlightAbilityClass);
		Server_LadderAbilityHandle = GiveAbility(BuildAbilitySpecFromClass(GameStateClassData.LadderAbilityClass));

		if (IsInventoryBased() && !IsDelayedInventoryInitialize())
		{
			InitializeInventoryDataFromItemNameArray(InitialItemArray);
		}
	}
	UpdateInventoryCacheAndItemMeshData();

	if (OwnerCharacter->GetFlashlightComponent())
	{
		UpdateFlashlightAttachment();
	}
	InitializeScopeSceneCaptureComponent();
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
		if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
		{
			IDWidgetSubsystem->OnCharacterRelevantItemArrayChanged.Broadcast(OwnerCharacter);
		}
		return;
	}
	check(InventoryData.SlotArray.IsValidIndex(InventoryData.ActiveSlotIndex));
	const FName& ActiveItemName = InventoryData.SlotArray[InventoryData.ActiveSlotIndex].Item.ItemName;

	if (!ActiveItemName.IsNone())
	{
		RelevantItemArray.Add(ActiveItemName);

		if (MaxRelevantItemNum == 1)
		{
			if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
			{
				IDWidgetSubsystem->OnCharacterRelevantItemArrayChanged.Broadcast(OwnerCharacter);
			}
			return;
		}
	}
	if (InventoryType == EInventoryType::Array || InventoryType == EInventoryType::UniqueSlots)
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
	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnCharacterRelevantItemArrayChanged.Broadcast(OwnerCharacter);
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
		CancelAbilities(&FIDGameplayTags::Ability_CancelBy_Incapped.GetTag().GetSingleTagContainer());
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
	const FFirearmData& FirearmData = GetRelevantFirearmData();

	if (HasMatchingGameplayTag(FIDGameplayTags::State_Aiming))
	{
		UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(OwnerCharacter, true, FirearmData.AimToggleTime, true, true);
		UAnimationFunctionLibrary::ToggleCharacterEnableIdleAnimation(OwnerCharacter, !FirearmData.bUseScopeMaterial, true, false);
	}
	else
	{
		UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(OwnerCharacter, false, FirearmData.AimToggleTime, true, true);
		UAnimationFunctionLibrary::ToggleCharacterEnableIdleAnimation(OwnerCharacter, true, true, false);
	}
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OwnerCharacter))
	{
		PlayerCharacter->UpdateViewingPlayerAimingState();
	}
}

void UIDASC_Character::UpdateLocalBlockingState()
{
	const FMeleeData& MeleeData = GetRelevantMeleeData();

	if (HasMatchingGameplayTag(FIDGameplayTags::State_Blocking))
	{
		UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(OwnerCharacter, true, MeleeData.BlockData.EnterPoseDelay, true, true);
	}
	else
	{
		UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(OwnerCharacter, false, MeleeData.BlockData.LeavePoseDelay, true, true);
	}
}

void UIDASC_Character::UpdateLocalInvisibleState() // UIDASC_Base
{
	Super::UpdateLocalInvisibleState();

	if (HasMatchingGameplayTag(FIDGameplayTags::State_Invisible))
	{
		
	}
	else
	{
		
	}
}
//~ End Tags

//~ Begin Damage
void UIDASC_Character::ApplyDamageMultipliers(float& InOutDamage, const FReceiveDamageData& InData) // UIDASC_Base
{
	Super::ApplyDamageMultipliers(InOutDamage, InData);
	InOutDamage *= OwnerCharacter->BP_GetTakenDamageMultiplier(InOutDamage, InData);
}

void UIDASC_Character::PostTakeDamage(float InDamage, const FReceiveDamageData& InData) // UIDASC_Base
{
	IDGameState->OnCharacterTookDamage(OwnerCharacter, Cast<AIDCharacter_Base>(InData.Source), InDamage);
}

void UIDASC_Character::PostBlockDamage(float InDamage, const FReceiveDamageData& InData) // UIDASC_Base
{
	IDGameState->OnCharacterBlockedDamage(OwnerCharacter, Cast<AIDCharacter_Base>(InData.Source), InDamage);
}

void UIDASC_Character::PostEvadeDamage(float InDamage, const FReceiveDamageData& InData) // UIDASC_Base
{
	IDGameState->OnCharacterEvadedDamage(OwnerCharacter, Cast<AIDCharacter_Base>(InData.Source), InDamage);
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
		//UpdateInventoryCacheAndItemMeshData();
	}
}
//~ End ViewTarget

//~ Begin Invetory | Common
void UIDASC_Character::InitializeInventoryDataFromItemNameArray(const TArray<FName>& InArray)
{
	check(IsOwnerActorAuthoritative());

	TArray<FInventoryItem> ItemArray;
	for (const FName& SampleItemName : InArray)
	{
		ItemArray.Add(FInventoryItem(SampleItemName, UGameplayFunctionLibrary::GetExtraDataForItem(this, SampleItemName)));
	}
	InitializeInventoryDataFromItemArray(ItemArray);
}

void UIDASC_Character::InitializeInventoryDataFromItemArray(const TArray<FInventoryItem>& InArray)
{
	check(IsOwnerActorAuthoritative());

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

	for (int32 SampleIndex = 0; SampleIndex < InArray.Num(); ++SampleIndex)
	{
		if (!InventoryData.SlotArray.IsValidIndex(SampleIndex))
		{
			break;
		}
		SetInventoryItemBySlotIndex_Direct(SampleIndex, InArray[SampleIndex]);
	}
	UpdateInventoryCacheAndItemMeshData();

	if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
	{
		IDGameMode->K2_PostCharacterInitializeInventory(OwnerCharacter);
	}
}

void UIDASC_Character::GetItemArray(TArray<FInventoryItem>& OutArray) const
{
	OutArray.Empty(InventoryData.SlotArray.Num());
	for (const FInventorySlot& SampleSlot : InventoryData.SlotArray)
	{
		OutArray.Add(SampleSlot.Item);
	}
}

bool UIDASC_Character::HasItem(const FName& InItemName) const
{
	for (const FInventorySlot& SampleSlot : InventoryData.SlotArray)
	{
		if (SampleSlot.Item.ItemName == InItemName)
		{
			return true;
		}
	}
	return false;
}

int32 UIDASC_Character::GetItemCount(const FName& InItemName) const
{
	int32 OutItemCount = 0;

	for (const FInventorySlot& SampleSlot : InventoryData.SlotArray)
	{
		if (SampleSlot.Item.ItemName == InItemName)
		{
			++OutItemCount;
		}
	}
	return OutItemCount;
}

int32 UIDASC_Character::GetItemSlotIndex(const FName& InItemName) const
{
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		if (InventoryData.SlotArray[SampleIndex].Item.ItemName == InItemName)
		{
			return SampleIndex;
		}
	}
	return INDEX_NONE;
}

const FInventorySlot& UIDASC_Character::GetSlotDataBySlotIndex(int32 InIndex) const
{
	return InventoryData.SlotArray.IsValidIndex(InIndex) ? InventoryData.SlotArray[InIndex] : FInventorySlot::Empty;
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
		SetInventoryItemBySlotIndex_Direct(InSlotIndex, InNewItem);

		UpdateInventoryCacheAndItemMeshData();
	}
}

void UIDASC_Character::SetInventoryItemBySlotIndex_Direct(int32 InSlotIndex, const FInventoryItem& InNewItem)
{
	InventoryData.SlotArray[InSlotIndex].Item = InNewItem;
}

int32 UIDASC_Character::GetRelevantSlotIndexForItem(const FName& InItemName) const
{
	if (InventoryType == EInventoryType::UniqueSlots)
	{
		const UDataTable* ItemDataTable = IDGameState->GetItemDataTable();
		check(ItemDataTable);

		const FItemData* NewItemData = ItemDataTable->FindRow<FItemData>(InItemName, FString());
		checkf(NewItemData, TEXT("UIDASC_Character::CanPickUpItem() Checking invalid item! (%s)"), *InItemName.ToString());

		ESlotType SlotType = NewItemData->SlotType;
		return static_cast<int32>(SlotType);
	}
	else
	{
		checkf(false, TEXT("UIDASC_Character::CanPickUpItem() Only EInventoryType::UniqueSlots is supported for now!"));
		return INDEX_NONE;
	}
}

bool UIDASC_Character::CanPickUpItem(const FInventoryItem& InNewItem, int32 InTargetSlotIndex, const bool bInFalseIfOccupied) const
{
	if (InTargetSlotIndex == INDEX_NONE)
	{
		InTargetSlotIndex = GetRelevantSlotIndexForItem(InNewItem.ItemName);
	}
	const FInventoryItem& CurrentItem = GetItemBySlotIndex(InTargetSlotIndex);
	return bInFalseIfOccupied ? CurrentItem.ItemName.IsNone() : CurrentItem.ItemName != InNewItem.ItemName;
}

bool UIDASC_Character::TryGiveItem(const FInventoryItem& InNewItem, int32 InTargetSlotIndex, const bool bInReplaceOccupied, const bool bInSwitchToItem)
{
	const UDataTable* ItemDataTable = IDGameState->GetItemDataTable();
	check(ItemDataTable);

	const FItemData* NewItemData = ItemDataTable->FindRow<FItemData>(InNewItem.ItemName, FString());
	if (!NewItemData)
	{
		UE_LOG(LogGameplay, Error, TEXT("%s UIDASC_Character::TryGiveItem() invalid item name"), *GetName());
		return false;
	}
	if (!CanPickUpItem(InNewItem, InTargetSlotIndex, !bInReplaceOccupied))
	{
		return false;
	}
	if (IsOwnerActorAuthoritative())
	{
		if (InTargetSlotIndex == INDEX_NONE)
		{
			InTargetSlotIndex = GetRelevantSlotIndexForItem(InNewItem.ItemName);
		}
		check(InTargetSlotIndex != INDEX_NONE);

		TryDropItemBySlotIndex(InTargetSlotIndex);
		SetInventoryItemBySlotIndex(InTargetSlotIndex, InNewItem);

		// If updated slot index is not active slot index, switch to it
		if (bInSwitchToItem && InTargetSlotIndex != InventoryData.ActiveSlotIndex)
		{
			HandleEquipItem(InTargetSlotIndex);
		}
		OwnerCharacter->K2_OnPickUpItem(InNewItem);
	}
	else
	{
		Server_TryGiveItem(InNewItem, InTargetSlotIndex);
	}
	return true;
}

void UIDASC_Character::Server_TryGiveItem_Implementation(const FInventoryItem& InNewItem, int32 InTargetSlotIndex)
{
	TryGiveItem(InNewItem, InTargetSlotIndex);
}

bool UIDASC_Character::TryDropItemBySlotType(ESlotType InSlotType, float InInstigatorDropImpulseMul)
{
	check(IsOwnerActorAuthoritative());

	int32 SampleIndex = InSlotType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InSlotType);
	check(InventoryData.SlotArray.IsValidIndex(SampleIndex));

	return TryDropItemBySlotIndex(SampleIndex, InInstigatorDropImpulseMul);
}

void UIDASC_Character::Server_TryDropItemBySlotType_Implementation(ESlotType InSlotType, float InInstigatorDropImpulseMul)
{
	TryDropItemBySlotType(InSlotType, InInstigatorDropImpulseMul);
}

bool UIDASC_Character::TryDropItemBySlotIndex(int32 InSlotIndex, float InInstigatorDropImpulseMul)
{
	check(IsOwnerActorAuthoritative());

	const FInventoryItem& ItemToDrop = GetItemBySlotIndex(InSlotIndex);
	if (ItemToDrop.ItemName.IsNone() || IsInventoryDisabled())
	{
		return false;
	}
	USkeletalMeshComponent* ActiveItemMesh = OwnerCharacter->IsPlayerCharacter() ? GetFirstPersonActiveItemMesh() : GetThirdPersonActiveItemMesh();
	check(ActiveItemMesh);
	FTransform ItemTransform = ActiveItemMesh->GetSocketTransform(FName(TEXT("ItemTransform")));
	OnDropItemDelegate.Broadcast(ItemToDrop, ItemTransform, InInstigatorDropImpulseMul);

	SetInventoryItemBySlotIndex(InSlotIndex, FInventoryItem::None);
	return true;
}

void UIDASC_Character::Server_TryDropItemBySlotIndex_Implementation(int32 InSlotIndex, float InInstigatorDropImpulseMul)
{
	TryDropItemBySlotIndex(InSlotIndex, InInstigatorDropImpulseMul);
}

int32 UIDASC_Character::RemoveItems(const FName& InItemName, int32 InCount, const bool bDrop)
{
	int32 OutRemovedCount = 0;
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		if (InCount == 0)
		{
			break;
		}
		if (InItemName.IsNone() || InventoryData.SlotArray[SampleIndex].Item.ItemName == InItemName)
		{
			if (bDrop && !TryDropItemBySlotIndex(SampleIndex))
			{
				continue; // Couldn't drop item
			}
			else
			{
				SetInventoryItemBySlotIndex(SampleIndex, FInventoryItem::None);
			}
			if (InCount > 0)
			{
				--InCount;
			}
			++OutRemovedCount;
		}
	}
	return OutRemovedCount;
}

void UIDASC_Character::OnRep_InventoryData()
{
	UpdateInventoryCacheAndItemMeshData();
}
//~ End Inventory | Common

//~ Begin Inventory | Meshes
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
//~ End Inventory | Meshes

//~ Begin Inventory | Ammo
bool UIDASC_Character::CheckIsItemDepletedBySlotIndex(int32 InIndex) const
{
	const FInventoryItem& SampleItem = GetItemBySlotIndex(InIndex);
	
	if (!SampleItem.ItemName.IsNone())
	{
		if (SampleItem.ExtraData.Num() > 1)
		{
			ensure(SampleItem.ExtraData[0] >= 0 && SampleItem.ExtraData[1] >= 0);
			return SampleItem.ExtraData[0] == 0 && SampleItem.ExtraData[1] == 0;  // Current or reserve ammo by convention
		}
		else if (SampleItem.ExtraData.Num() > 0)
		{
			ensure(SampleItem.ExtraData[0] >= 0);
			return SampleItem.ExtraData[0] == 0; // Current ammo by convention
		}
		else
		{
			return false;
		}
	}
	return true;
}

bool UIDASC_Character::CheckIsItemDepletedBySlotType(ESlotType InType) const
{
	int32 SlotIndex = InType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InType);
	return CheckIsItemDepletedBySlotIndex(SlotIndex);
}

void UIDASC_Character::GetFirearmAmmoBySlotIndex(int32 InIndex, int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) const
{
	if (const FFirearmData* FirearmData = GetItemCacheBySlotIndex(InIndex).FirearmData)
	{
		const FInventoryItem& FirearmItem = GetItemBySlotIndex(InIndex);
		check(!FirearmItem.ItemName.IsNone());

		OutMagazineAmmo = FirearmItem.ExtraData[0];
		OutMaxMagazineAmmo = FirearmData->MaxMagazineAmmo;
		OutReserveAmmo = FirearmItem.ExtraData[1];
		OutMaxReserveAmmo = FirearmData->MaxReserveAmmo;
	}
}

void UIDASC_Character::GetFirearmAmmoBySlotType(ESlotType InType, int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) const
{
	int32 SlotIndex = InType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InType);
	GetFirearmAmmoBySlotIndex(SlotIndex, OutMagazineAmmo, OutMaxMagazineAmmo, OutReserveAmmo, OutMaxReserveAmmo);
}

void UIDASC_Character::SetFirearmAmmoBySlotIndex(int32 InIndex, const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp)
{
	if (const FFirearmData* FirearmData = GetItemCacheBySlotIndex(InIndex).FirearmData)
	{
		FInventoryItem& FirearmItem = InventoryData.SlotArray[InIndex].Item;
		check(!FirearmItem.ItemName.IsNone());

		int32& MagazineAmmo = FirearmItem.ExtraData[0];
		int32& ReserveAmmo = FirearmItem.ExtraData[1];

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
}

void UIDASC_Character::SetFirearmAmmoBySlotType(ESlotType InType, const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp)
{
	int32 SlotIndex = InType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InType);
	SetFirearmAmmoBySlotIndex(SlotIndex, bMagazineOverride, InMagazineAmmo, bReserveOverride, InReserveAmmo, bClamp);
}

void UIDASC_Character::GetConsumableCharges(ESlotType InSlotType, int32& OutCharges, int32& OutMaxCharges) const
{
	if (const FConsumableData* ConsumableData = GetItemCacheBySlotType(InSlotType).ConsumableData)
	{
		const FInventoryItem& ConsumableItem = GetItemBySlotType(InSlotType);
		check(!ConsumableItem.ItemName.IsNone());

		OutCharges = ConsumableItem.ExtraData[0];
		OutMaxCharges = ConsumableData->MaxCharges;
	}
}

void UIDASC_Character::SetConsumableCharges(ESlotType InSlotType, const bool bOverride, int32 InCharges)
{
	int32 TargetSlotIndex = InSlotType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InSlotType);

	if (const FConsumableData* ConsumableData = GetItemCacheBySlotType(InSlotType).ConsumableData)
	{
		FInventoryItem& ConsumableItem = InventoryData.SlotArray[TargetSlotIndex].Item;
		check(!ConsumableItem.ItemName.IsNone());

		int32& Charges = ConsumableItem.ExtraData[0];
		Charges = FMath::Clamp(bOverride ? InCharges : Charges + InCharges, 0, ConsumableData->MaxCharges);

		TryUpdateInventoryWidget(TargetSlotIndex);
	}
}

void UIDASC_Character::GetPlaceableCharges(ESlotType InSlotType, int32& OutCharges, int32& OutMaxCharges) const
{
	if (const FPlaceableData* PlaceableData = GetItemCacheBySlotType(InSlotType).PlaceableData)
	{
		const FInventoryItem& PlaceableItem = GetItemBySlotType(InSlotType);
		check(!PlaceableItem.ItemName.IsNone());

		OutCharges = PlaceableItem.ExtraData[0];
		OutMaxCharges = PlaceableData->PlaceMaxCharges;
	}
}

void UIDASC_Character::SetPlaceableCharges(ESlotType InSlotType, const bool bOverride, int32 InCharges)
{
	int32 TargetSlotIndex = InSlotType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InSlotType);

	if (const FPlaceableData* PlaceableData = GetItemCacheBySlotType(InSlotType).PlaceableData)
	{
		FInventoryItem& PlaceableItem = InventoryData.SlotArray[TargetSlotIndex].Item;
		check(!PlaceableItem.ItemName.IsNone());

		int32& Charges = PlaceableItem.ExtraData[0];
		Charges = FMath::Clamp(bOverride ? InCharges : Charges + InCharges, 0, PlaceableData->PlaceMaxCharges);

		TryUpdateInventoryWidget(TargetSlotIndex);
	}
}
//~ End Inventory | Ammo

//~ Begin Inventory | Quality
float UIDASC_Character::GetBestItemQualityByType(EItemType InItemType) const
{
	float OutQuality = 0.0f;

	for (const FInventorySlot& SampleSlot : InventoryData.SlotArray)
	{
		if (const FItemData* SampleItemData = SampleSlot.ItemCache.ItemData)
		{
			if (SampleItemData->ItemType == InItemType)
			{
				OutQuality = FMath::Max(OutQuality, IDGameState->K2_GetItemQualityOverrideFor(OwnerPawn, SampleSlot.Item.ItemName, SampleItemData->DefaultItemQuality));
			}
		}
	}
	return OutQuality;
}

float UIDASC_Character::GetItemQualityInSlot(ESlotType InSlotType) const
{
	const FItemCache& ItemCache = GetItemCacheBySlotType(InSlotType);
	return ItemCache.ItemData ? IDGameState->K2_GetItemQualityOverrideFor(OwnerPawn, ItemCache.ItemName, ItemCache.ItemData->DefaultItemQuality) : 0.0f;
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

		if (SampleItemName != SampleSlot.Item.ItemName || InventoryData.ActiveSlotItemName != SampleItemName)
		{
			UpdateItemCacheByIndex(SampleIndex);

			if (SampleIndex == InventoryData.ActiveSlotIndex)
			{
				if (InventoryData.FirstPersonActiveItemMesh == nullptr && OwnerCharacter->IsPlayerCharacter())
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
			if (SampleSlot.InactiveItemMesh == nullptr)
			{
				CreateIncativeItemMeshComponent(SampleSlot.InactiveItemMesh);
				check(SampleSlot.InactiveItemMesh);
			}
			UpdateThirdPersonInactiveItemMesh(SampleIndex);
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
		const UDataTable* ItemDataTable = IDGameState->GetItemDataTable();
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

void UIDASC_Character::CreateThirdPersonActiveItemMeshComponent(TObjectPtr<USkeletalMeshComponent>& InMeshComponent)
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

void UIDASC_Character::UpdateFirstThirdPersonActiveItemMesh()
{
	const FInventorySlot& ActiveSlot = GetSlotDataBySlotType(ESlotType::Active);

	if (ActiveSlot.Item.ItemName.IsNone())
	{
		if (InventoryData.FirstPersonActiveItemMesh)
		{
			InventoryData.FirstPersonActiveItemMesh->SetSkeletalMeshAsset(nullptr);
		}
		InventoryData.ThirdPersonActiveItemMesh->SetSkeletalMeshAsset(nullptr);
	}
	else
	{
		const FItemData* ItemData = ActiveSlot.ItemCache.ItemData;
		check(ItemData);

		InventoryData.ThirdPersonActiveItemMesh->SetSkeletalMeshAsset(ItemData->SkeletalMesh);
		InventoryData.ThirdPersonActiveItemMesh->AttachToComponent(OwnerCharacter->GetThirdPersonMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("ActiveItemAttachment"));
		InventoryData.ThirdPersonActiveItemMesh->SetAnimClass(ItemAnimInstanceClass);

		if (InventoryData.FirstPersonActiveItemMesh)
		{
			InventoryData.FirstPersonActiveItemMesh->SetSkeletalMeshAsset(ItemData->SkeletalMesh);
			InventoryData.FirstPersonActiveItemMesh->AttachToComponent(OwnerCharacter->GetFirstPersonMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("ActiveItemAttachment"));
			InventoryData.FirstPersonActiveItemMesh->SetAnimClass(ItemAnimInstanceClass);
		}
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

bool UIDASC_Character::TrySwitchToItemByItemType(EItemType InItemType, const bool bSkipDepleted)
{
	for (int32 SampleIndex = 0; SampleIndex < InventoryData.SlotArray.Num(); ++SampleIndex)
	{
		if (const FItemData* SampleItemData = InventoryData.SlotArray[SampleIndex].ItemCache.ItemData)
		{
			if (SampleItemData->ItemType != InItemType)
			{
				continue;
			}
			if (bSkipDepleted && CheckIsItemDepletedBySlotIndex(SampleIndex))
			{
				continue;
			}
			if (SampleIndex == InventoryData.ActiveSlotIndex)
			{
				return true;
			}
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
		&& !HasMatchingGameplayTag(FIDGameplayTags::Effect_BlockActivation_Item);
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
		if (IsOwnerActorAuthoritative())
		{
			const UIDAttributeSet_Character* AttributeSet = GetAttributeSet<UIDAttributeSet_Character>();
			check(AttributeSet);

			float HolsterDuration = ActiveItemData->HolsterDuration / AttributeSet->GetItemSwitchSpeedMul();
			if (HolsterDuration > 0.0f)
			{
				// Skip playing montages for owner if owner is not server local player
				NetMulticast_PlayHolsterCharacterMontages(!OwnerCharacter->IsLocallyPlayerControlled());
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
			PlayHolsterCharacterMontages_Local();
		}
	}
	if (IsOwnerActorAuthoritative())
	{
		HandleEquipItem(InSlotIndex);
	}
	else
	{
		Server_HolsterAndSwitchActiveItem(InSlotIndex);
	}
	return true;
}

void UIDASC_Character::Server_HolsterAndSwitchActiveItem_Implementation(int32 InSlotIndex)
{
	HolsterActiveItemAndRequestSwitch(InSlotIndex);
}

void UIDASC_Character::HandleEquipItem(int32 InSlotIndex)
{
	check(IsOwnerActorAuthoritative());

	if (bInventoryDisabled)
	{
		return;
	}
	InventoryData.ActiveSlotIndex = InSlotIndex;

	UpdateInventoryCacheAndItemMeshData();
	OnEquipNewItem();
}

void UIDASC_Character::OnEquipNewItem()
{
	if (IsOwnerActorAuthoritative())
	{
		CancelAbilities(&FIDGameplayTags::Ability_Item.GetTag().GetSingleTagContainer());

		TryRemoveAbility(Server_UsePrimaryAbilityHandle);
		TryRemoveAbility(Server_UseSecondaryAbilityHandle);
		TryRemoveAbility(Server_ShoveAbilityHandle);
		TryRemoveAbility(Server_ReloadAbilityHandle);

		if (const FItemData* ActiveItemData = GetItemCacheBySlotIndex(InventoryData.ActiveSlotIndex).ItemData)
		{
			Server_UsePrimaryAbilityHandle = AddInputAbility(EIDAbilityInputID::UsePrimary, ActiveItemData->AbilityPrimary);
			Server_UseSecondaryAbilityHandle = AddInputAbility(EIDAbilityInputID::UseSecondary, ActiveItemData->AbilitySecondary);
			Server_ReloadAbilityHandle = AddInputAbility(EIDAbilityInputID::Reload, ActiveItemData->AbilityReload);
			Server_ShoveAbilityHandle = AddInputAbility(EIDAbilityInputID::Shove, ActiveItemData->AbilityShove);
		}
	}
	ApplyEquipEffectsAndPlayMontages();
	OnActiveItemChangedDelegate.Broadcast();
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
	const bool bStumbled = HasMatchingGameplayTag(FIDGameplayTags::State_Stumbled);
	const bool bCaptured = HasMatchingGameplayTag(FIDGameplayTags::State_Captured);

	Local_SetInventoryDisabled(bStumbled || bCaptured);
}

void UIDASC_Character::Local_SetInventoryDisabled(const bool bNewState)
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
			float HolsterDuration = ActiveItemData->HolsterDuration * 0.25f;
			UAnimationFunctionLibrary::ToggleCharacterHolsterStaticAnimationData(OwnerCharacter, true, HolsterDuration);

			if (HolsterDuration > 0.0f)
			{
				PlayCharacterMontages_Local(ActiveItemData->HolsterMontageData, HolsterDuration);
			}
			CancelAbilities(&FIDGameplayTags::Ability_Item.GetTag().GetSingleTagContainer());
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
			ApplyEquipEffectsAndPlayMontages(); // ToggleCharacterHolsterStaticAnimationData will be called here
		}
	}
}
//~ End Inventory | Disabled

//~ Begin Scope
void UIDASC_Character::UpdateScopeMaterialState()
{
	check(OwnerCharacter && ScopeSceneCaptureComponent);

	const FFirearmData* ActiveItemFirearmData = GetItemCacheBySlotType(ESlotType::Active).FirearmData;

	if (OwnerCharacter->IsLocallyViewed() && ActiveItemFirearmData && ActiveItemFirearmData->bUseScopeMaterial)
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
void UIDASC_Character::PlayFirearmShootMontages_Local() // UIDASC_Base
{
	const FFirearmData& RelevantFirearmData = GetRelevantFirearmData();
	float RecoilScale = RelevantFirearmData.RecoilScale;
	if (HasMatchingGameplayTag(FIDGameplayTags::State_Aiming))
	{
		RecoilScale *= 0.5f;
	}
	PlayCharacterMontages_Local(RelevantFirearmData.ShootMontageData, 1.0f, 0.0f, RecoilScale);
}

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
	//check(!IsRunningDedicatedServer());

	if (OwnerCharacter->IsLocallyViewed()) // Support first-third person view toggle during montage play
	{
		if (InMontageData.FirstPersonMontage)
		{
			if (UIDAnimInstance_FirstPerson* FirstPersonAnimInstance = OwnerCharacter->GetFirstPersonAnimInstance())
			{
				FirstPersonAnimInstance->Montage_Stop(InMontageData.FirstPersonMontage->GetDefaultBlendOutTime(), InMontageData.FirstPersonMontage);
				FirstPersonAnimInstance->Montage_Play(InMontageData.FirstPersonMontage, 1.0f / InTimeMul, EMontagePlayReturnType::MontageLength, InStartTime, false);
			}
		}
		if (InMontageData.FirstPersonActiveItemMontage)
		{
			if (UIDAnimInstance_Item* FirstPersonActiveItemAnimInstance = GetFirstPersonActiveItemAnimInstance())
			{
				FirstPersonActiveItemAnimInstance->Montage_Stop(InMontageData.FirstPersonActiveItemMontage->GetDefaultBlendOutTime(), InMontageData.FirstPersonActiveItemMontage);
				FirstPersonActiveItemAnimInstance->Montage_Play(InMontageData.FirstPersonActiveItemMontage, 1.0f / InTimeMul, EMontagePlayReturnType::MontageLength, InStartTime, false);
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
				ThirdPersonAnimInstance->Montage_Stop(InMontageData.ThirdPersonMontage->GetDefaultBlendOutTime(), InMontageData.ThirdPersonMontage);
				ThirdPersonAnimInstance->Montage_Play(InMontageData.ThirdPersonMontage, 1.0f / InTimeMul, EMontagePlayReturnType::MontageLength, InStartTime, false);
			}
		}
		if (InMontageData.ThirdPersonActiveItemMontage)
		{
			if (UIDAnimInstance_Item* ThirdPersonActiveItemAnimInstance = GetThirdPersonActiveItemAnimInstance())
			{
				ThirdPersonActiveItemAnimInstance->Montage_Stop(InMontageData.ThirdPersonActiveItemMontage->GetDefaultBlendOutTime(), InMontageData.ThirdPersonActiveItemMontage);
				ThirdPersonActiveItemAnimInstance->Montage_Play(InMontageData.ThirdPersonActiveItemMontage, 1.0f / InTimeMul, EMontagePlayReturnType::MontageLength, InStartTime, false);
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

void UIDASC_Character::PlayHolsterCharacterMontages_Replicated(bool bPredictIfOwner)
{
	if (bPredictIfOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		PlayHolsterCharacterMontages_Local();
	}
	NetMulticast_PlayHolsterCharacterMontages(bPredictIfOwner);
}

void UIDASC_Character::PlayHolsterCharacterMontages_Local()
{
	check(!IsRunningDedicatedServer());

	if (const FItemData* ActiveItemData = GetItemCacheBySlotType(ESlotType::Active).ItemData)
	{
		const UIDAttributeSet_Character* AttributeSet = GetAttributeSet<UIDAttributeSet_Character>();
		check(AttributeSet);

		float HolsterDuration = ActiveItemData->HolsterDuration / AttributeSet->GetItemSwitchSpeedMul();
		if (HolsterDuration > 0.0f)
		{
			UAnimationFunctionLibrary::ToggleCharacterHolsterStaticAnimationData(OwnerCharacter, true, HolsterDuration);
			PlayCharacterMontages_Local(ActiveItemData->HolsterMontageData, HolsterDuration);
		}
	}
}

void UIDASC_Character::NetMulticast_PlayHolsterCharacterMontages_Implementation(bool bSkipForOwner)
{
	if (bSkipForOwner && OwnerCharacter->IsLocallyPlayerControlled())
	{
		return;
	}
	PlayHolsterCharacterMontages_Local();
}

void UIDASC_Character::UpdateLocalThirdPersonAnimationState()
{
	if (const FItemData* ActiveItemData = GetItemCacheBySlotType(ESlotType::Active).ItemData)
	{
		UAnimationFunctionLibrary::SetCharacterStaticAnimationData(OwnerCharacter, ActiveItemData);
	}
	UpdateLocalAimingState();
	UpdateLocalBlockingState();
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
	if (bInventoryBased)
	{
		if (const FFirearmData* FirearmData = GetItemCacheBySlotType(ESlotType::Active).FirearmData)
		{
			return *FirearmData;
		}
	}
	return Super::GetRelevantFirearmData();
}

void UIDASC_Character::GetActiveFirearmAmmo(int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) // UIDASC_Base
{
	return GetFirearmAmmoBySlotType(ESlotType::Active, OutMagazineAmmo, OutMaxMagazineAmmo, OutReserveAmmo, OutMaxReserveAmmo);
}

void UIDASC_Character::SetActiveFirearmAmmo(const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp) // UIDASC_Base
{
	SetFirearmAmmoBySlotIndex(InventoryData.ActiveSlotIndex, bMagazineOverride, InMagazineAmmo, bReserveOverride, InReserveAmmo, bClamp);
}

float UIDASC_Character::GetCurrentFirearmSpread(const bool bWithLastTimeShootAdditive) const
{
	const FFirearmData& RelevantFirearmData = GetRelevantFirearmData();
	float OutSpread = UGameplayFunctionLibrary::GetCharacterFirearmSpread(this, OwnerCharacter->GetCharacterMovement(), RelevantFirearmData, bWithLastTimeShootAdditive);
	return OutSpread * OwnerCharacter->BP_GetFirearmSpreadMultiplier(OutSpread, RelevantFirearmData);
}

void UIDASC_Character::OnShoot()
{
	Super::OnShoot();

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnCharacterFirearmShoot.Broadcast(OwnerCharacter);
	}
	const FFirearmData& RelevantFirearmData = GetRelevantFirearmData();
	float RecoilScale = RelevantFirearmData.RecoilScale;
	if (HasMatchingGameplayTag(FIDGameplayTags::State_Aiming))
	{
		RecoilScale *= 0.5f;
	}
	FRotator RecoilRotation = FRotator(2.0f, 1.0f, 0.0f) * RecoilScale;
	UGameplayFunctionLibrary::AddControllerViewRotation(OwnerController, RecoilRotation);
}

void UIDASC_Character::OnCurrentAmmoDepleted()
{
	Super::OnCurrentAmmoDepleted();

	if (bInventoryBased)
	{
		TryActivateAbility(Server_ReloadAbilityHandle);
	}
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

//~ Begin Melee
const FMeleeData& UIDASC_Character::GetRelevantMeleeData() const
{
	if (bInventoryBased)
	{
		if (const FMeleeData* MeleeData = GetItemCacheBySlotType(ESlotType::Active).MeleeData)
		{
			return *MeleeData;
		}
	}
	return StaticMeleeData;
}
//~ End Melee

//~ Begin Tracers
FVector UIDASC_Character::GetTracerShootMuzzleFlashLocation() const
{
	USkeletalMeshComponent* ActiveItemMesh = OwnerCharacter->IsLocallyViewedFirstPerson() ? GetFirstPersonActiveItemMesh() : GetThirdPersonActiveItemMesh();
	check(ActiveItemMesh);

	FVector MuzzleFlashLocation = ActiveItemMesh->GetSocketLocation(TEXT("MuzzleFlashAttachment"));
	return MuzzleFlashLocation;
}
//~ End Tracers

//~ Begin Flashlight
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
