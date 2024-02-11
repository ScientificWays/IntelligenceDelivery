// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

#include "PlayerCharacter.generated.h"

/** Specifies if Player Character will automatically activate Ghost Mode on spawn */
UENUM()
enum class ESpawnInGhostMode : uint8
{
	/** Do not automatically activate Ghost Mode. */
	Disabled,
	/** Only activate Ghost Mode if Character is placed in the world. */
	PlacedInWorld,
	/** Only activate Ghost Mode if Character is spawned after the world has loaded. */
	Spawned,
	/** Ghost Mode is automatically activated whenever Character is created. */
	PlacedInWorldOrSpawned
};

/**
* 
*/
UCLASS(Abstract, Blueprintable)
class INTELLIGENCEDELIVERY_API APlayerCharacter : public AIDCharacter_Base, public ICrowdAgentInterface
{
	GENERATED_BODY()

public:

	friend class AIDGameMode;

	APlayerCharacter(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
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
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void Tick(float InDeltaSeconds) override; // AActor
	virtual void EndPlay(const EEndPlayReason::Type InReason) override; // AActor

	virtual void OnRep_PlayerState() override; // APawn
//~ End Initialize

//~ Begin Commands
private:
	virtual bool ProcessConsoleExec(const TCHAR* InCmd, FOutputDevice& InAr, UObject* InExecutor) override; // UObject
public:

	UFUNCTION(Exec, Category = "Commands", BlueprintCallable, meta = (KeyWords = "PickUp"))
	void Give(const FName& InItemName) { Server_Give(InItemName); }

	UFUNCTION(Server, UnReliable)
	void Server_Give(const FName& InItemName);

	UFUNCTION(Exec, Category = "Commands", BlueprintCallable)
	void Spawn(const FName& InClassName, FName InTeamName) { Server_Spawn(InClassName, InTeamName); }

	UFUNCTION(Server, UnReliable)
	void Server_Spawn(const FName& InClassName, const FName& InTeamName);

	UFUNCTION(Exec, Category = "Commands", BlueprintCallable)
	void SpawnSquad(const FName& InNPCClass, int32 InSquadSize, const FName& InSpawnPointTag, int32 InMaxSpawnPoints) { Server_SpawnSquad(InNPCClass, InSquadSize, InSpawnPointTag, InMaxSpawnPoints); }

	UFUNCTION(Server, UnReliable)
	void Server_SpawnSquad(const FName& InNPCClass, int32 InSquadSize, const FName& InSpawnPointTag, int32 InMaxSpawnPoints);

	UFUNCTION(Exec, Category = "Commands", BlueprintCallable)
	void ThirdPersonView(const bool bInEnable) { Server_ThirdPersonView(bInEnable); }

	UFUNCTION(Server, UnReliable)
	void Server_ThirdPersonView(const bool bInEnable);

	UFUNCTION(Exec, Category = "Commands", BlueprintCallable)
	void Invulnerable(const bool bInEnable) { Server_Invulnerable(bInEnable); }

	UFUNCTION(Server, UnReliable)
	void Server_Invulnerable(const bool bInEnable);

	UFUNCTION(Exec, Category = "Commands", BlueprintCallable)
	void NoTarget(const bool bInEnable) { Server_NoTarget(bInEnable); }

	UFUNCTION(Server, UnReliable)
	void Server_NoTarget(const bool bInEnable);

	UFUNCTION(Exec, Category = "Commands", BlueprintCallable)
	void DebugTeleport(const FName& InTeleportLabel, const FName& InOptions) { Server_DebugTeleport(InTeleportLabel, InOptions); }

	UFUNCTION(Server, UnReliable)
	void Server_DebugTeleport(const FName& InTeleportLabel, const FName& InOptions);
//~ End Commands
	
//~ Begin Interact
public:

	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetTargetReviveSpeedMul"))
	float BP_GetTargetReviveSpeedMul(const TScriptInterface<IInteractInterface>& InTargetInteractInterface) const;

	virtual void SetInteractData(const FInteractData& InInteractData) override; // IInteractInterface
	virtual bool CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const override; // IInteractInterface
	virtual bool OnReceiveInteractStart(TScriptInterface<IInteractInterface> InSourceInteractInterface) override; // IInteractInterface
	virtual bool OnReceiveInteractFinish(const bool bInWasCancelled) override; // IInteractInterface
protected:
	virtual void OnRep_ReplicatedInteractData(const FInteractData& InOldInteractData) override; // AIDCharacter_Base
//~ End Interact

//~ Begin Team
//~ End Team
	
//~ Begin Info
public:
	bool IsPlayerCharacter() const override { return true; } // AIDCharacter_Base

	UFUNCTION(Category = "Info", BlueprintCallable)
	TSoftObjectPtr<UTexture2D> GetCharacterImageIncapped() const { return CharacterImageIncapped; }

protected:

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditAnywhere)
	TSoftObjectPtr<UTexture2D> CharacterImageIncapped;
//~ End Info
	
//~ Begin Pawn
protected:
	virtual void RecalculateBaseEyeHeight() override; // APawn
//~ End Pawn

//~ Begin Controller
protected:
	virtual void PossessedBy(AController* InController) override; // APawn
	virtual void UnPossessed() override; // APawn
//~ End Controller
	
//~ Begin PlayerState
public:
	virtual void HandleStateFullUpdate() override; // AIDCharacter_Base
//~ End PlayerState

//~ Begin View
public:
	virtual FRotator GetViewRotation() const override; // APawn
	virtual FVector GetPawnViewLocation() const override; // APawn

	virtual FRotator GetCameraSpringArmRotation() const;

	virtual bool IsInThirdPersonView(class AIDPlayerController* InLocalViewingPlayer) const override; // AIDCharacter_Base
	virtual bool IsLocallyViewedFirstPerson() const override { return bIsLocalFirstPersonViewTarget; } // AIDCharacter_Base
	virtual bool IsLocallyViewedThirdPerson() const override { return bIsLocalViewTarget && !bIsLocalFirstPersonViewTarget; } // AIDCharacter_Base
	virtual void AddFirstPersonComponent(UPrimitiveComponent* InComponent) override; // AIDCharacter_Base
	virtual void RemoveFirstPersonComponent(UPrimitiveComponent* InComponent) override; // AIDCharacter_Base
	virtual void AddThirdPersonComponent(UPrimitiveComponent* InComponent) override; // AIDCharacter_Base
	virtual void RemoveThirdPersonComponent(UPrimitiveComponent* InComponent) override; // AIDCharacter_Base
	
	UFUNCTION(Category = "View", BlueprintCallable)
	UCameraSpringArmComponent* GetCameraSpringArm() const { return CameraSpringArm; }
	
	UFUNCTION(Category = "View", BlueprintCallable)
	UCameraComponent* GetCameraComponent() const { return CameraComponent; }
	
	UFUNCTION(Category = "View", BlueprintCallable)
	TArray<class AIDPlayerController*> GetLocalViewingPlayerArray() const { return LocalViewingPlayerArray; }

	virtual void UpdateViewingPlayerAimingState();
	virtual void HandleThirdPersonViewChanged(class AIDPlayerController* InLocalViewingPlayer, const bool bInBlend);
protected:
	void BecomeViewTarget(APlayerController* InPlayerController) override; // AActor
	void EndViewTarget(APlayerController* InPlayerController) override; // AActor

	virtual void CalcCamera(float InDeltaSeconds, FMinimalViewInfo& OutResult) override; // AActor
	virtual bool HasActiveCameraComponent() const override; // AActor
	virtual bool HasActivePawnControlCameraComponent() const override; // AActor

	virtual void OnThirdPersonViewTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);

	UFUNCTION()
	virtual void UpdateThirdPersonViewMeshes();

	UPROPERTY(Category = "View", BlueprintAssignable)
	FDefaultEventSignature OnThirdPersonViewEnableDelegate;
	
	UPROPERTY(Category = "View", BlueprintAssignable)
	FDefaultEventSignature OnThirdPersonViewDisableDelegate;
	
	UPROPERTY(Category = "View", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UCameraSpringArmComponent> CameraSpringArm;

	UPROPERTY(Category = "View", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UCameraComponent> CameraComponent;

	UPROPERTY(Category = "View", BlueprintReadOnly)
	TArray<class AIDPlayerController*> LocalViewingPlayerArray;

	UPROPERTY(Transient)
	uint8 bIsLocalFirstPersonViewTarget:1;
//~ End View
	
//~ Begin Input
public:
	void EnableCharacterSpecificInputContext(APlayerController* InPlayerController);
	void DisableCharacterSpecificInputContext(APlayerController* InPlayerController);
protected:

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputMappingContext> CharacterSpecificInputContext;

public:

	UFUNCTION(Category = "Input", BlueprintCallable)
	void SetMouseInputScale(float InValue) { MouseInputScale = InValue; }

protected:

	UPROPERTY(Category = "Input", BlueprintReadOnly)
	float MouseInputScale;

public:

	UPROPERTY(Category = "Input", BlueprintAssignable)
	FDefaultEventSignature OnForwardInputActiveDelegate;
	
	UPROPERTY(Category = "Input", BlueprintAssignable)
	FDefaultEventSignature OnBackwardInputActiveDelegate;
	
	UPROPERTY(Category = "Input", BlueprintAssignable)
	FDefaultEventSignature OnRightInputActiveDelegate;
	
	UPROPERTY(Category = "Input", BlueprintAssignable)
	FDefaultEventSignature OnLeftInputActiveDelegate;
	
protected:
	virtual void SetupPlayerInputComponent(UInputComponent* InInputComponent) override; // APawn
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
	virtual void InputSpecialPressed();
	virtual void InputSpecialReleased();

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> ControllerPitchYawAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> HorizontalMovementAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> UsePrimaryAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> UseSecondaryAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> ReloadAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> WalkAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> ShoveAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> DropAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> FlashlightAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> SpecialAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> WeaponSwitchScrollAction;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UInputAction> WeaponSwitchDirectAction;
//~ End Input
	
//~ Begin AbilitySystem
public:
	FScriptDelegate UpdateThreatenedPawnArrayScriptDelegate;
protected:
	virtual void OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount) override; // AIDCharacter_Base
	virtual void OnCapturingTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount) override; // AIDCharacter_Base
	virtual void OnIncappedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);

	UFUNCTION()
	void UpdateThreatenedPawnArray();
//~ End AbilitySystem

//~ Begin Health
protected:
	virtual void OnHealthChanged(float InOldHealth, float InNewHealth) override; // AIDCharacter_Base
	virtual void OnZeroHealth(float InOldHealth) override; // AIDCharacter_Base
	virtual void HandleZeroHealthDamageRemainder(float InRemainder, const FReceiveDamageData& InData) override; // IPawnInterface
//~ End Health
	
//~ Begin Death
public:
	virtual void Kill() override; // AIDCharacter_Base
//~ End Death

//~ Begin Jump
protected:
	virtual void Landed(const FHitResult& InHitResult) override; // ACharacter

	UPROPERTY(Category = "Jump | Land", EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UCameraShakeBase> LandCameraShake;

	UPROPERTY(Category = "Jump | Land", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.01"))
	float LandShakeMinVelocity;

	UPROPERTY(Category = "Jump | Land", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float LandShakeStartScale;
	
	UPROPERTY(Category = "Jump | Land", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.01"))
	float LandShakeScaleMul;
	
	UPROPERTY(Category = "Jump | Land", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float LandShakeMinScale;
	
	UPROPERTY(Category = "Jump | Land", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float LandShakeMaxScale;
//~ End Jump
	
//~ Begin Meshes
public:

	UFUNCTION(Category = "Meshes", BlueprintCallable)
	USkeletalMeshComponent* GetFirstPersonLegsMesh() const { return FirstPersonLegsMesh; }
	
protected:
	class UFirstPersonMeshComponent* GetFirstPersonMesh() const override { return FirstPersonMesh; } // AIDCharacter_Base
	virtual void UpdateFirstPersonLegsOffset();
	
	UPROPERTY(Category = "Meshes", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UFirstPersonMeshSpringArmComponent> FirstPersonMeshSpringArm;

	UPROPERTY(Category = "Meshes", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UFirstPersonMeshComponent> FirstPersonMesh;

	UPROPERTY(Category = "Meshes", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> FirstPersonLegsMesh;

	UPROPERTY(Category = "Meshes", BlueprintReadOnly, EditDefaultsOnly)
	FVector FirstPersonLegsOffset;

	bool bFirstPersonLegsOffsetApplied;
//~ End Meshes

//~ Begin Skin
/*public:
	virtual void SetSkinType(ECharacterSkinType InType) override;*/
//~ End Skin

//~ Begin AI
public:
	virtual FVector GetCrowdAgentLocation() const override { return GetActorLocation(); } // ICrowdAgentInterface
	virtual FVector GetCrowdAgentVelocity() const override { return GetCharacterMovement() ? GetCharacterMovement()->GetLastUpdateVelocity() : FVector::ZeroVector; } // ICrowdAgentInterface
	virtual void GetCrowdAgentCollisions(float& CylinderRadius, float& CylinderHalfHeight) const override { CylinderRadius = GetCapsuleComponent()->GetScaledCapsuleRadius(); CylinderHalfHeight = GetDefaultHalfHeight(); } // ICrowdAgentInterface
	virtual float GetCrowdAgentMaxSpeed() const override { return GetCharacterMovement() ? GetCharacterMovement()->GetMaxSpeed() : 0.f; } // ICrowdAgentInterface
	virtual int32 GetCrowdAgentAvoidanceGroup() const override { return 1; } // ICrowdAgentInterface
	virtual int32 GetCrowdAgentGroupsToAvoid() const override { return MAX_int32; } // ICrowdAgentInterface
	virtual int32 GetCrowdAgentGroupsToIgnore() const override { return 0; } // ICrowdAgentInterface
//~ End AI

//~ Begin Mood
public:

	UFUNCTION(Category = "Mood", BlueprintCallable)
	float GetMoodValue() const { return MoodValue; }
	
	UFUNCTION(Category = "Mood", BlueprintCallable)
	bool SetMoodValue(float InValue);

	UPROPERTY(Category = "Mood", EditDefaultsOnly)
	bool bEnableMood;

protected:
	void HandleMoodValueChanged(float InOldValue, float InNewValue);

	UFUNCTION(Category = "Mood", BlueprintImplementableEvent, meta = (DisplayName = "OnMoodValueChanged"))
	void BP_OnMoodValueChanged(float InOldValue, float InNewValue);

	UPROPERTY(ReplicatedUsing = "OnRep_MoodValue")
	float MoodValue;

	UFUNCTION()
	virtual void OnRep_MoodValue(float InOldValue);

	FTimerHandle UpdateMoodHandle;
//~ End Mood
	
//~ Begin GhostMode
public:
	
	UFUNCTION(Category = "GhostMode", BlueprintCallable)
	bool IsInGhostMode() const;
	
	UFUNCTION(Category = "GhostMode", BlueprintCallable)
	bool CanLeaveGhostMode() const { return bCanLeaveGhostMode; }

	UFUNCTION(Category = "GhostMode", BlueprintCallable)
	void ApplyGhostModeEffect();
	
	UFUNCTION(Category = "GhostMode", BlueprintCallable)
	void RemoveGhostModeEffect();

	UPROPERTY(Category = "GhostMode", BlueprintAssignable)
	FDefaultEventSignature OnGhostModeChanged;
	
	UPROPERTY(Category = "GhostMode", BlueprintAssignable, meta = (DisplayName = "On Can Leave Ghost Mode Changed"))
	FDefaultEventSignature OnCanLeaveGhostModeChangedDelegate;

protected:
	virtual void OnGhostModeTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);

	virtual void HandleGhostModeChanged();
	virtual void UpdateGhostModeVisibility();
	
	UFUNCTION(Category = "GhostMode", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "UpdateCanLeaveGhostMode"))
	void BP_UpdateCanLeaveGhostMode();

	void OnCanLeaveGhostModeChanged();

	UPROPERTY(Category = "GhostMode", EditAnywhere, BlueprintReadOnly)
	ESpawnInGhostMode SpawnInGhostMode;
	
	UPROPERTY(Category = "GhostMode", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UMaterialInterface> GhostModeMeshMaterial;

	UPROPERTY(Category = "GhostMode", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UMaterialInterface> GhostModePostProcessMaterial;
	
	UPROPERTY()
	TMap<UPrimitiveComponent*, FPrimitiveMaterialData> DefaultMaterialMap;

	UPROPERTY(ReplicatedUsing = "OnRep_CanLeaveGhostMode")
	bool bCanLeaveGhostMode;

	float LastCanLeaveGhostModeCheckTime;
	bool bApplyGhostModeEffectOnBeginPlay;

	FActiveGameplayEffectHandle Server_GhostModeActiveEffectHandle;

	UFUNCTION()
	virtual void OnRep_CanLeaveGhostMode();
//~ End GhostMode

//~ Begin Incap
public:
	
	UFUNCTION(Category = "Incap", BlueprintCallable)
	bool IsIncapped() const;
	
	UFUNCTION(Category = "Incap", BlueprintCallable)
	bool IsBeingRevived() const;
	
	UFUNCTION(Exec, Category = "Incap", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryIncap();

	UFUNCTION(Exec, Category = "Incap", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryRevive();

	UFUNCTION(Category = "Incap", BlueprintCallable)
	int32 GetCurrentIncapNum() const { return CurrentIncapNum; }
	
	UFUNCTION(Category = "Incap", BlueprintCallable, BlueprintAuthorityOnly)
	void SetCurrentIncapNum(int32 InNum);

	UFUNCTION(Category = "Incap", BlueprintImplementableEvent, meta = (DisplayName = "OnIncapped"))
	void BP_OnIncapped();

	UFUNCTION(Category = "Incap", BlueprintImplementableEvent, meta = (DisplayName = "OnRevived"))
	void BP_OnRevived();

	UPROPERTY(Category = "Incap", BlueprintAssignable)
	FDefaultEventSignature OnIncappedDelegate;

	UPROPERTY(Category = "Incap", BlueprintAssignable)
	FDefaultEventSignature OnRevivedDelegate;

protected:
	virtual void HandleIncappedChanged();

	virtual void OnReviveStart();
	virtual void OnReviveEnd();

	virtual void OnBeingRevivedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount);
	virtual void HandleBeingRevivedChanged();

	UPROPERTY(Category = "Incap", BlueprintReadOnly, EditDefaultsOnly)
	int32 IncapMaxNum;

	UPROPERTY(Category = "Incap", BlueprintReadOnly, EditDefaultsOnly)
	float ReviveTime;
	
	UPROPERTY(Category = "Incap", EditAnywhere, BlueprintReadWrite)
	float IncappedEyeHeight;
	
	UPROPERTY(Replicated)
	int32 CurrentIncapNum;

	FActiveGameplayEffectHandle Server_BeingRevivedEffectHandle;
	FActiveGameplayEffectHandle Server_IncapEffectHandle;
//~ End Incap
	
//~ Begin Outline
protected:
	void AddForcedOutline(int32 InID);
	void RemoveForcedOutline(int32 InID);
	void UpdateOutline();
	void UpdateOcclusionOutline();

	UPROPERTY(Category = "Outline", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UMaterialInterface> OcclusionOutlinePostProcessMaterial;

	UPROPERTY(Category = "Outline", BlueprintReadOnly, EditDefaultsOnly)
	bool bTeamBasedOcclusionOutline;

	UPROPERTY(Category = "Outline", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UMaterialInterface> ForcedOutlinePostProcessMaterial;

	TArray<int32> ForcedOutlineIDArray;
	int32 OcclusionOutlineID;
//~ End Outline
	
//~ Begin Exposure
public:

	UFUNCTION(Category = "Exposure", BlueprintCallable)
	float GetCurrentExposure() const { return CurrentExposure; }

	UFUNCTION(Category = "Exposure", BlueprintCallable)
	void SetCurrentExposure(float InValue) { CurrentExposure = InValue; }

	//UFUNCTION(Category = "Exposure", BlueprintCallable)
	//void GetExposureEnabled(bool bEnabled) const { return bExposureEnabled; }

	//UFUNCTION(Category = "Exposure", BlueprintCallable)
	//void SetExposureEnabled(bool bEnabled) { bExposureEnabled = bEnabled; }

protected:

	//UPROPERTY(Category = "Exposure", EditAnywhere)
	//bool bExposureEnabled;

	UPROPERTY()
	float CurrentExposure;
//~ End Exposure

//~ Begin Animation
public:

	UFUNCTION(Category = "Animation", BlueprintCallable)
	class UIDAnimInstance_FirstPersonLegs* GetFirstPersonLegsAnimInstance() const;

protected:
	virtual void OnThirdPersonMeshAnimInstanceInitialize() override; // AIDCharacter_Base

	UPROPERTY(Category = "Animation", BlueprintReadOnly, EditAnywhere)
	FFirstPersonStaticAnimationData DefaultFirstPersonStaticAnimationData;
	
	UPROPERTY(Category = "Animation", BlueprintReadOnly, EditAnywhere)
	TSubclassOf<UAnimInstance> DefaultThirdPersonAnimClass;

	UPROPERTY(Category = "Animation", BlueprintReadOnly, EditAnywhere)
	TSubclassOf<UAnimInstance> IncappedThirdPersonAnimClass;

//~ End Animation

//~ Begin Flash
public:
	virtual void ApplyFlash(float InDuration) override; // AIDCharacter_Base
//~ End Flash

//~ Begin Flashlight
public:
	virtual USpotLightComponent* GetFlashlightComponent() const override { return FlashlightComponent; } // AIDCharacter_Base
	virtual void SetFlashlightRotateToView(const bool bNewState);
protected:
	virtual void FlashlightRotateToViewTick(float InDeltaSeconds) override; // AIDCharacter_Base

	UPROPERTY(Category = "Flashlight", VisibleAnywhere)
	TObjectPtr<USpotLightComponent> FlashlightComponent;
//~ End Flashlight
	
//~ Begin Vehicle
protected:
	virtual void HandleLeaveVehicle() override; // AIDCharacter_Base
//~ End Vehicle
	
//~ Begin Collision
public:
	virtual void UpdateCapsuleCollisionProfile() override; // AIDCharacter_Base
protected:
	
	UPROPERTY(Category = "Collision", BlueprintReadOnly, EditDefaultsOnly)
	FName GhostCapsuleCollisionProfile;
	
	UPROPERTY(Category = "Collision", BlueprintReadOnly, EditDefaultsOnly)
	FName IncappedCapsuleCollisionProfile;
//~ End Collision

//~ Begin Sway
/*public:

	// Only positive values will be applied
	UFUNCTION(Category = "Sway", BlueprintCallable)
	void SetSwayData(float InSwaySpeed = -1.0f, float InSwayRollSpeedMul = -1.0f, float InSwaySpeedRotationMul = -1.0f, float InSwaySpeedRollClamp = -1.0f, float InSwaySpeedPitchDownMul = -1.0f);

protected:

	UFUNCTION()
	void FirstPersonSwayTick(float InDeltaSeconds);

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
};
