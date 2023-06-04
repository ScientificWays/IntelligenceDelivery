// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

#include "GAS/IDASC_Base.h"

#include "IDASC_Character.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDropItemSignature, const FInventoryItem&, InItem);

/*USTRUCT(BlueprintType)
struct FCharacterMontageData_Replicated
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	FCharacterMontageData MontageData;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	float TimeMul = 1.0f;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	float StartTime = 0.0f;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	float FirstPersonCameraShakeScale = 1.0f;
};

USTRUCT(BlueprintType)
struct FCharacterMontageSlotData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Montage, EditAnywhere, BlueprintReadWrite)
	FCharacterMontageData_Replicated AnimationData;

	UPROPERTY(Category = Time, EditAnywhere, BlueprintReadWrite)
	FTimerHandle AutoRemoveHandle;

	FCharacterMontageSlotData(const FCharacterMontageData_Replicated& InReplicatedData = FCharacterMontageData_Replicated(), const FTimerHandle& InAutoRemoveHandle = FTimerHandle()) : AnimationData(InReplicatedData), AutoRemoveHandle(InAutoRemoveHandle) {}
};*/

USTRUCT(BlueprintType)
struct FAheadObstacleData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	bool bObstacleFound;

	UPROPERTY(BlueprintReadWrite)
	FVector OutDirectionToObstacle;

	UPROPERTY(BlueprintReadWrite)
	FVector OutClingedClawsLocation;

	UPROPERTY(BlueprintReadWrite)
	FVector OutClingedCharacterLocation;

	UPROPERTY(BlueprintReadWrite)
	float OutClearanceAboveObstacle;

	UPROPERTY(BlueprintReadWrite)
	bool bHasCloseWallOnFoundLedge;

	UPROPERTY(BlueprintReadWrite)
	FVector OutStandOnCharacterLocation;

	UPROPERTY(BlueprintReadWrite)
	bool bLedgeDepthLessCapsuleRadius;

	UPROPERTY(BlueprintReadWrite)
	float OutClingedCharacterToGroundDistance;
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDASC_Character : public UIDASC_Base
{
	GENERATED_BODY()

public:

	UIDASC_Character();

	//void NetMulticast_InvokeGameplayCueExecuted_WithParams_Implementation(const FGameplayTag GameplayCueTag, FPredictionKey PredictionKey, FGameplayCueParameters GameplayCueParameters) override;

//~ Begin Replication
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
public:
	virtual void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) override; // UAbilitySystemComponent
protected:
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

	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	int32 MaxRelevantItemNum;

	UPROPERTY()
	TArray<FName> RelevantItemArray;
//~ End Info

//~ Begin Attributes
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
	virtual void OnAimTagCharged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void OnMeleeBlockingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
//~ End Tags

//~ Begin Damage
protected:
	virtual void PostReceiveDamage(const bool bBlocked, float InDamage, const TSubclassOf<UDamageType>& InDamageTypeClass, AController* InInstigator, AActor* InSource) override; // UIDASC_Base
//~ End Damage

//~ Begin ViewTarget
public:
	void NotifyBecomeViewTarget(APlayerController* InPlayerController) override; // UIDASC_Base
	void NotifyEndViewTarget(APlayerController* InPlayerController) override; // UIDASC_Base
//~ End ViewTarget

//~ Begin Inventory | Common
public:

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	bool IsInventoryBased() const { return bInventoryBased; }
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	bool IsDelayedInventoryInitialize() const { return bDelayedInventoryInitialize; }

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void InitializeInventoryData();

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	const FInventoryData& GetInventoryData() const { return InventoryData; }
	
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
	UStaticMeshComponent* GetInactiveItemMeshBySlotIndex(int32 InIndex) const;

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	class UFirstPersonMeshComponent* GetFirstPersonActiveItemMesh() const;
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	USkeletalMeshComponent* GetThirdPersonActiveItemMesh() const;
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	class UIDAnimInstance_Item* GetFirstPersonActiveItemAnimInstance() const;
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	class UIDAnimInstance_Item* GetThirdPersonActiveItemAnimInstance() const;
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void SetInventoryItemBySlotType(ESlotType InSlotType, const FInventoryItem& InNewItem);
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void SetInventoryItemBySlotIndex(int32 InSlotIndex, const FInventoryItem& InNewItem);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, BlueprintPure)
	void GetConsumableCharges(ESlotType InSlotType, int32& OutCharges, int32& OutMaxCharges);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void SetConsumableCharges(ESlotType InSlotType, const bool bOverride, int32 InCharges);
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, BlueprintPure)
	void GetPlaceableCharges(ESlotType InSlotType, int32& OutCharges, int32& OutMaxCharges);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void SetPlaceableCharges(ESlotType InSlotType, const bool bOverride, int32 InCharges);
	
	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, BlueprintPure)
	bool CanPickUpItem(const FInventoryItem& InNewItem, int32 InTargetSlotIndex = -1) const;

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	bool TryGiveItem(const FInventoryItem& InNewItem);
	
	UFUNCTION(Server, Unreliable)
	void ServerTryGiveItem(const FInventoryItem& InNewItem);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable, BlueprintAuthorityOnly)
	void TryDropItem(ESlotType InSlotType);
	
	UFUNCTION(Server, Unreliable)
	void ServerTryDropItem(ESlotType InSlotType);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void RemoveAllItems(const bool bDrop);

	UFUNCTION(Category = "Inventory | Common", BlueprintCallable)
	void TryUpdateInventoryWidget(int32 InTargetSlotIndex = -1);
	
	UPROPERTY(Category = "Inventory | Common", BlueprintAssignable)
	FOnDropItemSignature OnDropItemDelegate;

	UPROPERTY(Category = "Inventory | Common", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> InventoryDisableEffectClass;
	
	UPROPERTY(Category = "Inventory | Common", EditDefaultsOnly, BlueprintReadOnly)
	bool bInventoryBased;
	
	UPROPERTY(Category = "Inventory | Common", EditDefaultsOnly, BlueprintReadOnly)
	bool bDelayedInventoryInitialize;

	UPROPERTY(Category = "Inventory | Common", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bInventoryBased"))
	EInventoryType InventoryType; // TODO: support for this
	
	UPROPERTY(Category = "Inventory | Common", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bInventoryBased"))
	int32 InventorySlotNum;

	// Array index is used as slot
	UPROPERTY(Category = "Inventory | Common", EditDefaultsOnly, meta = (EditCondition = "bInventoryBased"))
	TArray<FName> InitialItemArray;

protected:
	
	UPROPERTY(ReplicatedUsing = "OnRep_InventoryData")
	FInventoryData InventoryData;

	FActiveGameplayEffectHandle InventoryDisableEffectHandle;

	FTimerHandle HolsterDelayHandle;

	UFUNCTION()
	virtual void OnRep_InventoryData();
//~ End Inventory | Common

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

	virtual void UpdateLocalAimingState();
	virtual void UpdateLocalBlockingState();
//~ End Inventory | Cache

//~ Begin Inventory | ItemSwitch
public:
	
	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable)
	bool TrySwitchToValidItem();
	
	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable)
	bool TrySwitchToItemBySlotIndex(int32 InSlotIndex);
	
	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable)
	bool TrySwitchToItemBySlotType(ESlotType InSlotType);
	
	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable)
	bool TrySwitchToItemByItemType(EItemType InItemType);
	
	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable)
	bool TrySwitchItemScroll(const bool bScrollUp);

	UFUNCTION(Category = "Inventory | ItemSwitch", BlueprintCallable)
	bool CanHolsterActiveItemAndRequestSwitch(int32 InSlotIndex);
	
	UPROPERTY(Category = "Inventory | ItemSwitch", BlueprintAssignable)
	FDefaultEventSignature OnEquipNewItemDelegate;

	virtual void InputItemSwitchScroll(const FInputActionInstance& InActionInstance);
	virtual void InputItemSwitchDirect(const FInputActionInstance& InActionInstance);
protected:
	
	UFUNCTION()
	bool HolsterActiveItemAndRequestSwitch(int32 InSlotIndex);
	
	UFUNCTION(Server, Unreliable)
	void ServerHolsterAndSwitchActiveItem(int32 InSlotIndex);

	UFUNCTION()
	void HandleEquipItem(int32 InSlotIndex);
	
	UFUNCTION()
	void OnEquipNewItem();
	
	UFUNCTION()
	bool ApplyEquipEffectsAndPlayMontages();
//~ End Inventory | ItemSwitch
	
//~ Begin Inventory | Disabled
public:
	
	UFUNCTION(Category = "Inventory | Disabled", BlueprintCallable)
	void UpdateInventoryDisabledState();
	
	UFUNCTION(Category = "Inventory | Disabled", BlueprintCallable)
	void SetInventoryDisabled(const bool bNewState);
	
protected:

	UPROPERTY(ReplicatedUsing = "OnRep_InventoryDisabled")
	bool bInventoryDisabled;

	UFUNCTION()
	virtual void OnRep_InventoryDisabled();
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

	UPROPERTY(Category = "Scope", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTextureRenderTarget2D> ScopeRenderTarget;
//~ End Scope
	
//~ Begin Animation
public:

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void PlayCharacterMontages_Replicated(bool bPredictIfOwner, const FCharacterMontageData& InMontageData, float InTimeMul = 1.0f, float InStartTime = 0.0f, float InCameraShakeScale = 1.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	void PlayCharacterMontages_Local(const FCharacterMontageData& InMontageData, float InTimeMul = 1.0f, float InStartTime = 0.0f, float InCameraShakeScale = 1.0f);
	
	UFUNCTION(Category = "Animation", NetMulticast, Unreliable, BlueprintCallable)
	void NetMulticast_PlayCharacterMontages(bool bSkipForOwner, const FCharacterMontageData& InMontageData, float InTimeMul = 1.0f, float InStartTime = 0.0f, float InCameraShakeScale = 1.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void StopCharacterMontages_Replicated(bool bPredictIfOwner, const FCharacterMontageData& InMontageData, float InBlendOutTime = 0.25f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	void StopCharacterMontages_Local(const FCharacterMontageData& InMontageData, float InBlendOutTime = 0.25f);
	
	UFUNCTION(Category = "Animation", NetMulticast, Unreliable, BlueprintCallable)
	void NetMulticast_StopCharacterMontages(bool bSkipForOwner, const FCharacterMontageData& InMontageData, float InBlendOutTime = 0.25f);

protected:
	void InitializeDefaultStaticAnimationData();
	
	UPROPERTY(Category = "Animation", EditDefaultsOnly, BlueprintReadOnly)
	FFirstPersonStaticAnimationData DefaultFirstPersonStaticAnimationData;
	
	UPROPERTY(Category = "Animation", EditDefaultsOnly, BlueprintReadOnly)
	FThirdPersonStaticAnimationData DefaultThirdPersonStaticAnimationData;
	
	UPROPERTY(Category = "Animation", EditAnywhere, BlueprintReadOnly)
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
	
	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintPure)
	void GetFirearmAmmoBySlotIndex(int32 InIndex, int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo);

	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintPure)
	void GetFirearmAmmoBySlotType(ESlotType InType, int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo);
	
	UFUNCTION(Category = "Firearm", BlueprintCallable)
	void SetFirearmAmmoBySlotIndex(int32 InIndex, const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp = true);

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	void SetFirearmAmmoBySlotType(ESlotType InType, const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp = true);
	
	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintPure, meta = (AutoCreateRefTerm = "InSlotTypeFilterSet, InSlotIndexFilterSet"))
	bool HasFullFirearmAmmo(const TSet<ESlotType>& InSlotTypeFilterSet, const TSet<int32>& InSlotIndexFilterSet);
	
	UFUNCTION(Category = "Firearm", BlueprintCallable, meta = (AutoCreateRefTerm = "InSlotTypeFilterSet, InSlotIndexFilterSet"))
	void RefillFirearmAmmo(const TSet<ESlotType>& InSlotTypeFilterSet, const TSet<int32>& InSlotIndexFilterSet, const float InReservePercentage = 1.0f);
	
protected:
	void OnShoot() override; // UIDASC_Base
//~ End Firearm
	
//~ Begin Tracers
public:
	FVector GetTracerShootMuzzleFlashLocation() const override; // UIDASC_Base
//~ End Tracers

//~ Begin Abilities
protected:
	FGameplayAbilitySpecHandle ShoveAbilityHandle;
//~ End Abilities
	
//~ Begin Flashlight
public:

	UFUNCTION(Category = "Flashlight", BlueprintCallable)
	bool IsFlashlightOn() const { return bFlashlightOn; }

protected:
	virtual void OnFlashlightOnTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void UpdateFlashlightAttachment();

	UFUNCTION()
	virtual void OnFlashligtOn();

	UFUNCTION()
	virtual void OnFlashligtOff();

	UPROPERTY()
	bool bFlashlightOn;
//~ End Flashlight

//~ Begin Ladder
public:
	bool TryActivateLadderAbility();
	bool TryCancelLadderAbility();
protected:
	FGameplayAbilitySpecHandle LadderAbilityHandle;
//~ End Ladder

//~ Begin Cling
public:

	UFUNCTION(Category = "Cling", BlueprintCallable)
	bool CanCling(float InCharacterToClingedClawsHeight, float InMaxDistanceToBringOnPlace, FAheadObstacleData& OutAheadObstacleData);

	UFUNCTION(Category = "Cling", BlueprintCallable)
	bool CanClimb(float InCharacterToClingedClawsHeight, float InMaxDistanceToBringOnPlace, bool& bNeedCrouchAfterCling, FAheadObstacleData& OutAheadObstacleData);

	//UFUNCTION(BlueprintCallable)
	//bool CanClimbOver(float InCharacterToClingedClawsHeight, FAheadObstacleData& OutAheadObstacleData);

protected:

	// @return true, if found obstacle close ahead
	// @return false, if haven't obstacle close ahead
	UFUNCTION()
	bool GetAheadObstacleData(float InCharacterToClingedClawsHeight, FAheadObstacleData& OutAheadObstacleData);

#if WITH_EDITORONLY_DATA
	UPROPERTY(Category = "Cling", EditDefaultsOnly)
	bool bDrawClingDebug;
#endif // WITH_EDITORONLY_DATA
//~ End Cling
	
//~ Begin Cached
public:

	UFUNCTION(Category = "Cached", BlueprintCallable)
	class AIDCharacter_Base* GetOwnerCharacter() const { return OwnerCharacter; }

protected:
	
	UPROPERTY(Transient)
	TObjectPtr<class AIDCharacter_Base> OwnerCharacter;
//~ End Cached
};
