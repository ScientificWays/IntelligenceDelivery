// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

#include "Gameplay/Types_Gameplay.h"
#include "Gameplay/Types_Materials.h"

#include "Framework/Types_Delegates.h"

#include "Interfaces/TeamInterface.h"
#include "Interfaces/InteractInterface.h"

#include "IDCharacter_Base.generated.h"

/**
*
*/
UCLASS(Abstract, NotBlueprintable)
class AIDCharacter_Base : public ACharacter, public IAbilitySystemInterface, public IGameplayCueInterface, public IInteractInterface, public ITeamInterface
{
	GENERATED_BODY()

	friend class UIDASC_Character;

public:

	AIDCharacter_Base(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());

//~ Begin Initialize
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void Tick(float InDeltaTime) override; // AActor
//~ End Initialize
	
//~ Begin View
public:
	virtual void GetActorEyesViewPoint(FVector& OutLocation, FRotator& OutRotation) const override; // AActor
	
	UFUNCTION(Category = "View", BlueprintCallable)
	bool IsLocallyViewedFirstPerson() const { return IsLocallyViewed(); };

	UFUNCTION(Category = "View", BlueprintCallable)
	FVector GetViewLocation() const { return GetPawnViewLocation(); }
	
	UFUNCTION(Category = "View", BlueprintCallable)
	FRotator GetAimRotation() const { return GetBaseAimRotation(); }

protected:
	void BecomeViewTarget(APlayerController* InPlayerController) override; // AActor
	void EndViewTarget(APlayerController* InPlayerController) override; // AActor
//~ End View
	
//~ Begin Interact
public:
	virtual const FInteractData& GetInteractData() const override { return ReplicatedInteractData; } // IInteractInterface
	virtual void SetInteractData(const FInteractData& InInteractData) override; // IInteractInterface
protected:

	UPROPERTY(Category = "Interact", ReplicatedUsing = "OnRep_ReplicatedInteractData", BlueprintReadOnly)
	FInteractData ReplicatedInteractData;

	UFUNCTION()
	virtual void OnRep_ReplicatedInteractData();
//~ End Interact

//~ Begin Info
public:

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual bool IsPlayerCharacter() const { return false; }

	UFUNCTION(Category = "Info", BlueprintCallable)
	bool IsAlive() const;

	const FName& GetCharacterType() const { return CharacterType; }
	const FText& GetCharacterDisplayName() const { return CharacterDisplayName; }
	UTexture2D* GetCharacterImage() const { return CharacterImage; }
	UTexture2D* GetCharacterImageDead() const { return CharacterImageDead; }
	const FString& GetCharacterBotName() const { return CharacterBotName; }
protected:
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FName CharacterType;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FText CharacterDisplayName;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UTexture2D> CharacterImage;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UTexture2D> CharacterImageDead;
	
	UPROPERTY(Category = "Info", EditAnywhere, BlueprintReadOnly)
	FString CharacterBotName;
//~ End Info
	
//~ Begin Team
public:
	const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface
	const FName& GetDefaultTeamName() const { return DefaultTeamName; }

	UFUNCTION(Category = "Team", BlueprintCallable)
	virtual void UpdateLocalTeamBasedData() {};

protected:
	
	UPROPERTY(Category = "Team", EditAnywhere, BlueprintReadOnly)
	FName DefaultTeamName;
//~ End Team

//~ Begin PlayerState
public:
	virtual void NotifyPlayerStateChanged(AIDPlayerState* InIDPlayerState);
	void OnRep_PlayerState() override; // APawn
//~ End PlayerState

//~ Begin Controller
public:

	virtual bool IsLocallyPlayerControlled() const { return IsLocallyControlled() && IsPlayerControlled(); } // APawn
protected:
	void PossessedBy(AController* InController) override; // APawn
	void UnPossessed() override; // APawn
	
	UPROPERTY(Category = "Controller", BlueprintReadOnly)
	TObjectPtr<class AIDAIController> BotController;
//~ End Controller

//~ Begin AbilitySystem
public:
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override; // IAbilitySystemInterface

	UFUNCTION(Category = "AbilitySystem", BlueprintCallable, meta = (KeyWords = "GetAbilitySystemComponent"))
	class UIDASC_Character* GetCharacterASC() const;

protected:
	virtual void SetupDefaultGameplayEffects();
	virtual void OnStumbledTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void OnCapturingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);

	UPROPERTY(Category = "AbilitySystem", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UIDASC_Character> CharacterASC;
	
	UPROPERTY(Category = "AbilitySystem", EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> SpawnEffectClass;
//~ End AbilitySystem

//~ Begin GameplayCue
public:
	virtual void HandleGameplayCue(UObject* InSelf, FGameplayTag InGameplayCueTag, EGameplayCueEvent::Type InEventType, const FGameplayCueParameters& InParameters) override; // IGameplayCueInterface
//~ End GameplayCue

//~ Begin Health
public:
	
	UFUNCTION(Category = "Health", BlueprintCallable)
	FLinearColor GetHealthStateColor() const { return HealthStateColor; }
	
	UFUNCTION(Category = "Health", BlueprintCallable)
	float GetHealth() const { return CachedHealth; }

	UFUNCTION(Category = "Health", BlueprintCallable)
	bool IsFullHealth() const;

	UFUNCTION(Category = "Health", BlueprintCallable)
	void SetHealth(float InNewHealth);
	
	UPROPERTY(Category = "Health", BlueprintAssignable)
	FDefaultEventSignature OnDieDelegate;

protected:
	virtual float TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) override; // AActor
	virtual void OnHealthChanged(float InNewHealth);
	virtual void OnMaxHealthChanged(float InNewMaxHealth);
	virtual void UpdateHealthBasedState() {};
	virtual void OnDie();

	float CachedHealth;
	float CachedMaxHealth;
	FLinearColor HealthStateColor;
//~ End Health

//~ Begin Inventory
public:
	
	UFUNCTION(Category = "Inventory", BlueprintCallable, BlueprintPure)
	bool CanPickUpItem(const FInventoryItem& InNewItem, int32 InTargetSlotIndex = -1) const;

	UFUNCTION(Category = "Inventory", BlueprintCallable)
	bool TryGiveItem(const FInventoryItem& InNewItem);

protected:
	FScriptDelegate OnDropItemScriptDelegate;
	
	UFUNCTION(Category = "Inventory", BlueprintNativeEvent, meta = (DisplayName = "OnPickupItem"))
	void K2_OnPickupItem(const FInventoryItem& InItem);

	UFUNCTION(Category = "Inventory", BlueprintNativeEvent, meta = (DisplayName = "OnDropItem"))
	void K2_OnDropItem(const FInventoryItem& InItem, const FTransform& InTransform, float InInstigatorDropImpulseMul);
//~ End Inventory

//~ Begin Movement
public:
	
	UFUNCTION(Category = "Movement", BlueprintCallable, meta = (KeyWords = "GetCharacterMovementComponent"))
	class UIDCMC_Base* GetBaseCMC() const { return BaseCMC; }

protected:

	UPROPERTY()
	TObjectPtr<class UIDCMC_Base> BaseCMC;
//~ End Movement

//~ Begin Jump
protected:
	void Jump() override; // ACharacter
	void Landed(const FHitResult& InHitResult) override; // ACharacter

	UPROPERTY(Category = "Jump | Fall", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float FallDamageMinVelocity;

	UPROPERTY(Category = "Jump | Fall", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float FallDamageInitial;
//~ End Jump

//~ Begin Meshes
public:

	UFUNCTION(Category = "Meshes", BlueprintCallable)
	virtual class UFirstPersonMeshComponent* GetFirstPersonMesh() const { return nullptr; }

	UFUNCTION(Category = "Meshes", BlueprintCallable)
	virtual USkeletalMeshComponent* GetThirdPersonMesh() const { return GetMesh(); }
//~ End Meshes

//~ Begin AI
public:

	UFUNCTION(Category = "AI", BlueprintCallable)
	UBehaviorTree* GetDefaultBehaviorTree() const { return DefaultBehaviorTree; }

protected:
	
	UPROPERTY(Category = "AI", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UNavigationInvokerComponent> NavigationInvokerComponent;

	UPROPERTY(Category = "AI", EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UBehaviorTree> DefaultBehaviorTree;
	
	UPROPERTY(Category = "AI", BlueprintReadOnly)
	TObjectPtr<class UIDCrowdManager> CrowdManager;
//~ End AI
	
//~ Begin Flash
public:
	virtual void ApplyFlash(float InDuration);
//~ End Flash
	
//~ Begin Flashlight
public:
	virtual USpotLightComponent* GetFlashlightComponent() const { return nullptr; }
	virtual void SetFlashlightRotateToView(const bool bNewState);

protected:
	virtual void FlashlightRotateToViewTick(float InDeltaTime);

	UPROPERTY(Category = "Flashlight", BlueprintReadOnly)
	bool bFlashlightRotateToView;
//~ End Flashlight
	
//~ Begin Evasion
protected:

	UFUNCTION(Category = "Evasion", BlueprintNativeEvent, meta = (DisplayName = "OnTraceShootEvade"))
	void K2_OnTraceShootEvade(float InEvadedDamage);
//~ End Evasion

//~ Start Skin
public:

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
	virtual void OnRep_SkinType();
//~ End Skin

//~ Begin Animation
public:

	UFUNCTION(Category = "Animation", BlueprintCallable)
	class UIDAnimInstance_FirstPerson* GetFirstPersonAnimInstance() const;

	UFUNCTION(Category = "Animation", BlueprintCallable)
	class UIDAnimInstance_ThirdPerson* GetThirdPersonAnimInstance() const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	class UIDAnimInstance_Item* GetFirstPersonActiveItemAnimInstance() const;
	
	UFUNCTION(Category = "Inventory", BlueprintCallable)
	class UIDAnimInstance_Item* GetThirdPersonActiveItemAnimInstance() const;

protected:
	
	UPROPERTY(Category = "Animation", BlueprintReadOnly, EditDefaultsOnly)
	FThirdPersonStaticAnimationData DefaultThirdPersonStaticAnimationData;
//~ End Animation

//~ Begin Vehicle
public:

	UFUNCTION(Category = "Vehicle", BlueprintCallable)
	class AIDVehicle* GetActiveVehicle() const { return ActiveVehicle; }

	UFUNCTION(Category = "Vehicle", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryEnterVehicle(class AIDVehicle* InVehicle);

	UFUNCTION(Category = "Vehicle", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryLeaveVehicle();
	
	UPROPERTY(Category = "Vehicle", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> DrivingEffectClass;

protected:
	virtual void HandleEnterVehicle();
	virtual void HandleLeaveVehicle();

	UPROPERTY(ReplicatedUsing = "OnRep_ActiveVehicle")
	TObjectPtr<class AIDVehicle> ActiveVehicle;

	FActiveGameplayEffectHandle DrivingEffectHandle;

	UFUNCTION()
	virtual void OnRep_ActiveVehicle();
//~ End Vehicle

//~ Begin Ladder
public:
	
	UFUNCTION(Category = "Ladder", BlueprintCallable)
	class ALadder_Spline* GetActiveLadder() const { return ActiveLadder; }
	
	UFUNCTION(Category = "Ladder", BlueprintCallable)
	bool IsOnLadder() const;
	
	UFUNCTION(Category = "Ladder", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryEnterLadder(class ALadder_Spline* InLadder);

	UFUNCTION(Category = "Ladder", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryLeaveLadder();

	UFUNCTION(Category = "Ladder", BlueprintCallable, BlueprintAuthorityOnly)
	void OnLeaveLadder();
	
	UPROPERTY(Category = "Ladder", BlueprintAssignable)
	FDefaultEventSignature OnHitLadderEndDelegate;
	
protected:

	UPROPERTY(ReplicatedUsing = "OnRep_ActiveLadder")
	TObjectPtr<class ALadder_Spline> ActiveLadder;

	UFUNCTION()
	virtual void OnRep_ActiveLadder();
//~ End Ladder

//~ Begin Cling
public:
	
	UFUNCTION(Category = "Cling", BlueprintCallable)
	bool IsClinging() const;
	
	UFUNCTION(Category = "Cling", BlueprintCallable)
	bool TryJumpOffClingSurface();
	
protected:
	virtual void OnClingingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);

	//UPROPERTY()
	//bool bClinging;
//~ End Cling
	
//~ Begin Collision
protected:
	
	UPROPERTY(Category = "Collision", BlueprintReadOnly, EditDefaultsOnly)
	FName DefaultCapsuleCollisionProfile;
	
	UPROPERTY(Category = "Collision", BlueprintReadOnly, EditDefaultsOnly)
	FName GhostModeCapsuleCollisionProfile;
	
	UPROPERTY(Category = "Collision", BlueprintReadOnly, EditDefaultsOnly)
	FName CapturingCapsuleCollisionProfile;
	
	UPROPERTY(Category = "Collision", BlueprintReadOnly, EditDefaultsOnly)
	FName DriverCapsuleCollisionProfile;
//~ End Collision

//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameMode> IDGameMode;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameState> IDGameState;
//~ End Cached
};
