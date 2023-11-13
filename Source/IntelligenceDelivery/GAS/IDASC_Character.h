// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

#include "GAS/IDASC_Base.h"

#include "IDASC_Character.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnDropItemSignature, const FInventoryItem&, InItem, const FTransform&, InTransform, float, InInstigatorDropImpulseMul);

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
	virtual void DestroyActiveState() override; // UAbilitySystemComponent
protected:
	virtual void InitializeComponent() override; // UActorComponent
	virtual void OnRegister() override; // UActorComponent
	virtual void BeginPlay() override; // UActorComponent
//~ End Initialize
	
//~ Begin Team
public:
	const FTeamIdentity& GetTeamIdentity() const override; // UIDASC_Base
//~ End Team

//~ Begin Info
public:
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	const TArray<FName>& GetRelevantItemArray() const { return RelevantItemArray; }
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	void UpdateRelevantItemArray();
	
protected:

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	int32 MaxRelevantItemNum;

	UPROPERTY()
	TArray<FName> RelevantItemArray;
//~ End Info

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
	virtual void UpdateLocalInvisibleState() override; // UIDASC_Base
//~ End Tags

//~ Begin Damage
protected:
	virtual void ApplyDamageMultipliers(float& InOutDamage, const FReceiveDamageData& InData) override; // UIDASC_Base
	virtual void PostTakeDamage(float InDamage, const FReceiveDamageData& InData) override; // UIDASC_Base
	virtual void PostBlockDamage(float InDamage, const FReceiveDamageData& InData) override; // UIDASC_Base
	virtual void PostEvadeDamage(float InDamage, const FReceiveDamageData& InData) override; // UIDASC_Base
//~ End Damage

//~ Begin ViewTarget
public:
	void NotifyBecomeViewTarget(APlayerController* InPlayerController) override; // UIDASC_Base
	void NotifyEndViewTarget(APlayerController* InPlayerController) override; // UIDASC_Base
//~ End ViewTarget

//~ Begin Inventory | Common
public:

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, meta = (KeyWords = "IsInventoryBased"))
	bool IsInventoryBased() const { return bInventoryBased; }
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, meta = (KeyWords = "IsDelayedInventoryInitialize"))
	bool IsDelayedInventoryInitialize() const { return bDelayedInventoryInitialize; }

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void InitializeInventoryDataFromItemNameArray(const TArray<FName>& InArray);
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void InitializeInventoryDataFromItemArray(const TArray<FInventoryItem>& InArray);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	const FInventoryData& GetInventoryData() const { return InventoryData; }
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	int32 GetActiveSlotIndex() const { return InventoryData.ActiveSlotIndex; }
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void GetItemArray(TArray<FInventoryItem>& OutArray) const;
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, meta = (AutoCreateRefTerm = "InItemName"))
	bool HasItem(const FName& InItemName) const;
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, meta = (AutoCreateRefTerm = "InItemName"))
	int32 GetItemCount(const FName& InItemName) const;

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, meta = (AutoCreateRefTerm = "InItemName"))
	int32 GetItemSlotIndex(const FName& InItemName) const;

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	const FInventorySlot& GetSlotDataBySlotIndex(int32 InIndex) const;
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	const FInventorySlot& GetSlotDataBySlotType(ESlotType InType) const;
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	const FInventoryItem& GetItemBySlotIndex(int32 InIndex) const;
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	const FInventoryItem& GetItemBySlotType(ESlotType InType) const;
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	const FItemCache& GetItemCacheBySlotIndex(int32 InIndex) const;

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	const FItemCache& GetItemCacheBySlotType(ESlotType InType) const;
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void SetInventoryItemBySlotType(ESlotType InSlotType, const FInventoryItem& InNewItem);
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void SetInventoryItemBySlotIndex(int32 InSlotIndex, const FInventoryItem& InNewItem);

	void SetInventoryItemBySlotIndex_Direct(int32 InSlotIndex, const FInventoryItem& InNewItem);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, meta = (AutoCreateRefTerm = "InItemName"))
	int32 GetRelevantSlotIndexForItem(const FName& InItemName) const;

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	bool CanPickUpItem(const FInventoryItem& InNewItem, int32 InTargetSlotIndex = -1, const bool bInFalseIfOccupied = false) const;

	/**
	 *	Try give item to character.
	 *	@param	InNewItem				Item data
	 *	@param	InTargetSlotIndex		Slot index to try place item to
	 *	@param	bInReplaceExisting		If no slot available, replace an existing item with the new once
	 *	@param	bInSwitchToItem			Force equip given item as active
	 *	@return	True if successfully equiped
	 */
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	bool TryGiveItem(const FInventoryItem& InNewItem, int32 InTargetSlotIndex = -1, const bool bInReplaceOccupied = true, const bool bInSwitchToItem = true);
	
	UFUNCTION(Server, UnReliable)
	void Server_TryGiveItem(const FInventoryItem& InNewItem, int32 InTargetSlotIndex);
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryDropItemBySlotType(ESlotType InSlotType, float InInstigatorDropImpulseMul = 1.0f);
	
	UFUNCTION(Server, UnReliable)
	void Server_TryDropItemBySlotType(ESlotType InSlotType, float InInstigatorDropImpulseMul);
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryDropItemBySlotIndex(int32 InSlotIndex, float InInstigatorDropImpulseMul = 1.0f);
	
	UFUNCTION(Server, UnReliable)
	void Server_TryDropItemBySlotIndex(int32 InSlotIndex, float InInstigatorDropImpulseMul);
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, meta = (AutoCreateRefTerm = "InItemName"))
	int32 RemoveItems(const FName& InItemName, int32 InCount = -1, const bool bDrop = false);
	
	UPROPERTY(Category = "Inventory | Common", BlueprintAssignable)
	FOnDropItemSignature OnDropItemDelegate;

	UPROPERTY(Category = "Inventory | Common", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> InventoryDisableEffectClass;
	
	UPROPERTY(Category = "Inventory | Common", BlueprintReadOnly, EditDefaultsOnly)
	bool bInventoryBased;
	
	UPROPERTY(Category = "Inventory | Common", BlueprintReadOnly, EditDefaultsOnly)
	bool bDelayedInventoryInitialize;

	UPROPERTY(Category = "Inventory | Common", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bInventoryBased"))
	EInventoryType InventoryType; // TODO: support for this
	
	UPROPERTY(Category = "Inventory | Common", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bInventoryBased", ClampMin = "1"))
	int32 InventorySlotNum;

	// Array index is used as slot
	UPROPERTY(Category = "Inventory | Common", BlueprintReadOnly, EditAnywhere, meta = (EditCondition = "bInventoryBased"))
	TArray<FName> InitialItemArray;

protected:
	
	UPROPERTY(ReplicatedUsing = "OnRep_InventoryData")
	FInventoryData InventoryData;

	FActiveGameplayEffectHandle InventoryDisableEffectHandle;

	FTimerHandle HolsterDelayHandle;

	UFUNCTION()
	virtual void OnRep_InventoryData();
//~ End Inventory | Common

//~ Begin Inventory | Meshes
public:

	UFUNCTION(Category = "Inventory | Meshes", BlueprintCallable)
	UStaticMeshComponent* GetInactiveItemMeshBySlotIndex(int32 InIndex) const;

	UFUNCTION(Category = "Inventory | Meshes", BlueprintCallable)
	class UFirstPersonMeshComponent* GetFirstPersonActiveItemMesh() const;

	UFUNCTION(Category = "Inventory | Meshes", BlueprintCallable)
	USkeletalMeshComponent* GetThirdPersonActiveItemMesh() const;

	UFUNCTION(Category = "Inventory | Meshes", BlueprintCallable)
	class UIDAnimInstance_Item* GetFirstPersonActiveItemAnimInstance() const;

	UFUNCTION(Category = "Inventory | Meshes", BlueprintCallable)
	class UIDAnimInstance_Item* GetThirdPersonActiveItemAnimInstance() const;
//~ End Inventory | Meshes

//~ Begin Inventory | Ammo
public:

	/**
	 *	Checks for current or reserve ammo by slot index.
	 *	Relies on convention of using ExtraData's 0 and 1 slots for ammo.
	 *	@param	InIndex				Inventory slot index
	 *	@return	True if has current or reserve ammo
	 */
	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable)
	bool CheckIsItemDepletedBySlotIndex(int32 InIndex) const;

	/**
	 *	Checks for current or reserve ammo by slot type.
	 *	Relies on convention of using ExtraData's 0 and 1 slots for ammo.
	 *	@param	InType				Inventory slot type
	 *	@return	True if has current or reserve ammo
	 */
	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable)
	bool CheckIsItemDepletedBySlotType(ESlotType InType) const;

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, BlueprintPure)
	void GetFirearmAmmoBySlotIndex(int32 InIndex, int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) const;

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, BlueprintPure)
	void GetFirearmAmmoBySlotType(ESlotType InType, int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) const;

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable)
	void SetFirearmAmmoBySlotIndex(int32 InIndex, const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp = true);

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable)
	void SetFirearmAmmoBySlotType(ESlotType InType, const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp = true);

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, BlueprintPure, meta = (AutoCreateRefTerm = "InSlotTypeFilterSet, InSlotIndexFilterSet"))
	bool HasFullFirearmAmmo(const TSet<ESlotType>& InSlotTypeFilterSet, const TSet<int32>& InSlotIndexFilterSet);

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, meta = (AutoCreateRefTerm = "InSlotTypeFilterSet, InSlotIndexFilterSet"))
	void RefillFirearmAmmo(const TSet<ESlotType>& InSlotTypeFilterSet, const TSet<int32>& InSlotIndexFilterSet, const float InReservePercentage = 1.0f);

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, BlueprintPure)
	void GetConsumableCharges(ESlotType InSlotType, int32& OutCharges, int32& OutMaxCharges) const;

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable)
	void SetConsumableCharges(ESlotType InSlotType, const bool bOverride, int32 InCharges);

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable, BlueprintPure)
	void GetPlaceableCharges(ESlotType InSlotType, int32& OutCharges, int32& OutMaxCharges) const;

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable)
	void SetPlaceableCharges(ESlotType InSlotType, const bool bOverride, int32 InCharges);
//~ End Inventory | Ammo

//~ Begin Inventory | Quality
public:

	UFUNCTION(Category = "Inventory | Quality", BlueprintCallable, BlueprintPure)
	float GetBestItemQualityByType(EItemType InItemType) const;

	UFUNCTION(Category = "Inventory | Quality", BlueprintCallable, BlueprintPure)
	float GetItemQualityInSlot(ESlotType InSlotType) const;
//~ End Inventory | Quality

//~ Begin Inventory | Widgets
public:

	UFUNCTION(Category = "Inventory | Widgets", BlueprintCallable)
	void TryUpdateInventoryWidget(int32 InTargetSlotIndex = -1);
//~ End Inventory | Widgets

//~ Begin Inventory | Cache
public:
	
	UFUNCTION(Category = "Inventory | Cache", BlueprintCallable)
	void UpdateInventoryCacheAndItemMeshData();

	UFUNCTION(Category = "Inventory | Cache", BlueprintCallable)
	void UpdateItemCacheByIndex(int32 InSlotIndex);

protected:
	virtual void CreateFirstPersonActiveItemMeshComponent(TObjectPtr<class UFirstPersonMeshComponent>& InMeshComponent);
	virtual void CreateThirdPersonActiveItemMeshComponent(TObjectPtr<USkeletalMeshComponent>& InMeshComponent);
	virtual void CreateIncativeItemMeshComponent(TObjectPtr<UStaticMeshComponent>& InMeshComponent);

	virtual void UpdateFirstThirdPersonActiveItemMesh();
	virtual void UpdateThirdPersonInactiveItemMesh(int32 InSlotIndex);
//~ End Inventory | Cache

//~ Begin Inventory | ItemSwitch
public:
	
	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable)
	bool TrySwitchToValidItem();
	
	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable, meta = (KeyWords = "SetActiveSlotIndex"))
	bool TrySwitchToItemBySlotIndex(int32 InSlotIndex);
	
	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable, meta = (KeyWords = "SetActiveSlotType"))
	bool TrySwitchToItemBySlotType(ESlotType InSlotType);

	/**
	 *	Try to switch to item of provided type. Will also succeed if active item is already valid.
	 *	@param	InItemType			Item type to look for
	 *	@param	bSkipDepleted		Skip item if it has no ammo
	 *	@return	True if successfully switched or active item is already valid
	 */
	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable, meta = (KeyWords = "SetActiveItemType"))
	bool TrySwitchToItemByItemType(EItemType InItemType, const bool bSkipDepleted);
	
	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable)
	bool TrySwitchItemScroll(const bool bScrollUp);

	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable)
	bool CanHolsterActiveItemAndRequestSwitch(int32 InSlotIndex);
	
	// Called when new active item set
	UPROPERTY(Category = "Inventory | ItemSwitch", BlueprintAssignable, meta = (KeyWords = "OnSwitchItem, OnItemSwitch"))
	FDefaultEventSignature OnActiveItemChangedDelegate;

	virtual void InputItemSwitchScroll(const FInputActionInstance& InActionInstance);
	virtual void InputItemSwitchDirect(const FInputActionInstance& InActionInstance);
protected:
	
	UFUNCTION()
	bool HolsterActiveItemAndRequestSwitch(int32 InSlotIndex);
	
	UFUNCTION(Server, UnReliable)
	void Server_HolsterAndSwitchActiveItem(int32 InSlotIndex);

	UFUNCTION()
	void HandleEquipItem(int32 InSlotIndex);
	
	UFUNCTION()
	void OnEquipNewItem();
	
	UFUNCTION()
	bool ApplyEquipEffectsAndPlayMontages();
//~ End Inventory | ItemSwitch
	
//~ Begin Inventory | Disabled
public:
	
	UFUNCTION(Category = "Inventory | Disabled", BlueprintCallable, meta = (KeyWords = "IsInventoryDisabled"))
	bool IsInventoryDisabled() const { return bInventoryDisabled; }
	
	UFUNCTION(Category = "Inventory | Disabled", BlueprintCallable)
	void UpdateInventoryDisabledState();
	
protected:
	
	UFUNCTION(Category = "Inventory | Disabled", BlueprintCallable)
	void Local_SetInventoryDisabled(const bool bNewState);
	
	UPROPERTY(BlueprintGetter = "IsInventoryDisabled", BlueprintSetter = "Local_SetInventoryDisabled")
	bool bInventoryDisabled;
//~ End Inventory | Disabled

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

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void PlayCharacterMontages_Replicated(bool bPredictIfOwner, const FCharacterMontageData& InMontageData, float InTimeMul = 1.0f, float InStartTime = 0.0f, float InCameraShakeScale = 1.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	void PlayCharacterMontages_Local(const FCharacterMontageData& InMontageData, float InTimeMul = 1.0f, float InStartTime = 0.0f, float InCameraShakeScale = 1.0f);
	
	UFUNCTION(Category = "Animation", BlueprintCallable, NetMulticast, UnReliable)
	void NetMulticast_PlayCharacterMontages(bool bSkipForOwner, const FCharacterMontageData& InMontageData, float InTimeMul = 1.0f, float InStartTime = 0.0f, float InCameraShakeScale = 1.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void StopCharacterMontages_Replicated(bool bPredictIfOwner, const FCharacterMontageData& InMontageData, float InBlendOutTime = 0.25f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	void StopCharacterMontages_Local(const FCharacterMontageData& InMontageData, float InBlendOutTime = 0.25f);
	
	UFUNCTION(Category = "Animation", BlueprintCallable, NetMulticast, UnReliable)
	void NetMulticast_StopCharacterMontages(bool bSkipForOwner, const FCharacterMontageData& InMontageData, float InBlendOutTime = 0.25f);
	
	UFUNCTION(Category = "Animation", BlueprintCallable)
	void PlayHolsterCharacterMontages_Replicated(bool bPredictIfOwner);
	
	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	void PlayHolsterCharacterMontages_Local();
	
	UFUNCTION(Category = "Animation", BlueprintCallable, NetMulticast, UnReliable)
	void NetMulticast_PlayHolsterCharacterMontages(bool bSkipForOwner);

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void UpdateLocalThirdPersonAnimationState();

protected:
	
	UPROPERTY(Category = "Animation", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDAnimInstance_Item> ItemAnimInstanceClass;
//~ End Animation
	
//~ Begin Firearm
public:
	virtual FVector GetShootLocation() const override; // UIDASC_Base
	virtual FRotator GetShootRotation() const override; // UIDASC_Base
	virtual const FFirearmData& GetRelevantFirearmData() const override; // UIDASC_Base
	virtual void GetActiveFirearmAmmo(int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) override; // UIDASC_Base
	virtual void SetActiveFirearmAmmo(const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp = true) override; // UIDASC_Base
	virtual float GetCurrentFirearmSpread(const bool bWithLastTimeShootAdditive) const override; // UIDASC_Base
protected:
	virtual void OnShoot() override; // UIDASC_Base
	virtual void OnCurrentAmmoDepleted() override; // UIDASC_Base
//~ End Firearm
	
//~ Begin Melee
public:
	
	UFUNCTION(Category = "Melee", BlueprintCallable)
	const FMeleeData& GetRelevantMeleeData() const;

protected:
	
	UPROPERTY(Category = "Melee", EditAnywhere, BlueprintReadWrite)
	FMeleeData StaticMeleeData;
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

//~ Begin Cached
public:

	UFUNCTION(Category = "Cached", BlueprintCallable)
	class AIDCharacter_Base* GetOwnerCharacter() const { return OwnerCharacter; }

protected:
	
	UPROPERTY(Transient)
	TObjectPtr<class AIDCharacter_Base> OwnerCharacter;
//~ End Cached
};
