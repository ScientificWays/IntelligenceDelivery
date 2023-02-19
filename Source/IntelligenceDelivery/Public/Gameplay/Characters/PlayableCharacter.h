// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/GameplayTypes.h"

#include "Framework/FrameworkTypes.h"

#include "Interfaces/TeamInterface.h"
#include "Interfaces/InteractInterface.h"
#include "Interfaces/CharacterInterface.h"

#include "PlayableCharacter.generated.h"

/**
* 
*/
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API APlayableCharacter : public ACharacter, public ICharacterInterface, public ITeamInterface, public IAbilitySystemInterface, public IInteractInterface, public ICrowdAgentInterface
{
	GENERATED_BODY()

public:

	friend class AIDGameMode;

	APlayableCharacter(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Editor
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void Tick(float InDeltaTime) override; // AActor
	virtual void Destroyed() override; // AActor
//~ End Initialize

//~ Begin Info
public:
	bool IsPlayerCharacter() const override { return true; } // ICharacterInterface
	bool IsFullHealth() const override; // ICharacterInterface
	bool IsZeroHealth() const override; // ICharacterInterface
	const FName& GetCharacterType() const override { return CharacterType; } // ICharacterInterface

	UFUNCTION(Category = "Info", BlueprintCallable)
	const FString& GetCharacterBotName() const { return CharacterBotName; }

protected:
	
	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	FName CharacterType;
	
	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	FString CharacterBotName;
//~ End Info

//~ Begin Team
public:
	const FTeamIdentity& GetCharacterTeamIdentity() const override { return GetTeamIdentity(); } // ICharacterInterface
	const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface
	const bool IsEnemy(AController* InController) const override; // ITeamInterface

	UFUNCTION(Category = Team, BlueprintCallable)
	void UpdateLocalTeamBasedData();
//~ End Team
	
//~ Begin Pawn
protected:
	virtual void RecalculateBaseEyeHeight() override; // APawn
//~ End Pawn

//~ Begin Controller
public:
	TScriptInterface<class IControllerInterface> GetControllerInterface() const override { return ControllerInterface; } // ICharacterInterface
	FRotator GetAimRotation() const override { return GetBaseAimRotation(); } // ICharacterInterface
	bool IsPlayerControlled() const override; // APawn
	bool IsBotControlled() const override; // APawn
	void NotifyControllerChanged() override; // APawn
protected:
	void PossessedBy(AController* InController) override; // APawn
	void UnPossessed() override; // APawn
	void OnRep_PlayerState() override; // APawn
	
	//UPROPERTY(Category = "Controller", Replicated, BlueprintReadOnly)
	//float ReplicatedControlPitch;

	//UPROPERTY(Category = "Controller", Replicated, BlueprintReadOnly)
	//float ReplicatedControlYaw;
//~ End Controller

//~ Begin View
public:
	FVector GetPawnViewLocation() const override; // APawn
	FVector GetViewLocation() const override { return GetPawnViewLocation(); } // ICharacterInterface
	bool IsLocallyViewedFirstPerson() const override { return IsLocallyViewed(); } // ICharacterInterface
protected:
	void BecomeViewTarget(APlayerController* InPlayerController) override; // AActor
	void EndViewTarget(APlayerController* InPlayerController) override; // AActor

	UPROPERTY(Category = "View", BlueprintReadOnly)
	class AIDPlayerController* LocalViewingPlayerController;
//~ End View
	
//~ Begin Input
public:

	UFUNCTION(Category = "Input", BlueprintCallable)
	void SetMouseInputScale(float InValue) override { MouseInputScale = InValue; } // ICharacterInterface

protected:
	void SetupPlayerInputComponent(UInputComponent* InInputComponent) override; // APawn
	virtual void InputControllerPitchYaw(const FInputActionInstance& InActionInstance);
	virtual void InputHorizontalMovement(const FInputActionInstance& InActionInstance);
	virtual void InputUsePrimaryPressed();
	virtual void InputUsePrimaryReleased();
	virtual void InputUseSecondaryPressed();
	virtual void InputUseSecondaryReleased();
	virtual void InputJumpPressed();
	virtual void InputJumpReleased();
	virtual void InputCrouchPressed();
	virtual void InputCrouchReleased();
	virtual void InputInteractPressed();
	virtual void InputInteractReleased();
	virtual void InputReloadPressed();
	virtual void InputReloadReleased();
	virtual void InputSprintPressed();
	virtual void InputSprintReleased();
	virtual void InputWalkPressed();
	virtual void InputWalkReleased();
	virtual void InputShovePressed();
	virtual void InputShoveReleased();
	virtual void InputDropPressed();
	virtual void InputDropReleased();
	virtual void InputFlashlightPressed();
	virtual void InputFlashlightReleased();

	UPROPERTY(Category = "Input", BlueprintReadOnly)
	float MouseInputScale;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputMappingContext> CharacterInputContext;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> ControllerPitchYawAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> HorizontalMovementAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> UsePrimaryAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> UseSecondaryAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> ReloadAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> WalkAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> ShoveAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> DropAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> FlashlightAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> ItemSwitchScrollAction;

	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> ItemSwitchDirectAction;
//~ End Input
	
//~ Begin AbilitySystem
public:
	UAbilitySystemComponent* GetAbilitySystemComponent() const override; // IAbilitySystemInterface
	class UIDASC_Character* GetASC() const override { return AbilitySystemComponent; } // ICharacterInterface

	UFUNCTION(Category = "AbilitySystem", BlueprintCallable)
	virtual void SetHealth(float InNewHealth);
	
	UPROPERTY(Category = "AbilitySystem", BlueprintAssignable)
	FDefaultEventSignature OnDieDelegate;

	FScriptDelegate OnShootScriptDelegate;

protected:
	virtual float TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) override; // AActor
	virtual void UpdateHealthBasedState() {};
	virtual void OnStumbledTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void OnCapturingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void SetupDefaultGameplayEffects();
	virtual void OnPickupItem(const FInventoryItem& InItem) override; // ICharacterInterface
	virtual void OnDropItem(const FInventoryItem& InItem) override; // ICharacterInterface
	virtual void OnHealthChanged(float InNewHealth) override; // ICharacterInterface
	virtual void OnTraceShootEvade(float InEvadedDamage) override { K2_OnTraceShootEvade(InEvadedDamage); } // ICharacterInterface
	virtual void OnDie() override; // ICharacterInterface

	UFUNCTION(Category = "Events", BlueprintImplementableEvent, meta = (DisplayName = "OnSwitchActiveItem"))
	void K2_OnSwitchActiveItem();

	UFUNCTION(Category = "Events", BlueprintImplementableEvent, meta = (DisplayName = "OnPickupItem"))
	void K2_OnPickupItem(const FInventoryItem& InItem);

	UFUNCTION(Category = "Events", BlueprintNativeEvent, meta = (DisplayName = "SpawnDropItem"))
	void K2_SpawnDropItem(const FInventoryItem& InItem);
	
	UFUNCTION(Category = "Events", BlueprintImplementableEvent, meta = (DisplayName = "OnDropItem"))
	void K2_OnTraceShootEvade(float InEvadedDamage);

	UFUNCTION()
	void OnShootCallback();
	
	UPROPERTY(Category = "AbilitySystem", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UIDASC_Character> AbilitySystemComponent;

	UPROPERTY(Category = "AbilitySystem", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> SpawnEffectClass;

	UPROPERTY()
	bool bStumbled;

	UPROPERTY()
	bool bCaptured;

	UPROPERTY()
	bool bCapturing;
//~ End AbilitySystem
	
//~ Begin Jump
protected:
	void Jump() override; // ACharacter
	void Landed(const FHitResult& InHitResult) override; // ACharacter

	UPROPERTY(Category = "Fall", EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UCameraShakeBase> LandCameraShake;

	UPROPERTY(Category = "Fall", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.01"))
	float FallShakeMinVelocity;

	UPROPERTY(Category = "Fall", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float FallShakeStartScale;
	
	UPROPERTY(Category = "Fall", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.01"))
	float FallShakeScaleMul;
	
	UPROPERTY(Category = "Fall", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float FallShakeMinScale;
	
	UPROPERTY(Category = "Fall", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float FallShakeMaxScale;

	UPROPERTY(Category = "Fall", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float FallDamageMinVelocity;

	UPROPERTY(Category = "Fall", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float FallDamageInitial;
//~ End Jump
	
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
	
//~ Begin Meshes
protected:
	class UFirstPersonMeshComponent* GetFirstPersonArms() const override { return FirstPersonArms; }
	USkeletalMeshComponent* GetCharacterMesh() const override { return GetMesh(); }

	UPROPERTY(Category = "Meshes", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UFirstPersonSpringArmComponent> FirstPersonSpringArm;

	UPROPERTY(Category = "Meshes", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UFirstPersonMeshComponent> FirstPersonArms;
//~ End Meshes

//~ Begin AI
public:
	virtual FVector GetCrowdAgentLocation() const override { return GetActorLocation(); } // ICrowdAgentInterface
	virtual FVector GetCrowdAgentVelocity() const override { return GetCharacterMovement() ? GetCharacterMovement()->GetLastUpdateVelocity() : FVector::ZeroVector; } // ICrowdAgentInterface
	virtual void GetCrowdAgentCollisions(float& CylinderRadius, float& CylinderHalfHeight) const override { CylinderRadius = GetCapsuleComponent()->GetScaledCapsuleRadius(); CylinderHalfHeight = GetCapsuleComponent()->GetScaledCapsuleHalfHeight(); } // ICrowdAgentInterface
	virtual float GetCrowdAgentMaxSpeed() const override { return GetCharacterMovement() ? GetCharacterMovement()->GetMaxSpeed() : 0.f; } // ICrowdAgentInterface
	virtual int32 GetCrowdAgentAvoidanceGroup() const override { return 1; } // ICrowdAgentInterface
	virtual int32 GetCrowdAgentGroupsToAvoid() const override { return MAX_int32; } // ICrowdAgentInterface
	virtual int32 GetCrowdAgentGroupsToIgnore() const override { return 0; } // ICrowdAgentInterface
	virtual UBehaviorTree* GetDefaultBehaviorTree() const override { return DefaultBehaviorTree; } // ICharacterInterface
protected:
	
	UPROPERTY(Category = "AI", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UNavigationInvokerComponent> NavigationInvokerComponent;
	
	UPROPERTY(Category = "AI", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UBehaviorTree> DefaultBehaviorTree;
	
	UPROPERTY(Category = "AI", BlueprintReadOnly)
	TObjectPtr<class AIDAIController> BotController;
	
	UPROPERTY(Category = "AI", BlueprintReadOnly)
	TObjectPtr<class UIDCrowdManager> CrowdManager;
//~ End AI

//~ Begin Mood
public:
	
	UFUNCTION(Category = "Mood", BlueprintCallable)
	float GetMoodValue() const { return MoodValue; }
	
	UPROPERTY(Category = "GhostMode", BlueprintAssignable)
	FDefaultEventSignature OnMoodValueChanged;

protected:
	void UpdateMoodValue();
	
	UPROPERTY(ReplicatedUsing = OnRep_MoodValue)
	float MoodValue;

	UFUNCTION()
	virtual void OnRep_MoodValue();

	FTimerHandle UpdateMoodHandle;
//~ End Mood
	
//~ Begin GhostMode
public:
	
	UFUNCTION(Category = "GhostMode", BlueprintCallable)
	bool IsInGhostMode() const { return bGhostMode; }
	
	UFUNCTION(Category = "GhostMode", BlueprintCallable)
	bool CanLeaveGhostMode() const { return bCanLeaveGhostMode; }

	UFUNCTION(Category = "GhostMode", BlueprintCallable)
	virtual void SetGhostMode(const bool InValue);

	UFUNCTION()
	virtual void UpdateGhostModeVisibility();
	
	UFUNCTION(Category = "GhostMode", BlueprintCallable, BlueprintNativeEvent)
	void UpdateCanLeaveGhostMode();

	UPROPERTY(Category = "GhostMode", BlueprintAssignable)
	FDefaultEventSignature OnGhostModeChanged;
	
	UPROPERTY(Category = "GhostMode", BlueprintAssignable)
	FDefaultEventSignature OnCanLeaveGhostModeChanged;

protected:
	virtual void PostGhostModeChanged();
	
	UPROPERTY(Category = "GhostMode", BlueprintReadOnly, EditDefaultsOnly)
	bool bSpawnInGhostMode;
	
	UPROPERTY(Category = "GhostMode", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UMaterialInterface> GhostModeMeshMaterial;

	UPROPERTY(Category = "GhostMode", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UMaterialInterface> GhostModePostProcessMaterial;
	
	UPROPERTY()
	TMap<UPrimitiveComponent*, FPrimitiveMaterialData> DefaultMaterialMap;

	UPROPERTY(ReplicatedUsing = OnRep_GhostMode)
	bool bGhostMode;
	
	UPROPERTY(ReplicatedUsing = OnRep_CanLeaveGhostMode)
	bool bCanLeaveGhostMode;

	float LastCanLeaveGhostModeCheckTime;

	FActiveGameplayEffectHandle GhostModeActiveEffectHandle;

	UFUNCTION()
	virtual void OnRep_GhostMode();

	UFUNCTION()
	virtual void OnRep_CanLeaveGhostMode();
//~ End GhostMode

//~ Begin Outline
protected:
	void UpdateOcclusionOutlineVisibility();
	void AddForcedOutline(int32 InID);
	void RemoveForcedOutline(int32 InID);
	void UpdateForcedOutline();

	UPROPERTY(Category = "Outline", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UMaterialInterface> OcclusionOutlinePostProcessMaterial;

	UPROPERTY(Category = "Outline", BlueprintReadOnly, EditDefaultsOnly)
	bool bTeamBasedOcclusionOutline;

	UPROPERTY(Category = "Outline", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UMaterialInterface> ForcedOutlinePostProcessMaterial;

	TArray<int32> ForcedOutlineIDArray;
	int32 OcclusionOutlineID;
//~ End Outline
	
//~ Begin Incap
public:

	UFUNCTION(Category = "Incap", BlueprintCallable)
	bool IsIncapped() const
	{
		return bIncapped;
	}
	
	UFUNCTION()
	virtual void OnIncapped();

	UFUNCTION(Category = "Incap", BlueprintImplementableEvent, meta = (DisplayName = "OnIncapped"))
	void K2_OnIncapped();

	UFUNCTION(Category = "Incap", BlueprintCallable)
	void Revive() { OnRevived(); };

	UFUNCTION()
	virtual void OnRevived();

	UFUNCTION(Category = "Incap", BlueprintImplementableEvent, meta = (DisplayName = "OnRevived"))
	void K2_OnRevived();

	UPROPERTY(Category = "Incap", BlueprintAssignable)
	FDefaultEventSignature OnIncappedDelegate;

	UPROPERTY(Category = "Incap", BlueprintAssignable)
	FDefaultEventSignature OnRevivedDelegate;

protected:
	void SetIncapCurrentNum(int32 InNum) override; // ICharacterInterface

	UPROPERTY(Category = "Incap", EditDefaultsOnly, BlueprintReadOnly)
	int32 IncapMaxNum;

	UPROPERTY(Category = "Incap", EditDefaultsOnly, BlueprintReadOnly)
	float ReviveTime;
	
	UPROPERTY(Category = "Incap", EditAnywhere, BlueprintReadWrite)
	float IncappedEyeHeight;
	
	UPROPERTY(Replicated)
	int32 IncapCurrentNum;

	UPROPERTY(ReplicatedUsing = OnRep_Incapped)
	bool bIncapped;

	FActiveGameplayEffectHandle IncapEffectHandle;

	FTimerHandle UpdateRevivePercentageHandle;

	UFUNCTION()
	virtual void OnRep_Incapped();
//~ End Incap
	
//~ Begin Animation
protected:

	UPROPERTY(Category = "Animation", EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UAnimInstance> DefaultThirdPersonAnimClass;
	
	UPROPERTY(Category = "Animation", EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UAnimInstance> IncappedThirdPersonAnimClass;
//~ End Animation

//~ Begin Flash
public:
	virtual void ApplyFlash(float InDuration) override; // ICharacterInterface
//~ End Flash

//~ Begin Flashlight
public:
	virtual USpotLightComponent* GetFlashlightComponent() const override { return FlashlightComponent; } // ICharacterInterface
	virtual void SetFlashlightRotateToView(const bool bNewState) override; // ICharacterInterface

protected:
	virtual void FlashlightRotateToViewTick(float InDeltaTime);

	UPROPERTY(Category = "Flashlight", VisibleAnywhere)
	TObjectPtr<USpotLightComponent> FlashlightComponent;

	UPROPERTY(Category = "Flashlight", BlueprintReadOnly)
	bool bFlashlightRotateToView;
//~ End Flashlight
	
//~ Begin Interact
public:
	const FInteractData& GetInteractData() const override { return ReplicatedInteractData; } // IInteractInterface
	void SetInteractData(const FInteractData& InInteractData) override; // IInteractInterface
	bool TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) override; // IInteractInterface
	bool TryFinishReceiveInteract(const bool bWasCancelled) override; // IInteractInterface
protected:

	UPROPERTY(Category = "Interact", ReplicatedUsing = OnRep_ReplicatedInteractData, BlueprintReadOnly)
	FInteractData ReplicatedInteractData;

	UFUNCTION()
	virtual void OnRep_ReplicatedInteractData();
//~ End Interact

//~ Begin Camera
public:

	UFUNCTION(Category = "Camera", BlueprintCallable)
	UCameraComponent* GetCameraComponent() const { return CameraComponent; }

protected:

	UPROPERTY(Category = "Camera", VisibleAnywhere, BlueprintReadOnly)
	UCameraComponent* CameraComponent;
//~ End Camera

//~ Begin UI
public:

	UFUNCTION(Category = "UI", BlueprintCallable)
	virtual FLinearColor GetHealthStateColor() const { return HealthStateColor; }

protected:
	
	UPROPERTY()
	FLinearColor HealthStateColor;
//~ End UI

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class UIDCMC_Base> MovementComponent;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameState> IDGameState;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameMode> IDGameMode;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TScriptInterface<class IControllerInterface> ControllerInterface;
//~ End Cached

//~ Begin Sway
/*public:

	// Only positive values will be applied
	UFUNCTION(Category = "Sway", BlueprintCallable)
	void SetSwayData(float InSwaySpeed = -1.0f, float InSwayRollSpeedMul = -1.0f, float InSwaySpeedRotationMul = -1.0f, float InSwaySpeedRollClamp = -1.0f, float InSwaySpeedPitchDownMul = -1.0f);

protected:

	UFUNCTION()
	void FirstPersonSwayTick(float InDeltaTime);

	UPROPERTY(Category = "Sway", EditAnywhere, BlueprintReadOnly)
	float SwaySpeed;

	UPROPERTY(Category = "Sway", EditAnywhere, BlueprintReadOnly)
	float SwayRollSpeedMul;

	UPROPERTY(Category = "Sway", EditAnywhere, BlueprintReadOnly)
	float SwaySpeedRotationMul;

	UPROPERTY(Category = "Sway", EditAnywhere, BlueprintReadOnly)
	float SwaySpeedRollClamp;

	UPROPERTY(Category = "Sway", EditAnywhere, BlueprintReadOnly)
	float SwaySpeedPitchDownMul;*/
//~ End Sway

//~ Begin Vehicle
protected:
	virtual class AIDVehicle* GetActiveVehicle() const override { return ActiveVehicle; } // ICharacterInterface
	virtual bool TryEnterVehicle(class AIDVehicle* InVehicle) override; // ICharacterInterface
	virtual bool TryLeaveVehicle() override; // ICharacterInterface
	virtual void HandleEnterVehicle();
	virtual void HandleLeaveVehicle();

	UPROPERTY(ReplicatedUsing = OnRep_ActiveVehicle)
	class AIDVehicle* ActiveVehicle;

	UFUNCTION()
	virtual void OnRep_ActiveVehicle();
//~ End Vehicle

//~ Begin Ladder
public:

	virtual class ALadderActor* GetActiveLadder() const override { return ActiveLadder; } // ICharacterInterface
	virtual void SetActiveLadder(class ALadderActor* InLadder) override { ActiveLadder = InLadder; } // ICharacterInterface

	UFUNCTION(Category = "Ladder", BlueprintCallable)
	float GetLadderMovementVerticalSpeed() { return LadderMovementVerticalSpeed; }

	UFUNCTION(Category = "Ladder", BlueprintCallable)
	float GetLadderMovementHorizontalSpeed() { return LadderMovementHorizontalSpeed; }

	UFUNCTION(Category = "Ladder", BlueprintCallable)
	float GetLadderJumpOffForceScale() { return LadderJumpOffForceScale; }

protected:

	UFUNCTION(Category = "Ladder", BlueprintCallable)
	bool CanEnterLadder() { return EnterLadderCooldownTimeLeft <= 0.0f; };

	UFUNCTION(Category = "Ladder", BlueprintCallable)
	void OnLeaveLadder();

	UPROPERTY(ReplicatedUsing = OnRep_ActiveLadder)
	class ALadderActor* ActiveLadder;

	UPROPERTY(Category = "Ladder", EditDefaultsOnly, BlueprintReadOnly)
	float LadderMovementVerticalSpeed; // Units/sec

	UPROPERTY(Category = "Ladder", EditDefaultsOnly, BlueprintReadOnly)
	float LadderMovementHorizontalSpeed; // Units/sec

	UPROPERTY(Category = "Ladder", EditDefaultsOnly, BlueprintReadOnly)
	float LadderJumpOffForceScale;

	UPROPERTY(Category = "Ladder", EditDefaultsOnly, BlueprintReadOnly)
	float EnterLadderCooldown;

	UPROPERTY(BlueprintReadOnly)
	float EnterLadderCooldownTimeLeft;

	UFUNCTION()
	virtual void OnRep_ActiveLadder();
//~ End Ladder

//~ Begin AdvancedMovement
protected:
	virtual bool IsActiveCling() const override { return bActiveCling; } // ICharacterInterface
	virtual void SetActiveCling(bool bActive) override { bActiveCling = bActive; } // ICharacterInterface

	UFUNCTION(Category = "AdvancedMovement", BlueprintCallable)
	void OnEndCling();

	UFUNCTION(Category = "AdvancedMovement", BlueprintImplementableEvent)
	void EndCling();

	UPROPERTY(ReplicatedUsing = OnRep_ActiveLadder)
	bool bActiveCling;

	UPROPERTY(Category = "AdvancedMovement", EditDefaultsOnly, BlueprintReadOnly)
	float ClingedMovementHorizontalSpeed; // Units/sec

	UPROPERTY(Category = "AdvancedMovement", EditDefaultsOnly, BlueprintReadOnly)
	float WallJumpOffForceScale;

	UFUNCTION()
	virtual void OnRep_ActiveCling();

	//UFUNCTION(BlueprintImplementableEvent)
	//void TryOvercomeObstacle();

	//UFUNCTION(BlueprintImplementableEvent)
	//void TryCling();
//~ End AdvancedMovement

//~ Start Skin
public:

	UFUNCTION(Category = "Skin", BlueprintCallable)
	virtual void SetSkinType(ECharacterSkinType InType);

protected:
	
	UFUNCTION(Category = "Skin", BlueprintCallable)
	virtual void UpdateSkinTypeFromLevelScriptActor();

	UPROPERTY(Category = "Skin", EditDefaultsOnly)
	TMap<ECharacterSkinType, FPrimitiveMaterialData> SkinMaterialDataMap;

	UPROPERTY(ReplicatedUsing = OnRep_SkinType)
	ECharacterSkinType SkinType;

	UFUNCTION()
	virtual void OnRep_SkinType();
//~ End Skin
};
