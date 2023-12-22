// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

#include "Gameplay/Types_Gameplay.h"
#include "Gameplay/Types_Materials.h"

#include "Framework/Types_Delegates.h"

#include "Interfaces/PawnInterface.h"
#include "Interfaces/TeamInterface.h"
#include "Interfaces/InteractInterface.h"

#include "IDCharacter_Base.generated.h"

/**
*
*/
UCLASS(Abstract, NotBlueprintable)
class AIDCharacter_Base : public ACharacter, public IPawnInterface, public ITeamInterface, public IInteractInterface, public IAbilitySystemInterface, public IGameplayTagAssetInterface, public IGameplayCueInterface
{
	GENERATED_BODY()

	friend class UIDASC_Character;

public:

	AIDCharacter_Base(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Replication
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void Tick(float InDeltaSeconds) override; // AActor
	virtual void EndPlay(const EEndPlayReason::Type InReason) override; // AActor
//~ End Initialize

//~ Begin Components
public:
	virtual UActorComponent* FindComponentByClass(const TSubclassOf<UActorComponent> InComponentClass) const override; // AActor
//~ End Components
	
//~ Begin View
public:
	virtual FVector GetTargetLocation(AActor* InRequestedBy = nullptr) const override; // AActor
	
	UFUNCTION(Category = "View", BlueprintCallable)
	virtual bool IsInThirdPersonView(class AIDPlayerController* InViewingPlayer) const { return false; }
	
	UFUNCTION(Category = "View", BlueprintCallable)
	virtual bool IsLocallyViewedFirstPerson() const { return false; }
	
	UFUNCTION(Category = "View", BlueprintCallable)
	virtual bool IsLocallyViewedThirdPerson() const { return bIsLocalViewTarget; }

	UFUNCTION(Category = "View", BlueprintCallable)
	FVector GetViewLocation() const { return GetPawnViewLocation(); }
	
	UFUNCTION(Category = "View", BlueprintCallable)
	FRotator GetAimRotation() const { return GetBaseAimRotation(); }
	
	UFUNCTION(Category = "View", BlueprintCallable)
	virtual void AddFirstPersonComponent(UPrimitiveComponent* InComponent);
	
	UFUNCTION(Category = "View", BlueprintCallable)
	virtual void RemoveFirstPersonComponent(UPrimitiveComponent* InComponent);

	UFUNCTION(Category = "View", BlueprintCallable)
	virtual void AddThirdPersonComponent(UPrimitiveComponent* InComponent);
	
	UFUNCTION(Category = "View", BlueprintCallable)
	virtual void RemoveThirdPersonComponent(UPrimitiveComponent* InComponent);

protected:
	void BecomeViewTarget(APlayerController* InPlayerController) override; // AActor
	void EndViewTarget(APlayerController* InPlayerController) override; // AActor
	
	UPROPERTY(Transient)
	TArray<UPrimitiveComponent*> FirstPersonComponentArray;

	UPROPERTY(Transient)
	TArray<UPrimitiveComponent*> ThirdPersonComponentArray;
//~ End View
	
//~ Begin Interact
public:
	virtual const FInteractData& GetInteractData() const override { return ReplicatedInteractData; } // IInteractInterface
	virtual void SetInteractData(const FInteractData& InInteractData) override; // IInteractInterface

	const FDefaultEventSignature* GetOnInteractStartDelegatePtr() const { return &OnInteractStartDelegate; };
	const FDefaultEventSignature* GetOnInteractFinishDelegatePtr() const { return &OnInteractFinishDelegate; };

	UFUNCTION(Category = "Interact", BlueprintCallable)
	void HandleInteractTraceFailed();

	UPROPERTY(Category = "Interact", BlueprintAssignable)
	FDefaultEventSignature OnInteractStartDelegate;

	UPROPERTY(Category = "Interact", BlueprintAssignable)
	FDefaultEventSignature OnInteractFinishDelegate;

	virtual bool OnReceiveInteractFinish(const bool bInWasCancelled) override { return false; } // IInteractInterface
protected:

	UPROPERTY(ReplicatedUsing = "OnRep_ReplicatedInteractData")
	FInteractData ReplicatedInteractData;

	UFUNCTION()
	virtual void OnRep_ReplicatedInteractData(const FInteractData& InOldInteractData);
//~ End Interact
	
//~ Begin Team
public:
	virtual const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface
	virtual void SetTeamIdentity(const FTeamIdentity& InTeamIdentity) override; // ITeamInderface
	const FName& GetDefaultTeamIdentity() const { return DefaultTeamIdentity; }
protected:
	
	UPROPERTY(Category = "Team", EditAnywhere, BlueprintReadWrite)
	FTeamIdentity DefaultTeamIdentity;
//~ End Team

//~ Begin Info
public:

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual bool IsPlayerCharacter() const { return false; }

	UFUNCTION(Category = "Info", BlueprintCallable)
	bool IsAlive() const;

	const FName& GetCharacterType() const { return CharacterType; }
	const FText& GetPawnDisplayName() const override { return CharacterDisplayName; } // IPawnInterface
	UTexture2D* GetPawnImage() const { return CharacterImage; } // IPawnInterface
	UTexture2D* GetPawnImageDead() const { return CharacterImageDead; } // IPawnInterface
	const FString& GetPawnBotName() const { return CharacterBotName; } // IPawnInterface
protected:
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditAnywhere)
	FName CharacterType;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditAnywhere)
	FText CharacterDisplayName;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditAnywhere)
	TObjectPtr<UTexture2D> CharacterImage;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditAnywhere)
	TObjectPtr<UTexture2D> CharacterImageDead;
	
	UPROPERTY(Category = "Info", EditAnywhere, BlueprintReadOnly)
	FString CharacterBotName;
//~ End Info
	
//~ Begin Controller
public:
	virtual bool IsLocallyPlayerControlled() const { return IsLocallyControlled() && IsPlayerControlled(); } // APawn
	class AIDAIController_Character* GetBotController() const { return BotController; }
protected:
	void PossessedBy(AController* InController) override; // APawn
	void UnPossessed() override; // APawn
	
	UPROPERTY(Category = "Controller", BlueprintReadOnly)
	TObjectPtr<class AIDAIController_Character> BotController;
//~ End Controller

//~ Begin PlayerState
public:
	virtual void NotifyPlayerStateChanged(AIDPlayerState* InIDPlayerState);
	virtual void HandleStateFullUpdate() {};
	virtual void OnRep_PlayerState() override; // APawn
protected:
//~ End PlayerState

//~ Begin AbilitySystem
public:
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override; // IAbilitySystemInterface

	UFUNCTION(Category = "AbilitySystem", BlueprintCallable, meta = (KeyWords = "GetAbilitySystemComponent"))
	class UIDASC_Character* GetCharacterASC() const;

protected:
	virtual void OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void OnCapturingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);

	UFUNCTION(Category = "AbilitySystem", BlueprintNativeEvent, meta = (DisplayName = "GetFirearmSpreadMultiplier"))
	float BP_GetFirearmSpreadMultiplier(float InSpread, const class UFirearmDataAsset* InFirearmAsset) const;

	UFUNCTION(Category = "AbilitySystem", BlueprintNativeEvent, meta = (DisplayName = "GetTakenDamageMultiplier"))
	float BP_GetTakenDamageMultiplier(float InDamage, const struct FReceiveDamageData& InReceiveDamageData) const;

	UPROPERTY(Category = "AbilitySystem", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UIDASC_Character> CharacterASC;
//~ End AbilitySystem

//~ Begin GameplayTags
public:
	FORCEINLINE virtual void GetOwnedGameplayTags(FGameplayTagContainer& OutTagContainer) const override; // IGameplayTagAssetInterface
	FORCEINLINE virtual bool HasMatchingGameplayTag(FGameplayTag InTagToCheck) const override; // IGameplayTagAssetInterface
	FORCEINLINE virtual bool HasAllMatchingGameplayTags(const FGameplayTagContainer& InTagContainer) const override; // IGameplayTagAssetInterface
	FORCEINLINE virtual bool HasAnyMatchingGameplayTags(const FGameplayTagContainer& InTagContainer) const override; // IGameplayTagAssetInterface
//~ End GameplayTags

//~ Begin GameplayCue
public:
	virtual void HandleGameplayCue(UObject* InSelf, FGameplayTag InGameplayCueTag, EGameplayCueEvent::Type InEventType, const FGameplayCueParameters& InParameters) override; // IGameplayCueInterface
//~ End GameplayCue

//~ Begin Health
public:
	
	UFUNCTION(Category = "Health", BlueprintCallable)
	float GetHealth() const;

	UFUNCTION(Category = "Health", BlueprintCallable)
	float GetMaxHealth() const;
	
	UFUNCTION(Category = "Health", BlueprintCallable)
	float GetRestorableHealth() const;
	
	UFUNCTION(Category = "Health", BlueprintCallable)
	bool IsFullHealth() const;
	
	UFUNCTION(Category = "Health", BlueprintCallable)
	void AddHealth(float InHealth);
	
	UFUNCTION(Category = "Health", BlueprintCallable)
	void SetHealth(float InHealth);
	
	UFUNCTION(Category = "Health", BlueprintCallable)
	void SetRestorableHealth(float InRestorableHealth);

	UFUNCTION(Category = "Health", BlueprintCallable)
	FLinearColor GetHealthStateColor() const { return HealthStateColor; }

protected:
	virtual float TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) override; // AActor
	virtual void OnHealthChanged(float InOldHealth, float InNewHealth);
	virtual void OnMaxHealthChanged(float InMaxHealth);
	virtual void OnZeroHealth(float InOldHealth);

	UFUNCTION(Category = "Health", BlueprintImplementableEvent, meta = (DisplayName = "UpdateHealthBasedState"))
	void BP_UpdateHealthBasedState(float InHealth, FLinearColor& OutNewHealthStateColor);

	FLinearColor HealthStateColor;
//~ End Health
	
//~ Begin Death
public:
	virtual void Kill() override; // IPawnInterface

	/* Called when character died, but not yet destroyed. */
	UFUNCTION(Category = "Death", BlueprintNativeEvent, meta = (DisplayName = "OnDied"))
	void BP_OnDied();
//~ End Death

//~ Begin Inventory
public:

	/*UFUNCTION(Category = "Inventory", BlueprintCallable, meta = (AutoCreateRefTerm = "InWeaponName"))
	int32 GetRelevantSlotIndexForWeaponAsset(const class UWeaponDataAsset* InWeaponAsset) const;

	UFUNCTION(Category = "Inventory", BlueprintCallable, BlueprintPure)
	bool CanPickUpItem(const FItemPickupData& InPickupData, int32 InTargetSlotIndex = -1, const bool bInFalseIfOccupied = false) const;

	UFUNCTION(Category = "Inventory", BlueprintCallable, meta = (KeyWords = "TryGiveItem"))
	bool TryPickUpItem(UPARAM(Ref) FItemPickupData& InOutPickupData, int32 InTargetSlotIndex = -1, const bool bInReplaceOccupied = true, const bool bInSwitchToItem = true);

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	bool CanPickUpAmmoFromWeapon(const FItemPickupData& InPickupData) const;

	UFUNCTION(Category = "Inventory", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryPickUpAmmoFromWeapon(FItemPickupData& InOutPickupData, const bool bInUnlimitedPickup = false);

	UFUNCTION(Category = "Inventory", BlueprintCallable, meta = (KeyWords = "GetAmmo, GetReserveAmmo"))
	int32 GetCurrentReserveAmmoByAmmoAsset(const class UAmmoDataAsset* InAsset) const;

	UFUNCTION(Category = "Inventory", BlueprintCallable, meta = (KeyWords = "GetAmmo, GetReserveAmmo"))
	int32 GetMaxReserveAmmoByAmmoAsset(const class UAmmoDataAsset* InAsset) const;*/

protected:
	
	UFUNCTION(Category = "Inventory", BlueprintImplementableEvent, meta = (DisplayName = "OnPickUpItem"))
	void BP_OnPickUpItem(UPARAM(Ref) const FItemPickupData& InPickupData);

	UFUNCTION(Category = "Inventory", BlueprintNativeEvent, meta = (DisplayName = "OnDropItem"))
	void BP_OnDropItem(UPARAM(Ref) const FItemPickupData& InPickupData, float InDropImpulseMul);
//~ End Inventory

//~ Begin Movement
public:
	
	UFUNCTION(Category = "Movement", BlueprintCallable, meta = (KeyWords = "GetCharacterMovementComponent, GetCMCBase"))
	class UIDCMC_Base* GetBaseCMC() const { return BaseCMC; }

protected:
	virtual void OnMovementModeTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void UpdateCharacterMovementMode();

	UPROPERTY(Category = "Movement", BlueprintReadOnly)
	TObjectPtr<class UIDCMC_Base> BaseCMC;
//~ End Movement

//~ Begin Jump
protected:
	virtual void Jump() override; // ACharacter
	virtual void Landed(const FHitResult& InHitResult) override; // ACharacter
	
	UPROPERTY(Category = "Jump | Fall", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UCurveFloat> VelocityToFallDamageCurveOverride;
//~ End Jump

//~ Begin Meshes
public:

	UFUNCTION(Category = "Meshes", BlueprintCallable)
	virtual class UFirstPersonMeshComponent* GetFirstPersonMesh() const { return nullptr; }

	UFUNCTION(Category = "Meshes", BlueprintCallable)
	USkeletalMeshComponent* GetThirdPersonMesh() const { return GetMesh(); }
	
	UFUNCTION(Category = "Meshes", BlueprintCallable)
	class UThirdPersonMeshPivotComponent* GetThirdPersonMeshPivot() const { return ThirdPersonMeshPivot; }
	
	UFUNCTION(Category = "Rotation", BlueprintCallable)
	float GetThirdPersonMeshRotationDeltaYaw() const;
	
protected:
	
	UPROPERTY(Category = "Meshes", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UThirdPersonMeshPivotComponent> ThirdPersonMeshPivot;
//~ End Meshes

//~ Begin Visibility
public:
	
	UFUNCTION(Category = "Visibility", BlueprintCallable)
	class UHiddenInGameManagerComponent* GetHiddenInGameManagerComponent() const { return HiddenInGameManagerComponent; }
	
protected:
	
	UPROPERTY(Category = "Visibility", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UHiddenInGameManagerComponent> HiddenInGameManagerComponent;
//~ End Visibility

//~ Begin AI
public:

	UFUNCTION(Category = "AI", BlueprintCallable)
	UBehaviorTree* GetDefaultBehaviorTree() const { return DefaultBehaviorTree; }

	UFUNCTION(Category = "AI", BlueprintCallable)
	void GetOwnerStateSet(TSet<FName>& OutStateSet) const;

	UFUNCTION(Category = "AI", BlueprintImplementableEvent, meta = (DisplayName = "On AI state start"))
	void K2_OnAIStateStart(const FName& InStateName, const bool bInFromOwnerChange);

	UFUNCTION(Category = "AI", BlueprintImplementableEvent, meta = (DisplayName = "On AI state end"))
	void K2_OnAIStateEnd(const FName& InStateName, const bool bInFromOwnerChange);

protected:
	virtual void NotifyAIStateStart(const FName& InStateName, const bool bInFromOwnerChange) override; // IPawnInterface
	virtual void NotifyAIStateEnd(const FName& InStateName, const bool bInFromOwnerChange) override; // IPawnInterface
	
	UPROPERTY(Category = "AI", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UNavigationInvokerComponent> NavigationInvokerComponent;

	UPROPERTY(Category = "AI", EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UBehaviorTree> DefaultBehaviorTree;
	
	UPROPERTY(Category = "AI", BlueprintReadOnly)
	TObjectPtr<class UIDCrowdManager> IDCrowdManager;
//~ End AI
	
//~ Begin Flash
public:
	virtual void ApplyFlash(float InDuration);
//~ End Flash
	
//~ Begin Flashlight
public:
	virtual USpotLightComponent* GetFlashlightComponent() const { return nullptr; }
	virtual void SetFlashlightRotateToView(const bool bNewState);

	UFUNCTION(Category = "Flashlight", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryActivateFlashlight();

	UFUNCTION(Category = "Flashlight", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryDeactivateFlashlight();

protected:
	virtual void FlashlightRotateToViewTick(float InDeltaSeconds);

	UPROPERTY(Category = "Flashlight", BlueprintReadOnly)
	bool bFlashlightRotateToView;
//~ End Flashlight
	
//~ Start Skin
/*public:

	UFUNCTION(Category = "Skin", BlueprintCallable)
	virtual void SetSkinType(ECharacterSkinType InType);

protected:
	
	UFUNCTION(Category = "Skin", BlueprintCallable)
	virtual void UpdateSkinTypeFromLevelScriptActor();

	UPROPERTY(Category = "Skin", EditDefaultsOnly)
	TMap<ECharacterSkinType, FPrimitiveMaterialData> SkinMaterialDataMap;

	UPROPERTY(ReplicatedUsing = "OnRep_SkinType")
	ECharacterSkinType SkinType;

	UFUNCTION()
	virtual void OnRep_SkinType();*/
//~ End Skin

//~ Begin Animation
public:

	UFUNCTION(Category = "Animation", BlueprintCallable)
	class UIDAnimInstance_FirstPerson* GetFirstPersonAnimInstance() const;

	UFUNCTION(Category = "Animation", BlueprintCallable)
	class UIDAnimInstance_ThirdPerson* GetThirdPersonAnimInstance() const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	class UIDAnimInstance_Weapon* GetFirstPersonActiveWeaponAnimInstance() const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	class UIDAnimInstance_Weapon* GetThirdPersonActiveWeaponAnimInstance() const;
	
	UFUNCTION(Category = "Vehicle", BlueprintCallable)
	bool GetDesiredHandSocketTransform(FTransform& OutTransform) const;

protected:

	UFUNCTION()
	virtual void OnThirdPersonMeshAnimInstanceInitialize();
	
	UPROPERTY(Category = "Animation", BlueprintReadOnly, EditDefaultsOnly)
	FThirdPersonStaticAnimationData DefaultThirdPersonStaticAnimationData;
//~ End Animation

//~ Begin Ragdoll
public:
	
	UFUNCTION(Category = "Ragdoll", BlueprintCallable)
	bool IsRagdoll() const;
	
	UFUNCTION(Category = "Ragdoll", BlueprintCallable, BlueprintAuthorityOnly)
	void ApplyRagdollEffect();
	
	UFUNCTION(Category = "Ragdoll", BlueprintCallable, BlueprintAuthorityOnly)
	void RemoveRagdollEffect();

protected:
	virtual void OnRagdollTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);

	virtual void HandleRagdollChanged();
	
	FActiveGameplayEffectHandle Server_RagdollActiveEffectHandle;
//~ End Ragdoll

//~ Begin Vehicle
public:

	UFUNCTION(Category = "Vehicle", BlueprintCallable)
	bool IsInVehicle() const;

	UFUNCTION(Category = "Vehicle", BlueprintCallable)
	class AIDVehicle* GetActiveVehicle() const { return ActiveVehicle; }
	
	UFUNCTION(Category = "Vehicle", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryEnterVehicle(class AIDVehicle* InVehicle);

	UFUNCTION(Category = "Vehicle", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryLeaveActiveVehicle(const bool bInForce = false);

	UPROPERTY(Category = "Vehicle", BlueprintAssignable)
	FDefaultEventSignature OnActiveVehicleChangedDelegate;
	
protected:
	virtual void HandleEnterVehicle();
	virtual void HandleLeaveVehicle();
	
	UPROPERTY(ReplicatedUsing = "OnRep_ActiveVehicle")
	TObjectPtr<class AIDVehicle> ActiveVehicle;

	FActiveGameplayEffectHandle Server_VehicleActiveEffectHandle;

	UFUNCTION()
	virtual void OnRep_ActiveVehicle();
//~ End Vehicle

//~ Begin Ladder
public:
	
	UFUNCTION(Category = "Ladder", BlueprintCallable)
	FORCEINLINE class ALadder_Spline* GetActiveLadder() const { return ActiveLadder; }
	
	UFUNCTION(Category = "Ladder", BlueprintCallable)
	bool IsOnLadder() const;
	
	UFUNCTION(Category = "Ladder", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryEnterLadder(class ALadder_Spline* InLadder);

	UFUNCTION(Category = "Ladder", BlueprintCallable, BlueprintAuthorityOnly, meta = (KeyWords = "TryLeaveLadder"))
	bool TryLeaveActiveLadder(const bool bInForce = false);

	UPROPERTY(Category = "Vehicle", BlueprintAssignable)
	FDefaultEventSignature OnActiveLadderChangedDelegate;

	UPROPERTY(Category = "Ladder", BlueprintAssignable)
	FDefaultEventSignature OnHitLadderEndDelegate;
	
protected:

	UPROPERTY(ReplicatedUsing = "OnRep_ActiveLadder")
	TObjectPtr<class ALadder_Spline> ActiveLadder;

	UFUNCTION()
	virtual void OnRep_ActiveLadder(class ALadder_Spline* InOldLadder);
//~ End Ladder

//~ Begin Cling
public:
	
	UFUNCTION(Category = "Cling", BlueprintCallable)
	bool IsClinging() const;
	
	UFUNCTION(Category = "Cling", BlueprintCallable)
	bool TryJumpOffClingSurface();
//~ End Cling
	
//~ Begin Collision
public:
	
	UFUNCTION(Category = "Collision", BlueprintCallable)
	virtual void UpdateCapsuleCollisionProfile();
	
protected:
	
	UPROPERTY(Category = "Collision", BlueprintReadOnly, EditDefaultsOnly)
	FName DefaultCapsuleCollisionProfile;
	
	UPROPERTY(Category = "Collision", BlueprintReadOnly, EditDefaultsOnly)
	FName CapturingCapsuleCollisionProfile;
	
	UPROPERTY(Category = "Collision", BlueprintReadOnly, EditDefaultsOnly)
	FName InVehicleCapsuleCollisionProfile;
//~ End Collision

//~ Begin Combat properties
public:

	UFUNCTION(Category = "Combat properties", BlueprintCallable)
	EDangerLevel GetDangerLevel() { return DangerLevel; }

protected:

	UPROPERTY(Category = "Combat properties", EditDefaultsOnly)
	EDangerLevel DangerLevel;
//~ End Combat properties

//~ Begin Tactics
public:

	UFUNCTION(Category = "Combat properties", BlueprintCallable)
	const class AIDTactic* GetForcedTactic() { return ForcedTactic; }

protected:

	UPROPERTY(Category = "Tactics", EditAnywhere)
	TObjectPtr<class AIDTactic> ForcedTactic;
//~ End Tactics

//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameMode> IDGameMode;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameState> IDGameState;
//~ End Cached
};
