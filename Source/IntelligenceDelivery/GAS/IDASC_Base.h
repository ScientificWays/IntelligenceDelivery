// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Inventory.h"

#include "Framework/Types_Teams.h"
#include "Framework/Types_Delegates.h"

#include "IDASC_Base.generated.h"

USTRUCT(BlueprintType)
struct FReceiveDamageData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	FVector Direction;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	FHitResult HitResult;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	TSubclassOf<UDamageType> DamageTypeClass;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	TObjectPtr<AController> Instigator;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	TObjectPtr<AActor> Source;
};

USTRUCT(BlueprintType)
struct FReceiveShoveData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	FVector Direction;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	FHitResult HitResult;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	TSubclassOf<UGameplayEffect> StumbleEffectClass;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	TObjectPtr<class UIDASC_Character> ShovingASC;
};

USTRUCT(BlueprintType)
struct FSpawnedFromPreviewActorsData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Data", BlueprintReadWrite)
	TObjectPtr<UClass> ActorClass;

	UPROPERTY(Category = "Data", BlueprintReadWrite)
	TArray<TObjectPtr<AActor>> ActorArray;

	FORCEINLINE bool operator==(const FSpawnedFromPreviewActorsData& InOther) const { return ActorClass == InOther.ActorClass; }
	FORCEINLINE bool operator!=(const FSpawnedFromPreviewActorsData& InOther) const { return !(*this == InOther); }

	FSpawnedFromPreviewActorsData(UClass* InActorClass = nullptr, TArray<TObjectPtr<AActor>> InActorArray = {}) : ActorClass(InActorClass), ActorArray(InActorArray) {}

	static FSpawnedFromPreviewActorsData Invalid;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDamageEventSignature, float, InDamage, const FReceiveDamageData&, InData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FShoveEventSignature, float, InDuration, const FReceiveShoveData&, InData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInputEventSignature, int32, InInputID);

/**
 * 
 */
UCLASS(Abstract, Blueprintable)
class INTELLIGENCEDELIVERY_API UIDASC_Base : public UAbilitySystemComponent
{
	GENERATED_BODY()
	
public:

	UIDASC_Base();
	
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
	virtual void OnPlayerControllerSet() override; // UAbilitySystemComponent
	virtual void OnRegister() override; // UActorComponent
	virtual void BeginPlay() override; // UActorComponent
	virtual bool GetShouldTick() const override; // UGameplayTasksComponent
	virtual void TickComponent(float InDeltaSeconds, ELevelTick InTickType, FActorComponentTickFunction* InThisTickFunction) override; // UActorComponent
//~ End Initialize
	
//~ Begin Team
public:
	virtual const FTeamIdentity& GetTeamIdentity() const { return FTeamIdentity::None; }
//~ End Team
	
//~ Begin Info
public:
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual const FText& GetOwnerPawnDisplayName() const;
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	bool IsAlive() const;
//~ End Info

//~ Begin GameplayCue
public:
	
	UFUNCTION(Category = "GameplayCue", BlueprintCallable)
	void ExecuteIDGameplayCue(const FGameplayTag InGameplayCueTag, const FGameplayCueParameters& InGameplayCueParameters);

protected:

	UFUNCTION(NetMulticast, UnReliable)
	void NetMulticast_ExecuteIDGameplayCue(const FGameplayTag InGameplayCueTag, const FGameplayCueParameters& InGameplayCueParameters);
//~ End GameplayCue

//~ Begin Attributes
public:
	template<class T>
	const T* GetAttributeSet() const { return Cast<const T>(InitializedAttributeSet); }
	
	UFUNCTION(Category = "Attributes", BlueprintCallable, meta = (KeyWords = "CurrentHealth"))
	float GetHealth() const { return CachedHealth; }
	
	UFUNCTION(Category = "Attributes", BlueprintCallable)
	float GetMaxHealth() const { return CachedMaxHealth; }
	
	UFUNCTION(Category = "Attributes", BlueprintCallable)
	bool IsFullHealth() const;
	
	UFUNCTION(Category = "Attributes", BlueprintCallable)
	void AddHealth(float InHealth);
	
	UFUNCTION(Category = "Attributes", BlueprintCallable)
	void SetHealth(float InHealth);
	
protected:
	virtual void OnHealthChanged(const FOnAttributeChangeData& InData);
	virtual void OnMaxHealthChanged(const FOnAttributeChangeData& InData);

	void ApplySpawnEffect();

	UPROPERTY(Category = "Attributes", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDAttributeSet_Base> AttributeSetClass;
	
	UPROPERTY(Category = "Attributes", BlueprintReadOnly, EditAnywhere)
	TSubclassOf<UGameplayEffect> SpawnEffectClass;

	FDelegateHandle HealthChangedDelegateHandle;
	FDelegateHandle MaxHealthChangedDelegateHandle;
private:
	float CachedHealth;
	float CachedMaxHealth;

	UPROPERTY()
	TObjectPtr<const UAttributeSet> InitializedAttributeSet;
//~ End Attributes
	
//~ Begin Tags
protected:
	virtual void OnStumbledTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void OnInvisibleTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void UpdateLocalInvisibleState();
//~ End Tags
	
//~ Begin Damage
public:

	UFUNCTION(Category = "Damage", BlueprintCallable)
	TSubclassOf<UDamageType> GetLastHitByDamageType() const { return LastHitByDamageType; }
	
	UPROPERTY(Category = "Damage", BlueprintAssignable)
	FDamageEventSignature OnDamageTaken;

	UPROPERTY(Category = "Damage", BlueprintAssignable)
	FDamageEventSignature OnDamageBlocked;

	UPROPERTY(Category = "Damage", BlueprintAssignable)
	FDamageEventSignature OnDamageEvaded;
	
	bool ReceiveDamage(float InDamage, const FReceiveDamageData& InData);
protected:
	FORCEINLINE bool ShouldIgnoreAnyAttackFrom(AController* InInstigator) const;
	FORCEINLINE bool TryIgnoreDamage(float& InOutAdjustedDamage, const FReceiveDamageData& InData);
	FORCEINLINE bool TryBlockDamage(float& InOutAdjustedDamage, const FReceiveDamageData& InData);
	FORCEINLINE bool TryEvadeDamage(float& InOutAdjustedDamage, const FReceiveDamageData& InData);
	FORCEINLINE bool TryTakeDamage(float InDamage, const FReceiveDamageData& InData);

	virtual void PostBlockDamage(float InDamage, const FReceiveDamageData& InData) {}
	virtual void PostEvadeDamage(float InDamage, const FReceiveDamageData& InData) {}
	virtual void PostTakeDamage(float InDamage, const FReceiveDamageData& InData) {}

	/**
	 *	Here you can adjust incoming damage before any effects applied.
	 *	Important! Default implementation handles Game State's BP_GetTeamDamageMultiplier() and BP_GetBoneDamageMultiplier().
	 *	If you don't want to skip these, add call to parent function.
	 *	@param	InDamage				Incoming damage
	 *	@param	InData					Various damage data
	 *	@return	Adjusted damage
	 */
	UFUNCTION(Category = "Damage", BlueprintNativeEvent, meta = (DisplayName = "AdjustIncomingDamage", KeyWords = "AdjustDamage, AdjustTakenDamage"))
	float BP_AdjustIncomingDamage(float InDamage, const struct FReceiveDamageData& InData) const;

	UPROPERTY(Category = "Damage", BlueprintReadOnly, EditAnywhere)
	float ExplosionStumbleMinDuration;

	UPROPERTY()
	TSubclassOf<UDamageType> LastHitByDamageType;
//~ End Damage
	
//~ Begin Shove
public:
	
	UPROPERTY(Category = "Shove", BlueprintAssignable)
	FShoveEventSignature OnShoveTaken;

	UPROPERTY(Category = "Shove", BlueprintAssignable)
	FShoveEventSignature OnShoveBlocked;

	UPROPERTY(Category = "Shove", BlueprintAssignable)
	FShoveEventSignature OnShoveEvaded;

	bool ReceiveShove(float InDuration, const FReceiveShoveData& InData);
protected:
	FORCEINLINE bool TryIgnoreShove(float& InOutAdjustedDuration, const FReceiveShoveData& InData);
	FORCEINLINE bool TryBlockShove(float& InOutAdjustedDuration, const FReceiveShoveData& InData);
	FORCEINLINE bool TryEvadeShove(float& InOutAdjustedDuration, const FReceiveShoveData& InData);
	FORCEINLINE bool TryTakeShove(float InDuration, const FReceiveShoveData& InData);

	virtual void PostBlockShove(float InStumbleDuration, const FReceiveShoveData& InData) {}
	virtual void PostEvadeShove(float InStumbleDuration, const FReceiveShoveData& InData) {}
	virtual void PostTakeShove(float InStumbleDuration, const FReceiveShoveData& InData) {}

	/**
	 *	Here you can adjust incoming shove stumble duration before any effects applied.
	 *	Default implementation does nothing - only returns back InDuration.
	 *	@param	InDuration				Incoming stumble duration
	 *	@param	InData					Various shove data
	 *	@return	Adjusted stumble duration
	 */
	UFUNCTION(Category = "Shove", BlueprintNativeEvent, meta = (DisplayName = "AdjustIncomingStumbleDuration", KeyWords = "AdjustStumbleDuration, AdjustTakenStumbleDuration"))
	float BP_AdjustIncomingStumbleDuration(float InDuration, const struct FReceiveShoveData& InData) const;
//~ End Shove

//~ Begin Death
public:

	UPROPERTY(Category = "Damage", BlueprintAssignable)
	FDefaultEventSignature OnDiedDelegate;
//~ End Death

//~ Begin ViewTarget
public:
	virtual void NotifyOwnerBecomeViewTarget(APlayerController* InPlayerController) {}
	virtual void NotifyOwnerEndViewTarget(APlayerController* InPlayerController) {}
//~ End ViewTarget

//~ Begin Animation
public:
	
	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	virtual void PlayFirearmShootMontages_Local();
//~ End Animation

//~ Begin Firearm
public:

	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetRelevantFirearmAsset"))
	const UFirearmDataAsset* BP_GetRelevantFirearmAsset() const;

	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintPure, BlueprintNativeEvent, meta = (DisplayName = "GetFirearmAmmo"))
	int32 BP_GetFirearmAmmo() const;

	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintPure, BlueprintNativeEvent, meta = (DisplayName = "GetFirearmMaxAmmo"))
	int32 BP_GetFirearmMaxAmmo() const;

	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "AddFirearmAmmo", KeyWords = "SetFirearmAmmo"))
	void BP_AddFirearmAmmo(int32 InAmmo, const bool bInOverride = false);

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	virtual bool CanShoot() const;

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	float GetLastShootTime() const { return LastShootTime; }
	
	UFUNCTION(Category = "Firearm", BlueprintCallable)
	virtual FVector GetShootLocation() const;
	
	UFUNCTION(Category = "Firearm", BlueprintCallable)
	virtual FRotator GetShootRotation() const;
	
	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetFirearmSpread"))
	float BP_GetFirearmSpread(const bool bInWithLastTimeShootAdditive) const;

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	virtual void HandlePostShoot();

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	void HandleFirearmAmmoDepleted();

	UPROPERTY(Category = "Firearm", BlueprintAssignable)
	FDefaultEventSignature OnShootDelegate;

	UPROPERTY(Category = "Firearm", BlueprintAssignable)
	FDefaultEventSignature OnFirearmAmmoDepletedDelegate;

protected:

	UFUNCTION(Category = "Firearm", BlueprintNativeEvent, meta = (DisplayName = "FirearmAmmoDepleted"))
	void BP_FirearmAmmoDepleted();

	UPROPERTY()
	float LastShootTime;
//~ End Firearm
	
//~ Begin Tracers
public:

	UFUNCTION(Category = "Tracers", BlueprintCallable)
	virtual FVector GetTracerShootMuzzleFlashLocation() const;

	UFUNCTION(Category = "Tracers", BlueprintCallable)
	void TryCreateTracerShootFX(const TArray<FVector>& InImpactPoints);

protected:

	UFUNCTION(NetMulticast, UnReliable, BlueprintCosmetic)
	void MulticastTracerShootFX(const TArray<FVector>& InImpactPoints);
//~ End Tracers

//~ Begin Abilities
public:

	UFUNCTION(Category = "Abilities", BlueprintCallable, meta = (KeyWords = "GetAbilityByClass", DeterminesOutputType = "InClass"))
	UGameplayAbility* TryFindAbilityByClass(const TSubclassOf<UGameplayAbility> InClass) const;
	
	UFUNCTION(Category = "Abilities", BlueprintCallable)
	void GetAbilitiesByInput(EIDAbilityInputID InInputID, TArray<UGameplayAbility*>& OutAbilityArray) const;
	
	UFUNCTION(Category = "Abilities", BlueprintCallable)
	void SetInputAbilities(const EIDAbilityInputID InInputID, const TArray<TSubclassOf<UGameplayAbility>>& InClassArray);

	UFUNCTION(Category = "Abilities", BlueprintCallable)
	FGameplayAbilitySpecHandle AddInputAbility(const EIDAbilityInputID InInputID, const TSubclassOf<UGameplayAbility> InClass);
	
	UFUNCTION(Category = "Abilities", BlueprintCallable, meta = (AutoCreateRefTerm = "InWithTags, InWithoutTags"))
	void TryCancelAbilitiesByTag(const FGameplayTagContainer& InWithTags, const FGameplayTagContainer& InWithoutTags, UGameplayAbility* InIgnoreInstance = nullptr);

	UFUNCTION(Category = "Abilities", BlueprintCallable, meta = (KeyWords = "ClearAbility"))
	bool TryRemoveAbility(const FGameplayAbilitySpecHandle& InHandle);
	
	float GetAbilityPostEndCooldownTimeLeft(const UGameplayAbility* InAbilityCDO) const;
	void SetAbilityPostEndCooldownTime(const UGameplayAbility* InAbilityCDO, float InCooldown);
protected:
	template<class T>
	void AppendAbilityInstancesOrCDO(const FGameplayAbilitySpec& InSpec, TArray<T*>& OutArray) const;
	void AbilityPostEndCooldownTick(float InDeltaSeconds);
	
	UPROPERTY()
	TMap<const UGameplayAbility*, float> AbilityPostEndCooldownTimeLeftMap;
//~ End Abilities

//~ Begin Effects
public:
	
	// Duration should be greater than zero to be applied
	UFUNCTION(Category = "Effects", BlueprintCallable)
	FActiveGameplayEffectHandle TryApplyGameplayEffectByClass(TSubclassOf<UGameplayEffect> InClass, float InDuration = -1.0f, float InMagnitude = 0.0f, float InLevel = 1.0f);

	UFUNCTION(Category = "Effects", BlueprintCallable)
	int32 TryRemoveGameplayEffectByClass(TSubclassOf<UGameplayEffect> InClass, int32 InStacksToRemove);
//~ End Effects

//~ Begin GhostMode
public:
	
	UFUNCTION(Category = "GhostMode", BlueprintCallable)
	bool IsInGhostMode() const;
//~ End GhostMode
	
//~ Begin Input
public:
	
	UFUNCTION(Category = "Input", BlueprintCallable)
	bool IsInputIDPressed(int32 InInputID) const;

	UFUNCTION(Category = "Input", BlueprintCallable, meta = (DisplayName = "Is Input ID Pressed (Enum)"))
	bool IsInputIDPressedByEnum(EIDAbilityInputID InInputID) const;

	UFUNCTION(Category = "Input", BlueprintCallable, meta = (DisplayName = "Press Input ID (Enum)"))
	void PressInputIDByEnum(EIDAbilityInputID InInputID);

	UFUNCTION(Category = "Input", BlueprintCallable, meta = (DisplayName = "Release Input ID (Enum)"))
	void ReleaseInputIDByEnum(EIDAbilityInputID InInputID);

	UFUNCTION(Category = "Input", BlueprintCallable)
	void ForceReleaseAllInputs();

	/**
	*	Direct Input state replication.
	*	These will be called if bReplicateInputDirectly is true on the WaitInput task's owner ability
	*	and is generally not a good thing to use. (Instead, prefer to use Generic Replicated Events).
	*/
	UFUNCTION(Server, Reliable, WithValidation)
	void Server_SetInputPressedFromWaitInputTask(int32 InInputID);

	UFUNCTION(Server, Reliable, WithValidation)
	void Server_SetInputReleasedFromWaitInputTask(int32 InInputID);

	UPROPERTY(Category = "Input", BlueprintAssignable)
	FInputEventSignature OnInputPressedDelegate;
	
	UPROPERTY(Category = "Input", BlueprintAssignable)
	FInputEventSignature OnInputReleasedDelegate;

protected:
	void AbilityLocalInputPressed(int32 InInputID) override; // UAbilitySystemComponent
	void AbilityLocalInputReleased(int32 InInputID) override; // UAbilitySystemComponent
	
	UPROPERTY()
	TSet<int32> PressedInputIDSet;
//~ End Input

//~ Begin Preview
public:
	class AIDPreview* GetPreviewActor() const { return PreviewActor; }

	UFUNCTION(Category = "Preview", BlueprintCallable)
	bool CanPlacePreviewActor() const;

	UFUNCTION(Category = "Preview", BlueprintCallable, BlueprintAuthorityOnly)
	bool SpawnPreviewActor(TSubclassOf<class AIDPreview> InPreviewActorClass, float InInitialYawOffset);
	
	UFUNCTION(Category = "Preview", BlueprintCallable, BlueprintAuthorityOnly)
	bool DestroyPreviewActor();

	UFUNCTION(Category = "Preview", BlueprintCallable)
	const FSpawnedFromPreviewActorsData& GetSpawnedFromPreviewActorsData(TSubclassOf<AActor> ForActorClass) const;

	UFUNCTION(Category = "Preview", BlueprintCallable)
	int32 GetSpawnedFromPreviewActorsNum(TSubclassOf<AActor> ForActorClass) const;

	UFUNCTION(Category = "Preview", BlueprintCallable, BlueprintAuthorityOnly)
	void RegisterSpawnedFromPreviewActor(AActor* InActor);

	UFUNCTION(Category = "Preview", BlueprintCallable, BlueprintAuthorityOnly)
	void UnRegisterSpawnedFromPreviewActor(AActor* InActor);

	UPROPERTY(Category = "Preview", BlueprintAssignable)
	FDefaultEventSignature OnPreviewActorStateChanged;

protected:

	UPROPERTY(Category = "Preview", Replicated, BlueprintReadOnly)
	TObjectPtr<class AIDPreview> PreviewActor;

	UPROPERTY(Replicated)
	TArray<FSpawnedFromPreviewActorsData> SpawnedFromPreviewActorsDataArray;
//~ End Preview

//~ Begin Cached
public:
	
	UFUNCTION(Category = "Cached", BlueprintCallable)
	APawn* GetOwnerPawn() const { return OwnerPawn; }
	
	UFUNCTION(Category = "Cached", BlueprintCallable)
	AController* GetOwnerController() const { return OwnerController; }
	
	UFUNCTION(Category = "Cached", BlueprintCallable)
	class AIDPlayerController* GetOwnerPlayerController() const { return OwnerPlayerController; }

protected:
	
	UPROPERTY(Transient)
	TObjectPtr<class AIDGameState> IDGameState;

	UPROPERTY(Transient)
	TObjectPtr<APawn> OwnerPawn;

	UPROPERTY(Transient)
	TObjectPtr<AController> OwnerController;

	UPROPERTY(Transient)
	TObjectPtr<class AIDPlayerController> OwnerPlayerController;
//~ End Cached
};
