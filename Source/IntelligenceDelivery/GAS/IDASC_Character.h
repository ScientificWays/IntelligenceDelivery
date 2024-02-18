// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

#include "GAS/IDASC_Base.h"

#include "IDASC_Character.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPickUpItemSignature, const FItemPickupData&, InPickupData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDropItemSignature, const FItemPickupData&, InPickupData, float, InDropImpulseMul);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDASC_Character : public UIDASC_Base
{
	GENERATED_BODY()

public:

	UIDASC_Character();

//~ Begin Replication
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
public:
	virtual void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) override; // UAbilitySystemComponent
protected:
	virtual void InitializeComponent() override; // UActorComponent
	virtual void OnRegister() override; // UActorComponent
	virtual void BeginPlay() override; // UActorComponent
public:
	virtual void DestroyActiveState() override; // UAbilitySystemComponent
//~ End Initialize
	
//~ Begin Team
public:
	const FTeamIdentity& GetTeamIdentity() const override; // UIDASC_Base
//~ End Team

//~ Begin Info
public:
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	const TArray<class UWeaponDataAsset*>& GetRelevantWeaponAssetArray() const { return RelevantWeaponAssetArray; }
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	void UpdateRelevantWeaponAssetArray();
	
protected:

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	int32 MaxRelevantWeaponNum;

	UPROPERTY(Transient)
	TArray<class UWeaponDataAsset*> RelevantWeaponAssetArray;
//~ End Info
	
//~ Begin CustomBehavior
protected:

	UPROPERTY(Category = "CustomBehavior", BlueprintReadOnly)
	TObjectPtr<class UIDCustomBehavior_CharacterASC> CharacterCustomBehavior;
//~ End CustomBehavior

//~ Begin Attributes
public:

	UFUNCTION(Category = "Attributes", BlueprintCallable)
	float GetRestorableHealth() const;
	
	UFUNCTION(Category = "Attributes", BlueprintCallable)
	void SetRestorableHealth(float InHealth);

protected:
	virtual void OnHealthChanged(const FOnAttributeChangeData& InData) override; // UIDASC_Base
	virtual void OnMaxHealthChanged(const FOnAttributeChangeData& InData) override; // UIDASC_Base
	virtual void OnMaxWalkSpeedChanged(const FOnAttributeChangeData& InData);
	virtual void OnMaxWalkSpeedCrouchedChanged(const FOnAttributeChangeData& InData);
	virtual void OnMaxAccelerationChanged(const FOnAttributeChangeData& InData);
	virtual void OnBrakingDecelerationWalkingChanged(const FOnAttributeChangeData& InData);
	virtual void OnGravityScaleChanged(const FOnAttributeChangeData& InData);
	virtual void OnAirControlChanged(const FOnAttributeChangeData& InData);

	FDelegateHandle MaxWalkSpeedChangedDelegateHandle;
	FDelegateHandle MaxWalkSpeedCrouchedChangedDelegateHandle;
	FDelegateHandle MaxAccelerationChangedDelegateHandle;
	FDelegateHandle BrakingDecelerationWalkingChangedDelegateHandle;
	FDelegateHandle GravityScaleChangedDelegateHandle;
	FDelegateHandle AirControlChangedDelegateHandle;
//~ End Attributes

//~ Begin Tags
protected:
	virtual void OnStumbledTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount) override; // UIDASC_Base
	virtual void OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount) override; // UIDASC_Base
	virtual void OnIncappedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void OnAimTagCharged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void OnMeleeBlockingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);

	virtual void UpdateLocalAimingState();
	virtual void UpdateLocalBlockingState();
//~ End Tags

//~ Begin Weapons
public:
	virtual const class UWeaponDataAsset* GetRelevantWeaponAsset() const override; // UIDASC_Base
//~ End Weapons

//~ Begin Damage
protected:
	virtual void PostBlockDamage(float InDamage, const FReceiveDamageData& InData) override; // UIDASC_Base
	virtual void PostEvadeDamage(float InDamage, const FReceiveDamageData& InData) override; // UIDASC_Base
	virtual void PostTakeDamage(float InDamage, const FReceiveDamageData& InData) override; // UIDASC_Base
//~ End Damage

//~ Begin ViewTarget
public:
	void NotifyOwnerBecomeViewTarget(APlayerController* InPlayerController) override; // UIDASC_Base
	void NotifyOwnerEndViewTarget(APlayerController* InPlayerController) override; // UIDASC_Base
//~ End ViewTarget

//~ Begin Inventory | Common
public:

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, meta = (KeyWords = "IsDelayedInventoryInitialize"))
	bool IsDelayedInventoryInitialize() const { return bDelayedInventoryInitialize; }

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	const FInventoryData& GetInventoryData() const { return InventoryData; }

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	int32 GetActiveSlotIndex() const { return InventoryData.ActiveSlotIndex; }

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, meta = (InType = "Active"))
	int32 SlotTypeToSlotIndex(ESlotType InType) const { return InType == ESlotType::Active ? InventoryData.ActiveSlotIndex : static_cast<int32>(InType); }

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void InitializeInventory();

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void ApplyInventoryData(const FInventoryData& InInventoryData);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	bool CanPickUpItem(const FItemPickupData& InPickupData, int32 InTargetSlotIndex = -1, const bool bInFalseIfOccupied = false) const;

	/**
	 *	Try give item to character.
	 *	@param	InItemData				Item pickup data
	 *	@param	InTargetSlotIndex		Slot index to try place item to
	 *	@param	bInReplaceExisting		If no slot available, replace an existing item with the new once
	 *	@param	bInSwitchToItem			Force equip given item as active
	 *	@return	True if given at least part of item data
	 */
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, meta = (KeyWords = "TryGiveItem"))
	bool TryPickUpItem(UPARAM(Ref) FItemPickupData& InOutPickupData, int32 InTargetSlotIndex = -1, const bool bInReplaceOccupied = true, const bool bInSwitchToItem = true);
	
	UFUNCTION(Server, UnReliable)
	void Server_TryPickUpItem(const FItemPickupData& InPickupData, int32 InTargetSlotIndex, const bool bInReplaceOccupied, const bool bInSwitchToItem);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	bool CanPickUpAmmoFromWeapon(const FItemPickupData& InPickupData) const;

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryPickUpAmmoFromWeapon(FItemPickupData& InOutPickupData, const bool bInUnlimitedPickup = false);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void RemoveAllItems(const bool bInDrop = false, const float InDropImpulseMul = -1.0f);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	int32 RemoveWeapons(const class UWeaponDataAsset* InFilterAsset, int32 InMaxNum = -1, const bool bInDrop = false);

	UPROPERTY(Category = "Inventory | Common", BlueprintAssignable)
	FPickUpItemSignature OnPickUpItemDelegate;

	UPROPERTY(Category = "Inventory | Common", BlueprintAssignable)
	FDropItemSignature OnDropItemDelegate;

	void SetDelayedInventoryInitialize(const bool bInDelayed) { bDelayedInventoryInitialize = bInDelayed; }
	void SetInventoryType(const EInventoryType InType) { InventoryType = InType; }
	void SetInventorySlotNum(const int32 InNum) { InventorySlotNum = InNum; }
protected:

	UFUNCTION(Category = "Inventory", BlueprintImplementableEvent, meta = (DisplayName = "OnPickUpItem"))
	void BP_OnPickUpItem(UPARAM(Ref) const FItemPickupData& InPickupData);

	UFUNCTION(Category = "Inventory", BlueprintNativeEvent, meta = (DisplayName = "OnDropItem"))
	void BP_OnDropItem(UPARAM(Ref) const FItemPickupData& InPickupData, float InDropImpulseMul);

	UPROPERTY(Category = "Inventory | Common", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> InventoryDisableEffectClass;
	
	UPROPERTY(Category = "Inventory | Common", BlueprintReadOnly, EditDefaultsOnly)
	bool bDelayedInventoryInitialize;

	UPROPERTY(Category = "Inventory | Common", BlueprintReadOnly, EditDefaultsOnly)
	EInventoryType InventoryType; // TODO: support for this
	
	UPROPERTY(Category = "Inventory | Common", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 InventorySlotNum;

	UPROPERTY(ReplicatedUsing = "OnRep_InventoryData")
	FInventoryData InventoryData;

	FActiveGameplayEffectHandle InventoryDisableEffectHandle;

	UFUNCTION()
	virtual void OnRep_InventoryData();
//~ End Inventory | Common

//~ Begin Inventory | Meshes
public:

	UFUNCTION(Category = "Inventory | Meshes", BlueprintCallable)
	UStaticMeshComponent* GetInactiveWeaponMeshBySlotIndex(int32 InIndex) const;

	UFUNCTION(Category = "Inventory | Meshes", BlueprintCallable)
	class UFirstPersonMeshComponent* GetFirstPersonActiveWeaponMesh() const;

	UFUNCTION(Category = "Inventory | Meshes", BlueprintCallable)
	USkeletalMeshComponent* GetThirdPersonActiveWeaponMesh() const;

	UFUNCTION(Category = "Inventory | Meshes", BlueprintCallable)
	class UIDAnimInstance_Weapon* GetFirstPersonActiveWeaponAnimInstance() const;

	UFUNCTION(Category = "Inventory | Meshes", BlueprintCallable)
	class UIDAnimInstance_Weapon* GetThirdPersonActiveWeaponAnimInstance() const;

	UFUNCTION(Category = "Inventory | Meshes", BlueprintCallable)
	void UpdateWeaponData();

protected:
	virtual void CreateFirstPersonActiveWeaponMeshComponent(TObjectPtr<class UFirstPersonMeshComponent>& InMeshComponent);
	virtual void CreateThirdPersonActiveWeaponMeshComponent(TObjectPtr<USkeletalMeshComponent>& InMeshComponent);
	virtual void CreateIncativeItemMeshComponent(TObjectPtr<UStaticMeshComponent>& InMeshComponent);

	virtual void UpdateFirstThirdPersonActiveWeaponMesh();
	virtual void UpdateThirdPersonInactiveWeaponMesh(int32 InSlotIndex);

	void RequestLoadWeaponMesh(TObjectPtr<UStaticMeshComponent>& InMeshComponent);
//~ End Inventory | Meshes

//~ Begin Inventory | Weapons
public:

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, meta = (KeyWords = "HasItem"))
	bool HasWeapon(const class UWeaponDataAsset* InAsset) const;

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, meta = (KeyWords = "GetItemNum"))
	int32 GetWeaponNum(const class UWeaponDataAsset* InAsset) const;

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, meta = (KeyWords = "GetItemArray"))
	void GetWeaponArray(TArray<FInventoryWeapon>& OutArray) const;

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, meta = (KeyWords = "GetItemSlot"))
	int32 GetWeaponSlotIndexByWeaponAsset(const class UWeaponDataAsset* InAsset) const;

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable)
	const FInventorySlot& GetSlotDataBySlotIndex(int32 InIndex) const;

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, meta = (InType = "Active"))
	const FInventorySlot& GetSlotDataBySlotType(ESlotType InType) const
	{
		return GetSlotDataBySlotIndex(SlotTypeToSlotIndex(InType));
	}

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, meta = (KeyWords = "GetItemBy"))
	const FInventoryWeapon& GetWeaponBySlotIndex(int32 InIndex) const;

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, meta = (InType = "Active", KeyWords = "GetItemBy"))
	const FInventoryWeapon& GetWeaponBySlotType(ESlotType InType) const
	{
		return GetWeaponBySlotIndex(SlotTypeToSlotIndex(InType));
	}

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, meta = (KeyWords = "SetItemBy"))
	void SetWeaponBySlotIndex(int32 InIndex, const FInventoryWeapon& InNewWeapon);

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, meta = (InType = "Active", KeyWords = "SetItemBy"))
	void SetWeaponBySlotType(ESlotType InType, const FInventoryWeapon& InNewWeapon)
	{
		SetWeaponBySlotIndex(SlotTypeToSlotIndex(InType), InNewWeapon);
	}

	void SetWeaponBySlotIndex_Direct(int32 InIndex, const FInventoryWeapon& InNewWeapon);

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable)
	int32 GetRelevantSlotIndexForWeaponAsset(const class UWeaponDataAsset* InAsset) const;

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, BlueprintAuthorityOnly, meta = (InType = "Active", KeyWords = "TryDropItemBy"))
	bool TryDropWeaponBySlotType(ESlotType InType, float InDropImpulseMul = 1.0f);

	UFUNCTION(Server, UnReliable)
	void Server_TryDropWeaponBySlotType(ESlotType InType, float InDropImpulseMul);

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, BlueprintAuthorityOnly, meta = (KeyWords = "TryDropItemBy"))
	bool TryDropWeaponBySlotIndex(int32 InIndex, float InDropImpulseMul = 1.0f);

	UFUNCTION(Server, UnReliable)
	void Server_TryDropWeaponBySlotIndex(int32 InIndex, float InDropImpulseMul);

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, BlueprintAuthorityOnly)
	void InitializeWeaponsFromWeaponNameArray(const TArray<FName>& InArray);

	UFUNCTION(Category = "Inventory | Weapons", BlueprintCallable, BlueprintAuthorityOnly)
	void InitializeInventoryDataFromWeaponArray(const TArray<FInventoryWeapon>& InArray);

	const TArray<FName>& GetInitialWeaponNameArray() const { return InitialWeaponNameArray; }
protected:

	/* Array index is used as slot index */
	UPROPERTY(Category = "Inventory | Weapons", BlueprintReadOnly, EditAnywhere)
	TArray<FName> InitialWeaponNameArray;
//~ End Inventory | Weapons

//~ Begin Inventory | Ammo
public:

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "GetItemAmmo"))
	void GetWeaponAmmoBySlotIndex(int32 InIndex, int32& OutCurrentAmmo, int32& OutMaxAmmo) const;

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (InType = "Active", KeyWords = "GetItemAmmo"))
	void GetWeaponAmmoBySlotType(ESlotType InType, int32& OutCurrentAmmo, int32& OutMaxAmmo) const
	{
		GetWeaponAmmoBySlotIndex(SlotTypeToSlotIndex(InType), OutCurrentAmmo, OutMaxAmmo);
	}

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "GetItemAmmo"))
	void GetWeaponAmmoByWeaponAsset(const class UWeaponDataAsset* InAsset, int32& OutCurrentAmmo, int32& OutMaxAmmo) const
	{
		GetWeaponAmmoBySlotIndex(GetWeaponSlotIndexByWeaponAsset(InAsset), OutCurrentAmmo, OutMaxAmmo);
	}

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "GetItemReserveAmmo"))
	void GetWeaponReserveAmmoByWeaponAsset(const class UWeaponDataAsset* InAsset, int32& OutCurrentAmmo, int32& OutMaxAmmo) const;

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "GetItemAmmo"))
	void GetWeaponReserveAmmoBySlotIndex(int32 InIndex, int32& OutCurrentAmmo, int32& OutMaxAmmo) const
	{
		GetWeaponReserveAmmoByWeaponAsset(GetWeaponBySlotIndex(InIndex).Asset, OutCurrentAmmo, OutMaxAmmo);
	}

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (InType = "Active", KeyWords = "GetItemReserveAmmo"))
	void GetWeaponReserveAmmoBySlotType(ESlotType InType, int32& OutCurrentAmmo, int32& OutMaxAmmo) const
	{
		GetWeaponReserveAmmoBySlotIndex(SlotTypeToSlotIndex(InType), OutCurrentAmmo, OutMaxAmmo);
	}

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "SetItemAmmo"))
	void SetWeaponAmmoBySlotIndex(int32 InIndex, int32 InAmmo, const bool bInOverride = false);

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (InType = "Active", KeyWords = "SetItemAmmo"))
	void SetWeaponAmmoBySlotType(ESlotType InType, int32 InAmmo, const bool bInOverride = false)
	{
		SetWeaponAmmoBySlotIndex(SlotTypeToSlotIndex(InType), InAmmo, bInOverride);
	}

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "SetItemAmmo"))
	void SetWeaponAmmoByWeaponAsset(const class UWeaponDataAsset* InAsset, int32 InAmmo, const bool bInOverride = false)
	{
		SetWeaponAmmoBySlotIndex(GetWeaponSlotIndexByWeaponAsset(InAsset), InAmmo, bInOverride);
	}

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "GetAmmo, GetReserveAmmo"))
	int32 GetCurrentReserveAmmoByAmmoAsset(const class UAmmoDataAsset* InAsset) const;

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "GetAmmo, GetReserveAmmo"))
	int32 GetMaxReserveAmmoByAmmoAsset(const class UAmmoDataAsset* InAsset) const;

	/**
	 *	Add reserve ammo by ammo type.
	 *	@param	InAsset				Ammo type
	 *	@param	InAmmo				Ammo num to add or override with
	 *	@param	bInOverride			True to override instead of add
	 *	@return	Actually added ammo
	 */
	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "AddAmmo", AdvancedDisplay = "bInIgnoreAmmoLimits"))
	int32 AddReserveAmmoByAmmoAsset(const class UAmmoDataAsset* InAsset, const int32 InAmmo, const bool bInOverride = false, const bool bInIgnoreAmmoLimits = false);

	/**
	 *	Add reserve ammo by weapon type.
	 *	@param	InAsset				Weapon type
	 *	@param	InAmmo				Ammo num to add or override with
	 *	@param	bInOverride			True to override instead of add
	 *	@return	Actually added ammo
	 */
	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "AddAmmo", AdvancedDisplay = "bInIgnoreAmmoLimits"))
	int32 AddReserveAmmoByWeaponAsset(const class UWeaponDataAsset* InAsset, const int32 InAmmo, const bool bInOverride = false, const bool bInIgnoreAmmoLimits = false);

	/**
	 *	Initialize reserve ammo from name to num map.
	 *	@param	InNameToNumMap		Ammo item name to num map
	 */
	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "InitializeAmmo"))
	void InitializeReserveAmmoFromNameToNumMap(const TMap<FName, int32>& InNameToNumMap);

	/**
	 *	Checks for current or reserve ammo by slot index.
	 *	Relies on convention of using ExtraData's 0 and 1 slots for ammo.
	 *	@param	InIndex				Inventory slot index
	 *	@return	True if has current or reserve ammo
	 */
	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "CheckIsItemDepleted"))
	bool CheckIsWeaponDepletedBySlotIndex(int32 InIndex) const;

	/**
	 *	This is convenience function. See CheckIsWeaponDepletedBySlotIndex for information.
	 */
	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (InType = "Active", KeyWords = "CheckIsItemDepleted"))
	bool CheckIsWeaponDepletedBySlotType(ESlotType InType) const
	{
		return CheckIsWeaponDepletedBySlotIndex(SlotTypeToSlotIndex(InType));
	}

	/**
	 *	This is convenience function. See CheckIsWeaponDepletedBySlotIndex for information.
	 */
	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (KeyWords = "CheckIsItemDepleted"))
	bool CheckIsWeaponDepletedByWeaponAsset(const class UWeaponDataAsset* InAsset) const
	{
		return CheckIsWeaponDepletedBySlotIndex(GetWeaponSlotIndexByWeaponAsset(InAsset));
	}

	/**
	 *	Move ammo of weapon in provided slot index to its reserve ammo.
	 *	Use negative values to move from reserve ammo to weapon's.
	 *	@param	InWeaponSlotIndex		Weapon slot slot index
	 *	@param	InAmmo					Ammo num to move, can be negative
	 *	@param	bInOverrideWeaponAmmo	True if override instead of add
	 *	@return	Added to reserve ammo
	 */
	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (AdvancedDisplay = "bInKeepReserveIfInfinite, bInIgnoreReserveAmmoLimits"))
	int32 MoveReserveAmmoToWeapon(int32 InWeaponSlotIndex, int32 InAmmo, const bool bInOverrideWeaponAmmo = false, const bool bInKeepReserveIfInfinite = true, const bool bInIgnoreReserveAmmoLimits = false);

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, BlueprintPure, meta = (AutoCreateRefTerm = "InWeaponAssetClassFilterSet", KeyWords = "HasFullAmmo"))
	bool HasFullReserveAmmo(const TSet<TSubclassOf<class UWeaponDataAsset>>& InWeaponAssetClassFilterSet);

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (AutoCreateRefTerm = "InWeaponAssetClassFilterSet", KeyWords = "RefillAmmo"))
	void RefillReserveAmmo(const TSet<TSubclassOf<class UWeaponDataAsset>>& InWeaponAssetClassFilterSet, const float InRefillPercentage = 1.0f);

protected:

	UPROPERTY(Category = "Inventory | Ammo", BlueprintReadOnly, EditAnywhere)
	TMap<FName, int32> InitialReserveAmmoNameToNumMap;

	UPROPERTY(Category = "Inventory | Ammo", BlueprintReadOnly, EditAnywhere)
	TMap<class UAmmoDataAsset*, int32> MaxReserveAmmoAssetToNumOverrideMap;
//~ End Inventory | Ammo

//~ Begin Inventory | Quality
public:

	UFUNCTION(Category = "Inventory | Quality", BlueprintCallable, meta = (KeyWords = "GetBestItemQuality"))
	float GetBestWeaponQualityByWeaponAsset(const class UWeaponDataAsset* InAsset) const;

	UFUNCTION(Category = "Inventory | Quality", BlueprintCallable, meta = (KeyWords = "GetItemQuality"))
	float GetWeaponQualityBySlotIndex(int32 InIndex) const;

	UFUNCTION(Category = "Inventory | Quality", BlueprintCallable, meta = (InType = "Active", KeyWords = "GetItemQuality"))
	float GetWeaponQualityBySlotType(ESlotType InType) const
	{
		return GetWeaponQualityBySlotIndex(SlotTypeToSlotIndex(InType));
	}
//~ End Inventory | Quality

//~ Begin Inventory | Widgets
public:

	UFUNCTION(Category = "Inventory | Widgets", BlueprintCallable)
	void TryUpdateInventoryWidget(int32 InTargetSlotIndex = -1);
//~ End Inventory | Widgets

//~ Begin Inventory | WeaponSwitch
public:
	
	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintCallable)
	bool TrySwitchToValidWeapon();
	
	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintCallable, meta = (KeyWords = "SetActiveSlotIndex"))
	bool TrySwitchWeaponBySlotIndex(int32 InIndex);
	
	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintCallable, meta = (InType = "Active", KeyWords = "SetActiveSlotType"))
	bool TrySwitchWeaponBySlotType(ESlotType InType)
	{
		return TrySwitchWeaponBySlotIndex(SlotTypeToSlotIndex(InType));
	}

	/**
	 *	Try to switch to specific weapon by asset. Will also succeed if active item is already valid.
	 *	@param	InAsset				Weapon asset to look for
	 *	@param	bSkipDepleted		Skip item if it has no ammo
	 *	@return	True if successfully switched or active item is already valid
	 */
	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintCallable, meta = (KeyWords = "SetActiveSlotType"))
	bool TrySwitchWeaponByWeaponAsset(const class UWeaponDataAsset* InAsset, const bool bInSkipDepleted);

	/**
	 *	Try to switch to weapon by its asset class. Will also succeed if active item is already valid.
	 *	@param	InAssetClass		Weapon asset class to look for
	 *	@param	bSkipDepleted		Skip item if it has no ammo
	 *	@return	True if successfully switched or active item is already valid
	 */
	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintCallable, meta = (KeyWords = "SetActiveSlotType"))
	bool TrySwitchWeaponByWeaponAssetClass(const TSubclassOf<class UWeaponDataAsset> InAssetClass, const bool bInSkipDepleted);

	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintCallable)
	bool TrySwitchWeaponFromScrollInput(bool bInScrollUp);

	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintCallable)
	bool CanCancelHolsterActiveWeapon() const;

	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintCallable)
	bool CanHolsterActiveWeaponAndRequestSwitch(int32 InSlotIndex) const;

	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintCallable, meta = (KeyWords = "GetActive, GetRequested, GetSwitch"))
	int32 GetLastSwitchRequestedSlotIndex() const { return LastSwitchRequestedSlotIndex; }

	/* Called when new active item set */
	UPROPERTY(Category = "Inventory | WeaponSwitch", BlueprintAssignable, meta = (KeyWords = "OnHolster, OnSwitchWeapon, OnWeaponSwitch"))
	FDefaultEventSignature OnActiveWeaponChangedDelegate;

	virtual void InputWeaponSwitchScroll(const FInputActionInstance& InActionInstance);
	virtual void InputWeaponSwitchDirect(const FInputActionInstance& InActionInstance);
protected:
	FORCEINLINE void ResetEquipHolsterState();
	bool TryCancelHolsterActiveWeapon();
	bool TryHolsterActiveWeaponAndRequestSwitch(int32 InSlotIndex);
	
	UFUNCTION(Server, UnReliable)
	void Server_HolsterActiveWeaponAndRequestSwitch(int32 InSlotIndex);

	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintNativeEvent, meta = (DisplayName = "GetWeaponEquipData"))
	void BP_GetWeaponEquipData(const UWeaponDataAsset* InWeaponAsset, int32& OutMontageIndex, float& OutDurationMul) const;

	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintNativeEvent, meta = (DisplayName = "GetWeaponHolsterData"))
	void BP_GetWeaponHolsterData(const UWeaponDataAsset* InWeaponAsset, int32& OutMontageIndex, float& OutDurationMul) const;

	void SwitchToRequestedSlotIndex();
	void OnEquipNewWeapon();
	void ApplyEquipEffectsAndPlayMontages();
	float GetRelevantSwitchMontageCurrentFraction() const;

	int32 LastSwitchRequestedSlotIndex;
	float LastSwitchMontageStartTime;
	float LastSwitchMontageEndTime;
	FTimerHandle HolsterDelayHandle;
	FTimerHandle HolsterBlockDelayHandle;
	FActiveGameplayEffectHandle HolsterEffectHandle;
	FActiveGameplayEffectHandle EquipEffectHandle;
public:

	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintCallable)
	bool IsScrollInputInverseEnabled() const { return bScrollInputInverse; }

	UFUNCTION(Category = "Inventory | WeaponSwitch", BlueprintCallable)
	void SetScrollInputInverseEnabled(const bool bInEnabled) { bScrollInputInverse = bInEnabled; }

protected:

	UPROPERTY(Category = "Inventory | WeaponSwitch", BlueprintReadOnly, EditDefaultsOnly)
	bool bScrollInputInverse;
//~ End Inventory | WeaponSwitch
	
//~ Begin Inventory | Disable
public:
	
	UFUNCTION(Category = "Inventory | Disable", BlueprintCallable, meta = (KeyWords = "IsInventoryDisabled"))
	bool IsInventoryDisabled() const { return bInventoryDisabled; }
	
	UFUNCTION(Category = "Inventory | Disable", BlueprintCallable)
	void UpdateInventoryDisabledState();
	
protected:
	
	UFUNCTION(Category = "Inventory | Disable", BlueprintCallable)
	void Local_SetInventoryDisabled(const bool bInNewState);
	
	UPROPERTY(Category = "Inventory | Disable", BlueprintGetter = "IsInventoryDisabled", BlueprintSetter = "Local_SetInventoryDisabled")
	bool bInventoryDisabled;
//~ End Inventory | Disable

//~ Begin Inventory | Abilities
protected:
	FGameplayAbilitySpecHandle Server_UsePrimaryAbilityHandle;
	FGameplayAbilitySpecHandle Server_UseSecondaryAbilityHandle;
	FGameplayAbilitySpecHandle Server_ReloadAbilityHandle;
	FGameplayAbilitySpecHandle Server_ShoveAbilityHandle;
	FGameplayAbilitySpecHandle Server_DropAbilityHandle;
//~ End Inventory | Abilities

//~ Begin Scope
public:

	UFUNCTION(Category = "Scope", BlueprintCallable)
	void UpdateScopeMaterialState();

protected:

	UFUNCTION(Category = "Scope", BlueprintCallable)
	void InitializeScopeSceneCaptureComponent();

	UFUNCTION(Category = "Scope", BlueprintCallable)
	void EnableScopeMaterialUpdate(float InScopeFOV);

	UFUNCTION(Category = "Scope", BlueprintCallable)
	void DisableScopeMaterialUpdate();

	UPROPERTY(Category = "Scope", BlueprintReadOnly)
	USceneCaptureComponent2D* ScopeSceneCaptureComponent;

	UPROPERTY(Category = "Scope", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UTextureRenderTarget2D> ScopeRenderTarget;
//~ End Scope
	
//~ Begin Animation
public:
	virtual void PlayFirearmShootMontages_Local() override; // UIDASC_Base

	/* Plays character anim montage and replicates it if called on server. Uses timing montage blend settings. */
	UFUNCTION(Category = "Animation", BlueprintCallable)
	void PlayCharacterMontages_Replicated(const FCharacterMontageData& InMontageData, bool bInPredictIfOwner = true, float InStartTime = 0.0f, float InCameraShakeScale = 1.0f, float InOverrideTimeMul = 0.0f, const bool bInPlayImmediately = false);

	/* Plays character anim montage locally (not replicated). Uses timing montage blend settings. */
	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	void PlayCharacterMontages_Local(const FCharacterMontageData& InMontageData, float InStartTime = 0.0f, float InCameraShakeScale = 1.0f, float InOverrideTimeMul = -0.0f, const bool bInPlayImmediately = false);

	UFUNCTION(Category = "Animation", NetMulticast, UnReliable)
	void NetMulticast_PlayCharacterMontages(const FCharacterMontageData& InMontageData, bool bInSkipForOwner , float InStartTime, float InCameraShakeScale, float InOverrideTimeMul, const bool bInPlayImmediately);

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void StopCharacterMontages_Replicated(const FCharacterMontageData& InMontageData, bool bInPredictIfOwner = true, float InBlendOutTime = 0.25f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	void StopCharacterMontages_Local(const FCharacterMontageData& InMontageData, float InBlendOutTime = 0.25f);
	
	UFUNCTION(Category = "Animation", NetMulticast, UnReliable)
	void NetMulticast_StopCharacterMontages(const FCharacterMontageData& InMontageData, bool bInSkipForOwner, float InBlendOutTime);
	
	UFUNCTION(Category = "Animation", BlueprintCallable)
	void PlayHolsterCharacterMontages_Replicated(bool bInPredictIfOwner);
	
	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	void PlayHolsterCharacterMontages_Local();
	
	UFUNCTION(Category = "Animation", BlueprintCallable, NetMulticast, UnReliable)
	void NetMulticast_PlayHolsterCharacterMontages(bool bInSkipForOwner);

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void UpdateLocalThirdPersonAnimationState();

protected:
	
	UPROPERTY(Category = "Animation", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDAnimInstance_Weapon> WeaponAnimInstanceClass;
//~ End Animation
	
//~ Begin Firearm
public:
	virtual int32 GetFirearmAmmo() const override; // UIDASC_Base
	virtual float GetFirearmSpread(const bool bInWithLastTimeShootAdditive) const override; // UIDASC_Base
	virtual void AddFirearmAmmo(int32 InAmmo, const bool bInOverride = false) override; // UIDASC_Base
	virtual FVector GetShootLocation() const override; // UIDASC_Base
	virtual FRotator GetShootRotation() const override; // UIDASC_Base
	virtual void HandlePostShoot() override; // UIDASC_Base
	virtual void HandleFirearmAmmoDepleted() override; // UIDASC_Base
protected:

	UPROPERTY(Category = "Firearm", BlueprintReadWrite, EditAnywhere)
	bool bTryReloadOnFirearmAmmoDepleted;
//~ End Firearm
	
//~ Begin Melee
public:
	
	/**
	 *	When there's no WeaponsCustomBehavior with implemented BP_GetMeleeSwingDamage(),
	 *	multiplies base damage by 2.0 if Owner is riposting.
	 *	@param	InMeleeAsset				Melee asset in question
	 *	@param	InHitResult					Swing in question's hit result
	 *	@return	Resulting melee damage
	 */
	UFUNCTION(Category = "Melee", BlueprintCallable, meta = (DisplayName = "GetMeleeSwingDamage"))
	float GetMeleeSwingDamage(const UMeleeDataAsset* InMeleeAsset, const FHitResult& InHitResult) const;
//~ End Melee

//~ Begin Tracers
public:
	FVector GetTracerShootMuzzleFlashLocation() const override; // UIDASC_Base
//~ End Tracers

//~ Begin Flashlight
public:

	UFUNCTION(Category = "Flashlight", BlueprintCallable, meta = (KeyWords = "IsFlashlightEnabled, IsFlashlightActivated"))
	bool IsFlashlightOn() const { return bFlashlightOn; }

	UFUNCTION(Category = "Flashlight", BlueprintCallable)
	virtual void UpdateFlashlightAttachment();

	bool TryActivateFlashlightAbility();
	bool TryCancelFlashlightAbility();
protected:
	virtual void OnFlashlightOnTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);

	UFUNCTION()
	virtual void OnFlashligtOn();

	UFUNCTION()
	virtual void OnFlashligtOff();

	UPROPERTY()
	bool bFlashlightOn;

	//UPROPERTY(Category = "Flashlight", BlueprintReadOnly)
	FGameplayAbilitySpecHandle Server_FlashlightAbilityHandle;
//~ End Flashlight

//~ Begin Ladder
public:
	bool TryActivateLadderAbility();
	bool TryCancelLadderAbility();
protected:

	//UPROPERTY(Category = "Ladder", BlueprintReadOnly)
	FGameplayAbilitySpecHandle Server_LadderAbilityHandle;
//~ End Ladder
	
//~ Begin Stamina
public:

	UPROPERTY(Category = "Stamina", BlueprintReadWrite, EditAnywhere)
	bool bSprintDrainsStamina;

	UPROPERTY(Category = "Stamina", BlueprintReadWrite, EditAnywhere, meta = (EditCondition = "bSprintStaminaDrain"))
	float SprintStaminaDrainSpeed;
//~ End Stamina

//~ Begin RestorableHealth
public:

	UPROPERTY(Category = "RestorableHealth", BlueprintReadWrite, EditAnywhere)
	bool bUseRestorableHealth;

	UPROPERTY(Category = "RestorableHealth", BlueprintReadWrite, EditAnywhere, meta = (EditCondition = "bUseRestorableHealth"))
	float RestorableHealthRestoreFraction;
//~ End RestorableHealth

//~ Begin Cached
public:

	UFUNCTION(Category = "Cached", BlueprintCallable)
	class AIDCharacter_Base* GetOwnerCharacter() const { return OwnerCharacter; }

protected:
	
	UPROPERTY(Transient)
	TObjectPtr<class AIDCharacter_Base> OwnerCharacter;
//~ End Cached
};
