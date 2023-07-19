// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Inventory.h"

#include "Framework/Types_Teams.h"
#include "Framework/Types_Delegates.h"

#include "IDASC_Base.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnDamageEventSignature, float, InDamage, TSubclassOf<UDamageType>, InDamageTypeClass, AController*, InInstigator, AActor*, InSource);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnShoveEventSignature, float, InDuration, TSubclassOf<UGameplayEffect>, InStumbleEffect, class UIDASC_Character*, InShovingASC);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInputEventSignature, int32, InInputID);

/**
 * 
 */
UCLASS(Abstract)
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
	virtual void TickComponent(float InDeltaTime, ELevelTick InTickType, FActorComponentTickFunction* InThisTickFunction) override; // UActorComponent
//~ End Initialize
	
//~ Begin Team
public:
	virtual const FTeamIdentity& GetTeamIdentity() const { return FDefaultTeamIdentity::None; }
//~ End Team
	
//~ Begin Info
public:
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual const FText& GetOwnerPawnDisplayName() const;
//~ End Info

//~ Begin GameplayCue
public:
	
	UFUNCTION(Category = "Firearm", BlueprintCallable)
	void ExecuteIDGameplayCue(const FGameplayTag InGameplayCueTag, const FGameplayCueParameters& InGameplayCueParameters);

protected:

	UFUNCTION(NetMulticast, UnReliable)
	void NetMulticast_ExecuteIDGameplayCue(const FGameplayTag InGameplayCueTag, const FGameplayCueParameters& InGameplayCueParameters);
//~ End GameplayCue

//~ Begin Attributes
public:
	template<class T>
	const T* GetAttributeSet() const { return Cast<const T>(InitializedAttributeSet); }
	
	UFUNCTION(Category = "Attributes", BlueprintCallable)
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
	virtual void OnInvisibleTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);

	virtual void UpdateLocalInvisibleState();
//~ End Tags
	
//~ Begin Damage
public:

	UFUNCTION(Category = "Damage", BlueprintCallable)
	TSubclassOf<UDamageType> GetLastHitByDamageType() const { return LastHitByDamageType; }
	
	UPROPERTY(Category = "Damage", BlueprintAssignable)
	FOnDamageEventSignature OnDamageTaken;

	UPROPERTY(Category = "Damage", BlueprintAssignable)
	FOnDamageEventSignature OnDamageBlocked;
	
	bool ReceiveDamage(float InDamage, TSubclassOf<UDamageType> InDamageTypeClass, AController* InInstigator, AActor* InSource);
protected:
	virtual bool TryBlockDamage(float& InOutAdjustedDamage, TSubclassOf<UDamageType> InDamageTypeClass, AController* InInstigator, AActor* InSource);
	virtual void PostReceiveDamage(const bool bBlocked, float InDamage, TSubclassOf<UDamageType> InDamageTypeClass, AController* InInstigator, AActor* InSource) {};
	
	UPROPERTY()
	TSubclassOf<UDamageType> LastHitByDamageType;
//~ End Damage

//~ Begin Death
public:

	UPROPERTY(Category = "Damage", BlueprintAssignable)
	FDefaultEventSignature OnDiedDelegate;
//~ End Death

//~ Begin Shove
public:
	
	UPROPERTY(Category = "Shove", BlueprintAssignable)
	FOnShoveEventSignature OnShoveReceived;

	UPROPERTY(Category = "Shove", BlueprintAssignable)
	FOnShoveEventSignature OnShoveBlocked;

	bool ReceiveShove(const FShoveData& InShoveData, class UIDASC_Character* InShovingASC);
protected:
	virtual bool TryBlockShove(float& InOutAdjustedDuration, const TSubclassOf<UGameplayEffect>& InStumbleEffect, class UIDASC_Character* InShovingASC);
	virtual void PostReceiveShove(const bool bBlocked, float InStumbleDuration, const TSubclassOf<UGameplayEffect>& InStumbleEffect, class UIDASC_Character* InShovingASC) {};
//~ End Shove

//~ Begin ViewTarget
public:
	virtual void NotifyBecomeViewTarget(APlayerController* InPlayerController) {}
	virtual void NotifyEndViewTarget(APlayerController* InPlayerController) {}
//~ End ViewTarget

//~ Begin Animation
public:
	
	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	virtual void PlayFirearmShootMontages_Local();
//~ End Animation

//~ Begin Firearm
public:
	
	UFUNCTION(Category = "Firearm", BlueprintCallable)
	float GetLastFirearmShootTime() const { return LastFirearmShootTime; }
	
	UFUNCTION(Category = "Firearm", BlueprintCallable)
	virtual FVector GetShootLocation() const;
	
	UFUNCTION(Category = "Firearm", BlueprintCallable)
	virtual FRotator GetShootRotation() const;
	
	UFUNCTION(Category = "Firearm", BlueprintCallable)
	virtual const FFirearmData& GetRelevantFirearmData() const;
	
	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintPure)
	virtual void GetActiveFirearmAmmo(int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) {}

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	virtual void SetActiveFirearmAmmo(const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp = true) {}

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	virtual float GetCurrentFirearmSpread(const bool bWithLastTimeShootAdditive) const;
	
	UFUNCTION(Category = "Firearm", BlueprintCallable)
	virtual void OnShoot();

	UPROPERTY(Category = "Firearm", BlueprintAssignable)
	FDefaultEventSignature OnShootDelegate;

protected:

	UPROPERTY(Category = "Firearm", EditAnywhere, BlueprintReadWrite)
	FFirearmData StaticFirearmData;

	UPROPERTY()
	float LastFirearmShootTime;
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
	template<class T>
	void AppendAbilityInstancesOrCDO(const FGameplayAbilitySpec& InSpec, TArray<T*>& OutArray) const;
	
	UFUNCTION(Category = "Abilities", BlueprintCallable)
	class UIDGA_Base* GetStaticAbilityByInput(EIDAbilityInputID InInputID) const;
	
	UFUNCTION(Category = "Abilities", BlueprintCallable)
	void GetAbilitiesByInput(EIDAbilityInputID InInputID, TArray<class UIDGA_Base*>& OutAbilityArray) const;
	
	UFUNCTION(Category = "Abilities", BlueprintCallable)
	void SetInputAbilities(const EIDAbilityInputID InInputID, TArray<TSubclassOf<UGameplayAbility>> InAbilityArray);

	UFUNCTION(Category = "Abilities", BlueprintCallable)
	FGameplayAbilitySpecHandle AddInputAbility(const EIDAbilityInputID InInputID, TSubclassOf<UGameplayAbility> InAbilityClass);
	
	UFUNCTION(Category = "Abilities", BlueprintCallable, meta = (AutoCreateRefTerm = "InWithTags, InWithoutTags"))
	void TryCancelAbilitiesByTag(const FGameplayTagContainer& InWithTags, const FGameplayTagContainer& InWithoutTags, UGameplayAbility* InIgnoreInstance = nullptr);

	UFUNCTION(Category = "Abilities", BlueprintCallable, meta = (KeyWords = "ClearAbility"))
	bool TryRemoveAbility(const FGameplayAbilitySpecHandle& InHandle);
	
	float GetAbilityPostEndCooldownTimeLeft(const class UIDGA_Base* InAbility) const;
	void SetAbilityPostEndCooldownTime(const class UIDGA_Base* InAbility, float InCooldown);
protected:
	void AbilityPostEndCooldownTick(float InDeltaTime);
	void InitializeStaticAbilities();
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditAnywhere, meta = (EditCondition = "!bInventoryBased"))
	TSubclassOf<class UIDGA_Base> StaticAbilityPrimary;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditAnywhere, meta = (EditCondition = "!bInventoryBased"))
	TSubclassOf<class UIDGA_Base> StaticAbilitySecondary;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditAnywhere, meta = (EditCondition = "!bInventoryBased"))
	TSubclassOf<class UIDGA_Base> StaticAbilityReload;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditAnywhere, meta = (EditCondition = "!bInventoryBased"))
	TSubclassOf<class UIDGA_Base> StaticAbilityShove;
	
	UPROPERTY()
	TMap<const class UIDGA_Base*, float> AbilityPostEndCooldownTimeLeftMap;

	FGameplayAbilitySpecHandle Server_UsePrimaryAbilityHandle;
	FGameplayAbilitySpecHandle Server_UseSecondaryAbilityHandle;
	FGameplayAbilitySpecHandle Server_ReloadAbilityHandle;
	FGameplayAbilitySpecHandle Server_ShoveAbilityHandle;
//~ End Abilities

//~ Begin Effects
public:
	
	UFUNCTION(Category = "Effects", BlueprintCallable)
	FActiveGameplayEffectHandle TryApplyGameplayEffectByClass(TSubclassOf<UGameplayEffect> InClass, float InDuration = -1.0f, float InLevel = 1.0f);
//~ End Effects
	
//~ Begin Evasion
public:

	UFUNCTION(Category = "Evasion", BlueprintNativeEvent, meta = (DisplayName = "OnTraceShootEvade"))
	void K2_OnTraceShootEvade(float InEvadedDamage);

	UFUNCTION(Category = "Evasion", BlueprintNativeEvent, meta = (DisplayName = "OnMeleeSwingEvade"))
	void K2_OnMeleeSwingEvade(float InEvadedDamage);

	UFUNCTION(Category = "Evasion", BlueprintNativeEvent, meta = (DisplayName = "OnShoveEvade"))
	void K2_OnShoveEvade();
//~ End Evasion

//~ Begin Input
public:
	
	UFUNCTION(Category = "Input", BlueprintCallable)
	bool IsInputPressed(int32 InInputID) const;
	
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
	FOnInputEventSignature OnInputPressedDelegate;
	
	UPROPERTY(Category = "Input", BlueprintAssignable)
	FOnInputEventSignature OnInputReleasedDelegate;

protected:
	void AbilityLocalInputPressed(int32 InInputID) override; // UAbilitySystemComponent
	void AbilityLocalInputReleased(int32 InInputID) override; // UAbilitySystemComponent
	
	UPROPERTY()
	TSet<int32> PressedInputSet;
//~ End Input

//~ Begin Preview
public:
	class AIDPreview* GetPreviewActor() const { return PreviewActor; }
	
	UFUNCTION(Category = "Preview", BlueprintCallable, BlueprintAuthorityOnly)
	bool SpawnPreviewActor(TSubclassOf<class AIDPreview> InPreviewActorClass, float InInitialYawOffset);
	
	UFUNCTION(Category = "Preview", BlueprintCallable, BlueprintAuthorityOnly)
	bool DestroyPreviewActor();
	
protected:

	UPROPERTY(Category = "Preview", Replicated, BlueprintReadOnly)
	TObjectPtr<class AIDPreview> PreviewActor;
//~ End Preview

//~ Begin HiddenInGame
public:
	
	UFUNCTION(Category = "HiddenInGame", BlueprintCallable, BlueprintAuthorityOnly)
	bool IsPawnHiddenInGameSourceEnabled(const FName& InSourceName) { return PawnHiddenInGameSourceSet.Contains(InSourceName); }

	UFUNCTION(Category = "HiddenInGame", BlueprintCallable, BlueprintAuthorityOnly)
	void EnablePawnHiddenInGameSource_Local(const FName& InSourceName);
	
	UFUNCTION(Category = "HiddenInGame", BlueprintCallable, BlueprintAuthorityOnly)
	void DisablePawnHiddenInGameSource_Local(const FName& InSourceName);

protected:
	void UpdatePawnHiddenInGameState_Local();

	UPROPERTY()
	TSet<FName> PawnHiddenInGameSourceSet;
//~ End HiddenInGame
	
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
