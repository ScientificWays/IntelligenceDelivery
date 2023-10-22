// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/IDGameState_Base.h"

#include "Framework/Types_Framework.h"
#include "Framework/Types_Delegates.h"

#include "Gameplay/Types_Inventory.h"

#include "IDGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPawnDiedSignature, TSubclassOf<APawn>, InDiedPawnClass, TSubclassOf<UDamageType>, InLastHitByDamageType, class AIDPlayerState*, InDiedPlayerState, APawn*, InInstigatorPawn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPlayerCharacterIncappedSignature, class APlayerCharacter*, InPlayerCharacter, TSubclassOf<UDamageType>, InLastHitByDamageType, APawn*, InInstigatorPawn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPlayerCharacterRevivedSignature, class APlayerCharacter*, InRevivedPlayerCharacter, class APlayerCharacter*, InInstigatorPlayerCharacter);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPhaseChangedSignature, const FName&, InOldPhase, const FName&, InNewPhase);

USTRUCT(BlueprintType)
struct FTeamBasedVisibilityActorData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Data", BlueprintReadWrite)
	TObjectPtr<AActor> Actor = nullptr;

	UPROPERTY(Category = "Data", BlueprintReadWrite)
	bool bOnlyVisibleFor = true;
		
	UPROPERTY(Category = "Data", BlueprintReadWrite)
	TArray<FName> FilterTeams = TArray<FName>();

	FORCEINLINE bool operator==(const FTeamBasedVisibilityActorData& InOther) const { return Actor == InOther.Actor; }
	FORCEINLINE bool operator!=(const FTeamBasedVisibilityActorData& InOther) const { return !(*this == InOther); }

	FTeamBasedVisibilityActorData(AActor* InActor = nullptr, const bool bInOnlyVisibleFor = true, TArray<FName> InFilterTeams = {}) : Actor(InActor), bOnlyVisibleFor(bInOnlyVisibleFor), FilterTeams(InFilterTeams) {}

	static FTeamBasedVisibilityActorData Invalid;
};

USTRUCT()
struct FReplicatedSequenceData
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<class ULevelSequencePlayer> SequencePlayer;

	UPROPERTY()
	TArray<FName> TeamFilterArray;

	UPROPERTY()
	double StartWorldTime;
};

/**
 * 
 */
UCLASS(Abstract, HideCategories = ("Collision", "Rendering", "Transformation"), meta = (KismetHideOverrides = "ReceiveAnyDamage, ReceivePointDamage, ReceiveRadialDamage, ReceiveActorBeginOverlap, ReceiveActorEndOverlap, ReceiveHit, ReceiveDestroyed, ReceiveActorBeginCursorOver, ReceiveActorEndCursorOver, ReceiveActorOnClicked, ReceiveActorOnReleased, ReceiveActorOnInputTouchBegin, ReceiveActorOnInputTouchEnd, ReceiveActorOnInputTouchEnter, ReceiveActorOnInputTouchLeave"))
class INTELLIGENCEDELIVERY_API AIDGameState : public AIDGameState_Base
{
	GENERATED_BODY()
		
	friend class AIDGameMode;

public:

	AIDGameState();
	
//~ Begin Initialize
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void PostInitializeComponents() override; // AActor
//~ End Initialize

//~ Begin Game
public:
	virtual void HandleBeginPlay() override; // AGameStateBase
	virtual void BeginPlay() override; // AActor
	virtual void HandleEndGame();

	virtual bool HasMatchStarted() const override; // AGameStateBase
	virtual bool HasMatchEnded() const override; // AGameStateBase

	UFUNCTION(Category = "Game", BlueprintCallable)
	bool HasGameStarted() const { return HasMatchStarted(); }

	UFUNCTION(Category = "Game", BlueprintCallable)
	bool HasGameEnded() const { return HasMatchEnded(); }
	
	UFUNCTION(Category = "Game", BlueprintImplementableEvent, meta = (DisplayName = "On Game Started"))
	void K2_PostBeginPlay();
	
	UFUNCTION(Category = "Game", BlueprintImplementableEvent, meta = (DisplayName = "On Game Ended"))
	void K2_OnGameEnded();
	
	UPROPERTY(Category = "Game", BlueprintAssignable, meta = (DisplayName = "On Game Started"))
	FDefaultEventSignature OnGameStartedDelegate;
	
	UPROPERTY(Category = "Game", BlueprintAssignable, meta = (DisplayName = "On Game Ended"))
	FDefaultEventSignature OnGameEndedDelegate;
	
protected:
	virtual void OnRep_ReplicatedHasBegunPlay() override; // AGameStateBase
	virtual void OnRep_ReplicatedWorldTimeSecondsDouble(); // AGameStateBase
	
	UPROPERTY(Transient, ReplicatedUsing = "OnRep_GameEnded")
	bool bGameEnded;
	
	UFUNCTION()
	virtual void OnRep_GameEnded();
//~ End Game

//~ Begin Players
public:

	UFUNCTION(Category = "Players", BlueprintCallable)
	const TArray<class AIDPlayerController*>& GetLocalPlayerControllerArray() const { return LocalPlayerControllerArray; }
	
	UFUNCTION(Category = "Players", BlueprintCallable)
	class AIDPlayerController* GetLocalPlayerController(int32 InPlayerIndex = 0) const { return LocalPlayerControllerArray.IsValidIndex(InPlayerIndex) ? LocalPlayerControllerArray[InPlayerIndex] : nullptr; }
	
	UFUNCTION(Category = "Players", BlueprintCallable)
	void AddLocalPlayerController(class AIDPlayerController* InPlayerController);
	
protected:
	void AddPlayerState(APlayerState* InPlayerState) override; // AGameStateBase
	void RemovePlayerState(APlayerState* InPlayerState) override; // AGameStateBase
	
	UPROPERTY(Transient)
	TArray<TObjectPtr<class AIDPlayerController>> LocalPlayerControllerArray;
//~ End Players

//~ Begin Teams
public:

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (KeyWords = "Create, Initialize"))
	FTeamData& AddNewTeam(const FName& InTeamName, int32 InUniqueSlotNum, const TArray<TSubclassOf<class APlayerCharacter>>& InUniqueSlotAllowedClassArray, int32 InMaxHumanPlayers);

	UFUNCTION(Category = "Teams", BlueprintCallable)
	const TArray<FTeamData>& GetTeamDataArray() const { return TeamDataArray; }

	UPROPERTY(Category = "Teams", BlueprintAssignable)
	FDefaultEventSignature OnTeamDataChanged;

protected:
	void RegisterTeams();

	UPROPERTY(ReplicatedUsing = "OnRep_TeamDataArray")
	TArray<FTeamData> TeamDataArray;

	UFUNCTION()
	virtual void OnRep_TeamDataArray();

public:

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const FLobbyTeamUniqueSlotClassData& GetTeamUniqueSlotClassData(const FName& InTeamName) const;

protected:

	// Default value used in PIE
	UPROPERTY(Category = "Teams", BlueprintReadOnly, EditDefaultsOnly)
	TArray<FLobbyTeamUniqueSlotClassData> TeamUniqueSlotClassDataArray;

public:

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const struct FLobbyTeamData& GetLobbyTeamData(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const FTeamData& GetTeamData(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	FTeamData& GetTeamDataEditable(const FName& InTeamName);
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const TArray<FUniqueSlot>& GetTeamUniqueSlotArray(const FName& InTeamName) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	int32 GetTeamUniqueSlotNum(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	const FUniqueSlot& GetTeamUniqueSlot(const FTeamIdentity& InTeamIdentity) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamIdentity"))
	FUniqueSlot& GetTeamUniqueSlotEditable(const FTeamIdentity& InTeamIdentity);
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	int32 GetTeamScore(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (KeyWords = "GetAllTeamMembers, GetTeamMembers"))
	void GetTeamCharacterArray(const TSet<FName>& InTeamSet, TArray<AIDCharacter_Base*>& OutCharacterArray) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", AdvancedDisplay = "bHumansOnly, bSkipIncapped, bOnlyIncapped", KeyWords = "Get, All, Members"))
	void GetTeamPlayerCharacterArray(const FName& InTeamName, TArray<APlayerCharacter*>& OutPlayerCharacterArray, const bool bHumansOnly = false, const bool bSkipIncapped = false, const bool bOnlyIncapped = false) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", AdvancedDisplay = "bHumansOnly", KeyWords = "Get, All, Members"))
	void GetTeamUniqueSlotPlayerCharacterArray(const FName& InTeamName, TArray<APlayerCharacter*>& OutPlayerCharacterArray, const bool bHumansOnly = false) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void GetTeamFreeUniqueSlotIndexArray(const FName& InTeamName, TArray<int32>& OutArray) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void GetTeamPlayerControllerArray(const FName& InTeamName, TArray<class AIDPlayerController*>& OutPlayerControllerArray) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", AdvancedDisplay = "bSkipBotsWithoutPawn, bSkipUniqueSlots"))
	void GetTeamPlayerStateArray(const FName& InTeamName, TArray<class AIDPlayerState*>& OutArray, const bool bSkipBotsWithoutPawn = true, const bool bSkipUniqueSlots = false) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", AdvancedDisplay = "bHumansOnly"))
	void GetTeamUniqueSlotPlayerStateArray(const FName& InTeamName, TArray<class AIDPlayerState*>& OutArray, const bool bHumansOnly = false) const;

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	int32 GetTeamHumanPlayerNum(const FName& InTeamName) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable)
	void GetTeamWithLeastHumanPlayers(FName& OutTeamName, const bool bNoSpectatorTeam = true);
	
	UFUNCTION(Category = "Teams", BlueprintCallable)
	void FilterTeamsHumanPlayers(TArray<FName>& OutTeamNameArray, const bool bNoSpectatorTeam = true);
	
	UFUNCTION(Category = "Teams", BlueprintCallable)
	void FilterTeamsFillPercentage(TArray<FName>& OutTeamNameArray, const bool bNoSpectatorTeam = true);
	
	UFUNCTION(Category = "Teams", BlueprintCallable)
	bool CanPlayerJoinTeam(const class AIDPlayerController* InPlayerController, const FTeamIdentity& InTeamIdentity) const;

	UFUNCTION(Category = "Teams", BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InTeamIdentity", DisplayName = "CanPlayerJoinTeam"))
	bool K2_CanPlayerJoinTeam(const class AIDPlayerController* InPlayerController, const FTeamIdentity& InTeamIdentity) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", AdvancedDisplay = "bHumansOnly"))
	class APlayerCharacter* GetPlayerCharacterFromRandomTeamUniqueSlot(const FName& InTeamName, const bool bHumansOnly) const;
	
	UFUNCTION(Category = "Teams", BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InObserverTeamIdentity, InTargetTeamIdentity", DisplayName = "GetTeamBasedOcclusionOutline"))
	bool K2_GetTeamBasedOcclusionOutline(const FTeamIdentity& InObserverTeamIdentity, const FTeamIdentity& InTargetTeamIdentity, int32& OutOutlineID) const;
//~ End Teams

//~ Begin Teams | Visibility
public:
	
	UFUNCTION(Category = "Teams | Visibility", BlueprintCallable)
	const FTeamBasedVisibilityActorData& GetTeamBasedVisibilityActorData(AActor* InActor) const;
	
	UFUNCTION(Category = "Teams | Visibility", BlueprintCallable, meta = (bOnlyVisibleFor = "true"))
	void RegisterTeamBasedVisibilityActor(AActor* InActor, const bool bOnlyVisibleFor, const TArray<FName>& InFilterTeams);
	
	UFUNCTION(Category = "Teams | Visibility", BlueprintCallable)
	void UnRegisterTeamBasedVisibilityActor(AActor* InActor);
	
	UFUNCTION(Category = "Teams | Visibility", BlueprintCallable)
	void UpdateTeamBasedVisibilityActors(AActor* InSpecificActor = nullptr);
	
protected:
	void UpdateTeamBasedVisibilityActor(const FTeamBasedVisibilityActorData& InData);

	UPROPERTY()
	TArray<FTeamBasedVisibilityActorData> TeamBasedVisibilityActorDataArray;
//~ End Teams | Visibility

//~ Begin Damage
public:

	UFUNCTION(Category = "Damage", BlueprintCallable)
	bool ShouldAlwaysEvadeDamageFromFriendlyBots() const { return bAlwaysEvadeDamageFromFriendlyBots; }

	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetTeamDamageMultiplier"))
	float K2_GetTeamDamageMultiplier(const FName& InSourceTeam, const FName& InTargetTeam) const;
	
	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetBoneDamageMultiplier"))
	float K2_GetBoneDamageMultiplier(const FName& InTargetBoneName) const;
	
	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "AdjustFallDamage"))
	float K2_AdjustFallDamage(class AIDCharacter_Base* InCharacter, float InDamage, float InFallVelocty, const FHitResult& InHitResult) const;
	
	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintAuthorityOnly)
	void OnCharacterTookDamage(class AIDCharacter_Base* InTargetCharacter, class AIDCharacter_Base* InInstigatorCharacter, float InDamage);
	
	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintAuthorityOnly)
	void OnCharacterBlockedDamage(class AIDCharacter_Base* InTargetCharacter, class AIDCharacter_Base* InInstigatorCharacter, float InDamage);
	
	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintAuthorityOnly)
	void OnCharacterEvadedDamage(class AIDCharacter_Base* InTargetCharacter, class AIDCharacter_Base* InInstigatorCharacter, float InDamage);

protected:

	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	bool bAlwaysEvadeDamageFromFriendlyBots;

	// Used for K2_GetTeamDamageMultiplier() default implementation
	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	float FriendlyFireDamageMultiplier;

	// Used for K2_GetBoneDamageMultiplier() default implementation
	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	TSet<FName> HighDamageBoneSet;

	// Used for K2_GetBoneDamageMultiplier() default implementation
	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	float HighDamageBoneMultiplier;

	// Used for K2_GetBoneDamageMultiplier() default implementation
	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	TSet<FName> LowDamageBoneSet;

	// Used for K2_GetBoneDamageMultiplier() default implementation
	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	float LowDamageBoneMultiplier;
//~ End Damage
	
//~ Begin Death
public:
	void HandlePawnDied(APawn* InDiedPawn);

	UFUNCTION(Category = "Death", BlueprintNativeEvent, BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "ShouldNotifyPawnDied"))
	bool K2_ShouldNotifyPawnDied(APawn* InPawn) const;
	
	UFUNCTION(NetMulticast, UnReliable)
	void NetMulticast_OnPawnDied(TSubclassOf<APawn> InDiedPawnClass, TSubclassOf<UDamageType> InLastHitByDamageType, class AIDPlayerState* InDiedPlayerState, APawn* InInstigatorPawn);

	UFUNCTION(Category = "Death", BlueprintImplementableEvent, BlueprintCallable, meta = (DisplayName = "OnPawnDied"))
	void K2_OnPawnDied(TSubclassOf<APawn> InDiedPawnClass, TSubclassOf<UDamageType> InLastHitByDamageType, class AIDPlayerState* InDiedPlayerState, APawn* InInstigatorPawn);
	
	UPROPERTY(Category = "Death", BlueprintAssignable)
	FPawnDiedSignature OnPawnDiedDelegate;
//~ End Death

//~ Begin Spectating
public:

	UFUNCTION(Category = "Spectating", BlueprintNativeEvent, BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "GetNextSpectatingViewTargetFor"))
	AActor* K2_GetNextSpectatingViewTargetFor(class AIDPlayerController* InPlayerController, int32 InSwitchDirection);

	UFUNCTION(Category = "Spectating", BlueprintNativeEvent, BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "GetSpectatingViewTargetBlendParams"))
	void K2_GetSpectatingViewTargetBlendParams(class AIDPlayerController* InPlayerController, AActor* InViewTarget, FViewTargetTransitionParams& OutParams);
//~ End Spectating

//~ Begin Incap
public:
	void HandlePlayerCharacterIncapped(class APlayerCharacter* InPlayerCharacter);
	
	UFUNCTION(Category = "Incap", BlueprintNativeEvent, BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "ShouldNotifyPlayerCharacterIncapped"))
	bool K2_ShouldNotifyPlayerCharacterIncapped(class APlayerCharacter* InPlayerCharacter) const;
	
	UFUNCTION(NetMulticast, UnReliable)
	void NetMulticast_OnPlayerCharacterIncapped(class APlayerCharacter* InPlayerCharacter, TSubclassOf<UDamageType> InLastHitByDamageType, APawn* InInstigatorPawn);
	
	UFUNCTION(Category = "Incap", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerCharacterIncapped"))
	void K2_OnPlayerCharacterIncapped(class APlayerCharacter* InPlayerCharacter, TSubclassOf<UDamageType> InLastHitByDamageType, APawn* InInstigatorPawn);
	
	UPROPERTY(Category = "Incap", BlueprintAssignable, meta = (DisplayName = "OnPlayerCharacterIncapped"))
	FPlayerCharacterIncappedSignature OnPlayerCharacterIncappedDelegate;
	
	void HandlePlayerCharacterRevived(class APlayerCharacter* InRevivedPlayerCharacter, class APlayerCharacter* InRevivingPlayerCharacter);
	
	UFUNCTION(Category = "Incap", BlueprintNativeEvent, BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "ShouldNotifyPlayerCharacterRevived"))
	bool K2_ShouldNotifyPlayerCharacterRevived(class APlayerCharacter* InPlayerCharacter) const;
	
	UFUNCTION(NetMulticast, UnReliable)
	void NetMulticast_OnPlayerCharacterRevived(class APlayerCharacter* InRevivedPlayerCharacter, class APlayerCharacter* InInstigatorPlayerCharacter);

	UFUNCTION(Category = "Incap", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerCharacterRevived"))
	void K2_OnPlayerCharacterRevived(class APlayerCharacter* InRevivedPlayerCharacter, class APlayerCharacter* InInstigatorPlayerCharacter);
	
	UPROPERTY(Category = "Incap", BlueprintAssignable, meta = (DisplayName = "OnPlayerCharacterRevived"))
	FPlayerCharacterRevivedSignature OnPlayerCharacterRevivedDelegate;
//~ End Incap

//~ Begin Impact
public:
	
	UFUNCTION(Category = "Impact", BlueprintCallable, BlueprintCosmetic)
	void Local_CreateBulletTracerFX(const FFirearmData& InFirearmData, const FVector& InStart, const FVector& InEnd);
	
	UFUNCTION(Category = "Impact", BlueprintCallable, BlueprintCosmetic)
	void Local_CreateBulletImpactFX(const FFirearmData& InFirearmData, const FHitResult& InHitResult);
	
	UFUNCTION(Category = "Impact", BlueprintCallable, BlueprintCosmetic)
	void Local_CreatePhysicsImpactFX(const FVector& InImpactLocation, const FRotator& InImpactRotation, EPhysicalSurface InSurface, float InImpactVelocity);

protected:
	
	UFUNCTION(Category = "Impact", BlueprintImplementableEvent, meta = (DisplayName = "GetShootTracerImpactDecalMaterialAndFX"))
	void K2_GetShootTracerImpactDecalMaterialAndFX(const FHitResult& InHitResult, const FFirearmData& InFirearmData, UMaterialInterface*& OutMaterial, UNiagaraSystem*& OutFX);

	UPROPERTY(Category = "Impact", EditAnywhere, BlueprintReadWrite)
	float ShootImpactDecalLifeSpan;
	
	UFUNCTION(Category = "Impact", BlueprintImplementableEvent, meta = (DisplayName = "GetPhysicsImpactFX"))
	void K2_GetPhysicsImpactFX(EPhysicalSurface InSurface, int32 InImpactStrength, UNiagaraSystem*& OutImpactParticles, USoundBase*& OutImpactSound);

	//UPROPERTY(Category = "Impact", EditAnywhere, BlueprintReadWrite)
	//float PhysicsImpactLightThreshold;

	UPROPERTY(Category = "Impact", EditAnywhere, BlueprintReadWrite)
	float PhysicsImpactMediumThreshold;

	UPROPERTY(Category = "Impact", EditAnywhere, BlueprintReadWrite)
	float PhysicsImpactHeavyThreshold;
//~ End Impact
	
//~ Begin Flashlight
public:

	// Should be called from flashlight gameplay ability
	UFUNCTION(Category = "Flashlight", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterActivateFlashlight"))
	bool K2_CanCharacterActivateFlashlight(const class AIDCharacter_Base* InCharacter) const;

	// Should be called from flashlight gameplay ability
	UFUNCTION(Category = "Flashlight", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterDeactivateFlashlight"))
	bool K2_CanCharacterDeactivateFlashlight(const class AIDCharacter_Base* InCharacter) const;
//~ End Flashlight
	
//~ Begin FX
public:
	
	UFUNCTION(Category = "FX", NetMulticast, UnReliable)
	void NetMulticast_CreateWorldFX(const FVector& InLocation, UNiagaraSystem* InNiagaraFX);
//~ End FX
	
//~ Begin Explosion
//~ End Explosion
	
//~ Begin Flash
public:

	UFUNCTION(Category = "Flash", BlueprintCallable, BlueprintAuthorityOnly)
	void CreateFlashImpactOnly(const FVector& InLocation, const float InRadius, AController* InEventInstigator, AActor* InFlashCauser, float InFlashMaxDuration);
//~ End Flash

//~ Begin Sequencer
public:
	void SetupAndPlayReplicatedSequence(class ULevelSequencePlayer* InSequencePlayer, const TArray<FName>& InTeamFilterArray);
	void UpdateReplicatedSequenceState();
protected:

	UFUNCTION()
	void ClearReplicatedSequenceData();

	UPROPERTY(ReplicatedUsing = "OnRep_ReplicatedSequenceData")
	FReplicatedSequenceData ReplicatedSequenceData;

	UFUNCTION()
	virtual void OnRep_ReplicatedSequenceData(const FReplicatedSequenceData& InOldReplicatedSequenceData);
//~ End Sequencer
	
//~ Begin Footsteps
public:
	
	UFUNCTION(Category = "Footsteps", BlueprintCallable, meta = (AutoCreateRefTerm = "InSocketName"))
	void OnCharacterStep(AIDCharacter_Base* InCharacter, const FName& InSocketName);

	UFUNCTION(Category = "Footsteps", BlueprintNativeEvent, meta = (DisplayName = "OnCharacterStep"))
	void K2_OnCharacterStep(AIDCharacter_Base* InCharacter, const FName& InSocketName, bool& bTryPlayDefaultStepSound);

	UFUNCTION(Category = "Footsteps", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetSurfaceStepSound"))
	USoundBase* K2_GetSurfaceStepSound(EPhysicalSurface InSurface) const;

	void TryPlayDefaultCharacterStepSound(AIDCharacter_Base* InCharacter, const FName& InSocketName, float InStepStrength = 0.5f);
//~ End Footsteps
	
//~ Begin Interact
public:

	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterPickUpItem"))
	bool K2_CanCharacterPickUpItem(const class AIDCharacter_Base* InCharacter, const class AIDItem* InItem) const;
	
	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterUseSupplyBag"))
	bool K2_CanCharacterUseSupplyBag(const class AIDCharacter_Base* InCharacter, const class AIDSupplyBag* InSupplyBag) const;

	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetInteractMaxDistance"))
	float K2_GetInteractMaxDistance(const TScriptInterface<IInteractInterface>& InSourceInteractInterface) const;
//~ End Interact

//~ Begin Items
public:

	UFUNCTION(Category = "Items", BlueprintNativeEvent, meta = (DisplayName = "GetItemQualityOverrideFor"))
	float K2_GetItemQualityOverrideFor(const APawn* InPawn, const FName& InItemName, float InDefaultQuality) const;
//~ End Items

//~ Begin Vehicles
public:

	UFUNCTION(Category = "Vehicles", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterEnterVehicle"))
	bool K2_CanCharacterEnterVehicle(const class AIDCharacter_Base* InCharacter, const class AIDVehicle* InVehicle) const;
	
	UFUNCTION(Category = "Vehicles", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterLeaveVehicle"))
	bool K2_CanCharacterLeaveVehicle(const class AIDCharacter_Base* InCharacter, const class AIDVehicle* InVehicle) const;
//~ End Vehicles

//~ Begin Phases
public:

	UFUNCTION(Category = "Phases", BlueprintCallable)
	const FName& GetCurrentPhase() const { return CurrentPhase; }
	
	UFUNCTION(Exec, Category = "Phases", BlueprintCallable, BlueprintAuthorityOnly, meta = (KeyWords = "SetPhase, StartPhase", AutoCreateRefTerm = "InNewPhase"))
	void SetCurrentPhase(const FName& InNewPhase);

	// Call order: Ended->Started, AIDGameMode->AIDLevelScriptActor->AIDGameState
	UFUNCTION(Category = "Phases", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseStarted"))
	void K2_OnPhaseStarted(const FName& InPhase);

	// Call order: Ended->Started, AIDGameMode->AIDLevelScriptActor->AIDGameState
	UFUNCTION(Category = "Phases", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseEnded"))
	void K2_OnPhaseEnded(const FName& InPhase);
	
	UPROPERTY(Category = "Phases", BlueprintAssignable)
	FPhaseChangedSignature OnPhaseChangedDelegate;

protected:
	
	UPROPERTY(ReplicatedUsing = "OnRep_CurrentPhase")
	FName CurrentPhase;
	
	UFUNCTION()
	virtual void OnRep_CurrentPhase(const FName& InOldPhase);
//~ End Phases

//~ Begin Widgets
public:

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetHUDWidgetClassForPlayer"))
	TSubclassOf<class UIDWidget_HUD> K2_GetHUDWidgetClassForPlayer(class AIDPlayerController* InPlayerController);
//~ End Widgets

//~ Begin PopUp
public:

	UFUNCTION(Category = "PopUp", BlueprintCallable)
	bool IsPopUpActive() const { return !PopUpInfo.Type.IsNone(); }

	UFUNCTION(Category = "PopUp", BlueprintCallable)
	const FPopUpInfo& GetPopUpInfo() const { return PopUpInfo; }

	UFUNCTION(Category = "PopUp", BlueprintCallable)
	void SetPopUpInfo(const FPopUpInfo& InPopUpInfo) { PopUpInfo = InPopUpInfo; }
	
	UPROPERTY(Category = "PopUp", BlueprintAssignable)
	FDefaultEventSignature OnPopUpInfoChanged;
	
protected:

	UPROPERTY(ReplicatedUsing = "OnRep_PopUpInfo")
	FPopUpInfo PopUpInfo;

	UFUNCTION()
	virtual void OnRep_PopUpInfo();
//~ End PopUp
	
//~ Begin ClassData
public:

	UFUNCTION(Category = "ClassData", BlueprintCallable)
	const FGameStateClassData& GetClassData() const { return ClassData; }

protected:

	UPROPERTY(Category = "ClassData", EditDefaultsOnly)
	FGameStateClassData ClassData;
//~ End ClassData
	
//~ Begin GhostMode
public:

	UFUNCTION(Category = "GhostMode", BlueprintCallable)
	bool IsGhostModeLocked() const { return bGhostModeLocked; }

	UFUNCTION(Category = "GhostMode", BlueprintCallable)
	void SetGhostModeLocked(bool InValue);
	
protected:
	
	UPROPERTY(Replicated)
	bool bGhostModeLocked;
//~ End GhostMode
	
//~ Begin Freeze
public:

	/**	
	* Applies MovementModeNoneEffectClass from class data to freeze all characters
	* When used to unfreeze removes one stack of this effect
	**/
	UFUNCTION(Category = "Freeze", BlueprintCallable)
	void SetAllCharactersFreeze(const bool bFreeze);
//~ End Freeze

//~ Begin Mapping
public:

	UFUNCTION(Category = "Mapping", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterUseButton"))
	bool K2_CanCharacterPressButton(const class AIDCharacter_Base* InCharacter, const class AMeshButton* InButton) const;

	UFUNCTION(Category = "Mapping", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterUseMeshMovable"))
	bool K2_CanCharacterUseMovableMesh(const class AIDCharacter_Base* InCharacter, const class AMeshMovable_Base* InMovableMesh) const;

	UFUNCTION(Category = "Mapping", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterEnterLadder"))
	bool K2_CanCharacterEnterLadder(const class AIDCharacter_Base* InCharacter, const class ALadder_Spline* InLadder) const;

	UFUNCTION(Category = "Mapping", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterLeaveLadder"))
	bool K2_CanCharacterLeaveLadder(const class AIDCharacter_Base* InCharacter, const class ALadder_Spline* InLadder) const;
//~ End Mapping
	
//~ Begin Miscellaneous
public:
	
	UFUNCTION(Category = "Miscellaneous", BlueprintCallable)
	const TArray<FName>& GetPlayersStatTypes() const { return PlayerStatTypes; }
	
protected:

	// Stat types used to get AIDPlayerState stats and build UI
	UPROPERTY(Category = "Miscellaneous", EditDefaultsOnly)
	TArray<FName> PlayerStatTypes;
//~ End Miscellaneous

//~ Begin Settings
public:
	
	UFUNCTION(Category = "Settings", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	bool HasConfigValue(const FName& InKey) const;
	
	UFUNCTION(Category = "Settings", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	const FString& GetConfigStringValue(const FName& InKey) const;
	
	UFUNCTION(Category = "Settings", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	int32 GetConfigIntValue(const FName& InKey) const;
	
	UFUNCTION(Category = "Config", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	float GetConfigFloatValue(const FName& InKey) const;
	
	UFUNCTION(Category = "Config", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	bool GetConfigBoolValue(const FName& InKey) const;

	UPROPERTY(Category = "Settings", Replicated, BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<class UGameModeDataAsset> GameModeDataAsset;

	// Default value used in PIE
	UPROPERTY(Category = "Settings", Replicated, BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<class UConfigDataAsset> ConfigDataAsset;

	// Default value used in PIE
	UPROPERTY(Category = "Settings", Replicated, BlueprintReadOnly, EditDefaultsOnly)
	bool bMarathon;
//~ End Settings
};
