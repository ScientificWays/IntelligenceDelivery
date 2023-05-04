// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/AbilitySystem/IDASC_Base.h"

#include "Animation/Types_Animation.h"

#include "IDASC_Character.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDropItemSignature, const FInventoryItem&, InItem);

USTRUCT(BlueprintType)
struct FCharacterMontageData_Replicated
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Montage, EditAnywhere, BlueprintReadWrite)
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
};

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
	
//~ Begin Replication
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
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
	
	UPROPERTY(Category = "Info", BlueprintAssignable)
	FDefaultEventSignature OnUpdateRelevantItemArrayDelegate;

protected:

	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	int32 MaxRelevantItemNum;

	UPROPERTY()
	TArray<FName> RelevantItemArray;
//~ End Info

//~ Begin Attributes
protected:
	virtual void OnHealthChanged(const FOnAttributeChangeData& InData) override; // UIDASC_Base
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
	
//~ Begin Damage
protected:
	virtual void PostReceiveDamage(const bool bBlocked, float InDamage, const TSubclassOf<UDamageType>& InDamageTypeClass, AController* InInstigator, AActor* InSource) override; // UIDASC_Base
//~ End Damage

//~ Begin ViewTarget
public:
	void NotifyBecomeViewTarget(APlayerController* InPlayerController) override; // UIDASC_Base
	void NotifyEndViewTarget(APlayerController* InPlayerController) override; // UIDASC_Base
//~ End ViewTarget

//~ Begin Inventory
public:

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	void SetInventoryDisable(const bool bNewState);

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	void InitInventoryData(int32 InSlotNum);
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	const FInventoryData& GetInventoryData() const { return InventoryData; }
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	const FInventorySlot& GetSlotDataBySlotIndex(int32 InIndex) const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	const FInventorySlot& GetSlotDataBySlotType(ESlotType InType) const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	const FInventoryItem& GetItemBySlotIndex(int32 InIndex) const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	const FInventoryItem& GetItemBySlotType(ESlotType InType) const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	const FItemCache& GetItemCacheBySlotIndex(int32 InIndex) const;

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	const FItemCache& GetItemCacheBySlotType(ESlotType InType) const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	UStaticMeshComponent* GetInactiveItemMeshBySlotIndex(int32 InIndex) const;

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	class UFirstPersonMeshComponent* GetFirstPersonActiveItemMesh() const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	USkeletalMeshComponent* GetThirdPersonActiveItemMesh() const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	class UIDAnimInstance_Item* GetFirstPersonActiveItemAnimInstance() const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	class UIDAnimInstance_Item* GetThirdPersonActiveItemAnimInstance() const;

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	void SetInventoryItem(ESlotType InSlotType, const FInventoryItem& InNewItem);

	UFUNCTION(Category = "Inventory", BlueprintCallable, BlueprintPure)
	void GetConsumableCharges(ESlotType InSlotType, int32& OutCharges, int32& OutMaxCharges);

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	void SetConsumableCharges(ESlotType InSlotType, const bool bOverride, int32 InCharges);
	
	UFUNCTION(Category = "Inventory", BlueprintCallable, BlueprintPure)
	void GetPlaceableCharges(ESlotType InSlotType, int32& OutCharges, int32& OutMaxCharges);

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	void SetPlaceableCharges(ESlotType InSlotType, const bool bOverride, int32 InCharges);
	
	UFUNCTION(Server, Unreliable)
	void ServerTryGiveItem(const FInventoryItem& InNewItem);

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	bool TryGiveItem(const FInventoryItem& InNewItem);

	UFUNCTION(Server, Unreliable)
	void ServerTryDropItem(ESlotType InSlotType);

	UFUNCTION(Category = "Inventory", BlueprintCallable, BlueprintAuthorityOnly)
	void TryDropItem(ESlotType InSlotType);
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	void RemoveAllItems(const bool bDrop);

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	void TryUpdateInventoryWidget(int32 InTargetSlotIndex = -1);
	
	UPROPERTY(Category = "Inventory", BlueprintAssignable)
	FOnDropItemSignature OnDropItemDelegate;

protected:
	void CreateFirstPersonActiveItemMeshComponent(TObjectPtr<class UFirstPersonMeshComponent>& InMeshComponent);
	void CreateThirdPersonActiveItemMeshComponent(TObjectPtr<USkeletalMeshComponent>& InMeshComponent);
	void CreateIncativeItemMeshComponent(TObjectPtr<UStaticMeshComponent>& InMeshComponent);

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	void UpdateLocalInventoryData();

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	void UpdateItemCache(int32 InSlotIndex);
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	void UpdateFirstThirdPersonActiveItemMesh();
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	void UpdateThirdPersonInactiveItemMesh(int32 InSlotIndex);

	UPROPERTY(Category = "Inventory", EditDefaultsOnly, BlueprintReadOnly)
	EInventoryType InventoryType; // TODO: support for this
	
	UPROPERTY()
	bool bInventoryLock;

	UPROPERTY(ReplicatedUsing = OnRep_InventoryData)
	FInventoryData InventoryData;

	FTimerHandle HolsterDelayHandle;

	UFUNCTION()
	virtual void OnRep_InventoryData();
//~ End Inventory

//~ Begin ItemSwitch
public:
	
	UFUNCTION(Category = "ItemSwitch", BlueprintCallable)
	bool TrySwitchToValidItem();
	
	UFUNCTION(Category = "ItemSwitch", BlueprintCallable)
	bool TrySwitchToItemBySlotIndex(int32 InSlotIndex);
	
	UFUNCTION(Category = "ItemSwitch", BlueprintCallable)
	bool TrySwitchToItemBySlotType(ESlotType InSlotType);
	
	UFUNCTION(Category = "ItemSwitch", BlueprintCallable)
	bool TrySwitchToItemByItemType(EItemType InItemType);
	
	UFUNCTION(Category = "ItemSwitch", BlueprintCallable)
	bool TrySwitchItemScroll(const bool bScrollUp);
	
	UPROPERTY(Category = "ItemSwitch", BlueprintAssignable)
	FDefaultEventSignature OnSwitchActiveItemDelegate;

	virtual void InputItemSwitchScroll(const FInputActionInstance& InActionInstance);
	virtual void InputItemSwitchDirect(const FInputActionInstance& InActionInstance);
protected:
	
	UFUNCTION()
	bool HolsterActiveItemAndRequestSwitch(int32 InSlotIndex);
	
	UFUNCTION(Server, Unreliable)
	void ServerHolsterAndSwitchActiveItem(int32 InSlotIndex);

	UFUNCTION()
	void ServerSwitchActiveItem(int32 InSlotIndex);
	
	UFUNCTION(/*Category = "Inventory", BlueprintCallable*/)
	void OnSwitchActiveItem(int32 ToSlotIndex, int32 FromSlotIndex);
//~ End ItemSwitch

//~ Begin Aim
protected:

	UFUNCTION(Category = "Aim", BlueprintCallable)
	void EnableCameraAimModifierIfLocal();

	UFUNCTION(Category = "Aim", BlueprintCallable)
	void DisableCameraAimModifierIfLocal();
	
	UPROPERTY(Category = "Aim", BlueprintReadOnly)
	bool bCameraAimModifierEnabled;
//~ End Aim

//~ Begin Scope
public:

	UFUNCTION(Category = "Scope", BlueprintCallable)
	void UpdateScopeMaterialState();

protected:

	UFUNCTION(Category = "Scope", BlueprintCallable)
	void InitScopeSceneCaptureComponent();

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
	void TryPlayAnimation(int32 InSlotIndex, const FCharacterMontageData_Replicated& InReplicatedData);

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void TryStopActiveAnimation(int32 InSlotIndex, float InBlendOutTime = 0.25f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	void TryClearReplicatedAnimationSlot(int32 InSlotIndex);

protected:
	
	UFUNCTION(NetMulticast, Unreliable, BlueprintCosmetic)
	void MulticastPlayAnimation(int32 InSlotIndex, const FCharacterMontageData_Replicated& InReplicatedData);

	UFUNCTION(NetMulticast, Unreliable, BlueprintCosmetic)
	void MulticastStopAnimation(int32 InSlotIndex, float InBlendOutTime);

	virtual float PlayReplicatedAnimation(const FCharacterMontageData_Replicated& InReplicatedData);
	virtual void StopReplicatedAnimation(const FCharacterMontageData_Replicated& InReplicatedData, float InBlendOutTime);
	
	UPROPERTY(Category = "Animation", EditAnywhere, BlueprintReadOnly)
	TSubclassOf<class UIDAnimInstance_Item> ItemAnimInstanceClass;

	UPROPERTY(Category = "Animation", BlueprintReadOnly)
	TMap<int32, FCharacterMontageSlotData> ReplicatedAnimationSlotMap;
//~ End Animation
	
//~ Begin Firearm
public:
	const FFirearmData& GetRelevantFirearmData() const override; // UIDASC_Base
	void GetActiveFirearmAmmo(int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) override; // UIDASC_Base
	void SetActiveFirearmAmmo(const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo) override; // UIDASC_Base
	float GetCurrentFirearmSpread(const bool bWithLastTimeShootAdditive) const override; // UIDASC_Base
	
	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintPure)
	void GetFirearmAmmoBySlotIndex(int32 InIndex, int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo);

	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintPure)
	void GetFirearmAmmoBySlotType(ESlotType InType, int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo);
	
	UFUNCTION(Category = "Firearm", BlueprintCallable)
	void SetFirearmAmmoBySlotIndex(int32 InIndex, const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo);

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	void SetFirearmAmmoBySlotType(ESlotType InType, const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo);
	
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

	UPROPERTY()
	TObjectPtr<class AIDCharacter_Base> OwnerCharacter;
//~ End Cached

//~ Begin Tags
public:
	FGameplayTag AbilityItemTag;
	FGameplayTag BlockActivationItemTag;
	FGameplayTag AimingTag;
	FGameplayTag ReloadingTag;
	FGameplayTag FlashlightOnTag;
//~ End Tags
};
