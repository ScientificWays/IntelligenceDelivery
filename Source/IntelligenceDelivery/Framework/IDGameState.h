// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/IDGameState_Base.h"

#include "Framework/Types_Framework.h"
#include "Framework/Types_Delegates.h"

#include "Gameplay/Types_Inventory.h"

#include "IDGameState.generated.h"

USTRUCT(BlueprintType)
struct FPlayerValidStatTypesData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Stats", BlueprintReadOnly, EditDefaultsOnly)
	TArray<FName> ValidStatsArray = TArray<FName>();
};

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

	static const FTeamBasedVisibilityActorData Invalid;
};

USTRUCT()
struct FReplicatedSequenceData
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<class ULevelSequencePlayer> SequencePlayer = nullptr;

	UPROPERTY()
	TArray<FName> TeamFilterArray = TArray<FName>();

	UPROPERTY()
	double StartWorldTime = 0.0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPawnDiedSignature, TSubclassOf<APawn>, InDiedPawnClass, TSubclassOf<UDamageType>, InLastHitByDamageType, class AIDPlayerState*, InDiedPlayerState, APawn*, InInstigatorPawn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPlayerCharacterIncappedSignature, class APlayerCharacter*, InPlayerCharacter, TSubclassOf<UDamageType>, InLastHitByDamageType, APawn*, InInstigatorPawn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPlayerCharacterRevivedSignature, class APlayerCharacter*, InRevivedCharacter, class APlayerCharacter*, InInstigatorPlayerCharacter);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPhaseChangedSignature, const FName&, InOldPhase, const FName&, InNewPhase);

/**
 * 
 */
UCLASS(Abstract, Blueprintable, HideCategories = ("Collision", "Rendering", "Transformation"), meta = (KismetHideOverrides = "ReceiveAnyDamage, ReceivePointDamage, ReceiveRadialDamage, ReceiveActorBeginOverlap, ReceiveActorEndOverlap, ReceiveHit, ReceiveDestroyed, ReceiveActorBeginCursorOver, ReceiveActorEndCursorOver, ReceiveActorOnClicked, ReceiveActorOnReleased, ReceiveActorOnInputTouchBegin, ReceiveActorOnInputTouchEnd, ReceiveActorOnInputTouchEnter, ReceiveActorOnInputTouchLeave"))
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

//~ Begin Travel
public:
	virtual bool BP_ShouldRememberTravelTeamUniqueSlotClassOverrideData_Implementation(const FName& InTeamName, const FUniqueSlot& InUniqueSlot, int32 InSlotIndex) const override; // AIDGameState_Base
//~ End Travel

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
	void BP_PostBeginPlay();
	
	UFUNCTION(Category = "Game", BlueprintImplementableEvent, meta = (DisplayName = "On Game Ended"))
	void BP_OnGameEnded();
	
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

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (KeyWords = "GetAllTeamMembers, GetTeamMembers"))
	void GetTeamCharacterArray(const TSet<FName>& InTeamSet, TArray<AIDCharacter_Base*>& OutCharacterArray) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", AdvancedDisplay = "bHumansOnly, bSkipIncapped, bOnlyIncapped", KeyWords = "Get, All, Members"))
	void GetTeamPlayerCharacterArray(const FName& InTeamName, TArray<class APlayerCharacter*>& OutPlayerCharacterArray, const bool bHumansOnly = false, const bool bSkipIncapped = false, const bool bOnlyIncapped = false) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", AdvancedDisplay = "bHumansOnly", KeyWords = "Get, All, Members"))
	void GetTeamUniqueSlotPlayerCharacterArray(const FName& InTeamName, TArray<class APlayerCharacter*>& OutPlayerCharacterArray, const bool bHumansOnly = false) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void GetTeamPlayerControllerArray(const FName& InTeamName, TArray<class AIDPlayerController*>& OutPlayerControllerArray) const;
	
	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", AdvancedDisplay = "bHumansOnly"))
	class APlayerCharacter* GetPlayerCharacterFromRandomTeamUniqueSlot(const FName& InTeamName, const bool bHumansOnly) const;
	
	UFUNCTION(Category = "Teams", BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InObserverTeamIdentity, InTargetTeamIdentity", DisplayName = "GetTeamBasedOcclusionOutline"))
	bool BP_GetTeamBasedOcclusionOutline(const FTeamIdentity& InObserverTeamIdentity, const FTeamIdentity& InTargetTeamIdentity, int32& OutOutlineID) const;

protected:
	TSubclassOf<class APlayerCharacter> BP_GetNewTeamUniqueSlotFallbackClass_Implementation(const FName& InTeamName, int32 InUniqueSlotIndex) const; // AIDGameState_Base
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
	bool ShouldIgnoreDamageFromFriendlyBots() const { return bIgnoreDamageFromFriendlyBots; }

	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetTeamDamageMul"))
	float BP_GetTeamDamageMul(const FName& InSourceTeam, const FName& InTargetTeam) const;
	
	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetBoneDamageMul"))
	float BP_GetBoneDamageMul(const FName& InTargetBoneName) const;

	/**
	 *	Place to adjust incoming damage AFTER pawn's ASC.
	 *	@param	InPawn					Target pawn
	 *	@param	InDuration				Incoming damage
	 *	@param	InData					Various damage data
	 *	@return	Adjusted damage
	 */
	UFUNCTION(Category = "Damage", BlueprintNativeEvent, meta = (DisplayName = "AdjustIncomingDamage", KeyWords = "AdjustDamage, AdjustTakenDamage"))
	float BP_AdjustIncomingDamage(APawn* InPawn, float InDamage, const struct FReceiveDamageData& InData) const;

	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "PreAdjustFallDamage"))
	float BP_PreAdjustFallDamage(class AIDCharacter_Base* InCharacter, float InDamage, float InFallVelocty, const FHitResult& InHitResult) const;
	
	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintAuthorityOnly)
	void OnCharacterBlockedDamage(class AIDCharacter_Base* InTargetCharacter, class AIDCharacter_Base* InInstigatorCharacter, float InDamage);
	
	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintAuthorityOnly)
	void OnCharacterEvadedDamage(class AIDCharacter_Base* InTargetCharacter, class AIDCharacter_Base* InInstigatorCharacter, float InDamage);

	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintAuthorityOnly)
	void OnCharacterTookDamage(class AIDCharacter_Base* InTargetCharacter, class AIDCharacter_Base* InInstigatorCharacter, float InDamage);

protected:

	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	bool bIgnoreDamageFromFriendlyBots;

	/* Used for BP_GetBoneDamageMul() default implementation */
	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	float FriendlyFireDamageMultiplier;

	/* Used for BP_GetBoneDamageMul() default implementation */
	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	TSet<FName> HighDamageBoneSet;

	/* Used for BP_GetBoneDamageMul() default implementation */
	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	float HighDamageBoneMultiplier;

	/* Used for BP_GetBoneDamageMul() default implementation */
	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	TSet<FName> LowDamageBoneSet;

	/* Used for BP_GetBoneDamageMul() default implementation */
	UPROPERTY(Category = "Damage", BlueprintReadWrite, EditDefaultsOnly)
	float LowDamageBoneMultiplier;
//~ End Damage

//~ Begin Shove
public:

	/**
	 *	Place to adjust incoming shove stumble duration AFTER pawn's ASC.
	 *	@param	InPawn					Target pawn
	 *	@param	InDuration				Incoming stumble duration
	 *	@param	InData					Various shove data
	 *	@return	Adjusted stumble duration
	 */
	UFUNCTION(Category = "Shove", BlueprintNativeEvent, meta = (DisplayName = "AdjustIncomingStumbleDuration", KeyWords = "AdjustStumbleDuration, AdjustTakenStumbleDuration"))
	float BP_AdjustIncomingStumbleDuration(APawn* InPawn, float InDuration, const struct FReceiveShoveData& InData) const;
//~ End Shove

//~ Begin Death
public:
	void HandlePawnDied(APawn* InDiedPawn);

	UFUNCTION(Category = "Death", BlueprintNativeEvent, BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "ShouldNotifyPawnDied"))
	bool BP_ShouldNotifyPawnDied(APawn* InPawn) const;
	
	UFUNCTION(NetMulticast, UnReliable)
	void NetMulticast_OnPawnDied(TSubclassOf<APawn> InDiedPawnClass, TSubclassOf<UDamageType> InLastHitByDamageType, class AIDPlayerState* InDiedPlayerState, APawn* InInstigatorPawn);

	UFUNCTION(Category = "Death", BlueprintImplementableEvent, BlueprintCallable, meta = (DisplayName = "OnPawnDied"))
	void BP_OnPawnDied(TSubclassOf<APawn> InDiedPawnClass, TSubclassOf<UDamageType> InLastHitByDamageType, class AIDPlayerState* InDiedPlayerState, APawn* InInstigatorPawn);
	
	UPROPERTY(Category = "Death", BlueprintAssignable)
	FPawnDiedSignature OnPawnDiedDelegate;
//~ End Death

//~ Begin Spectating
public:

	UFUNCTION(Category = "Spectating", BlueprintNativeEvent, BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "GetNextSpectatingViewTargetFor"))
	AActor* BP_GetNextSpectatingViewTargetFor(class AIDPlayerController* InPlayerController, int32 InSwitchDirection);

	UFUNCTION(Category = "Spectating", BlueprintNativeEvent, BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "GetSpectatingViewTargetBlendParams"))
	void BP_GetSpectatingViewTargetBlendParams(class AIDPlayerController* InPlayerController, AActor* InViewTarget, FViewTargetTransitionParams& OutParams);
//~ End Spectating

//~ Begin Incap
public:
	void HandlePlayerCharacterIncapped(class APlayerCharacter* InPlayerCharacter);
	
	UFUNCTION(Category = "Incap", BlueprintNativeEvent, BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "ShouldNotifyPlayerCharacterIncapped"))
	bool BP_ShouldNotifyPlayerCharacterIncapped(class APlayerCharacter* InPlayerCharacter) const;
	
	UFUNCTION(NetMulticast, UnReliable)
	void NetMulticast_OnPlayerCharacterIncapped(class APlayerCharacter* InPlayerCharacter, TSubclassOf<UDamageType> InLastHitByDamageType, APawn* InInstigatorPawn);
	
	UFUNCTION(Category = "Incap", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerCharacterIncapped"))
	void BP_OnPlayerCharacterIncapped(class APlayerCharacter* InPlayerCharacter, TSubclassOf<UDamageType> InLastHitByDamageType, APawn* InInstigatorPawn);
	
	UPROPERTY(Category = "Incap", BlueprintAssignable, meta = (DisplayName = "OnPlayerCharacterIncapped"))
	FPlayerCharacterIncappedSignature OnPlayerCharacterIncappedDelegate;
	
	void HandlePlayerCharacterRevived(class APlayerCharacter* InRevivedCharacter, class APlayerCharacter* InRevivingCharacter);
	
	UFUNCTION(Category = "Incap", BlueprintNativeEvent, BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "ShouldNotifyPlayerCharacterRevived"))
	bool BP_ShouldNotifyPlayerCharacterRevived(class APlayerCharacter* InPlayerCharacter) const;
	
	UFUNCTION(NetMulticast, UnReliable)
	void NetMulticast_OnPlayerCharacterRevived(class APlayerCharacter* InRevivedCharacter, class APlayerCharacter* InRevivingCharacter);

	UFUNCTION(Category = "Incap", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerCharacterRevived"))
	void BP_OnPlayerCharacterRevived(class APlayerCharacter* InRevivedCharacter, class APlayerCharacter* InRevivingCharacter);

	UFUNCTION(Category = "Incap", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetPlayerCharacterReviveSpeedMul"))
	float BP_GetPlayerCharacterReviveSpeedMul(const class APlayerCharacter* InRevivingCharacter, const class APlayerCharacter* InRevivedCharacter) const;

	UPROPERTY(Category = "Incap", BlueprintAssignable, meta = (DisplayName = "OnPlayerCharacterRevived"))
	FPlayerCharacterRevivedSignature OnPlayerCharacterRevivedDelegate;
//~ End Incap

//~ Begin Impact
public:
	
	UFUNCTION(Category = "Impact", BlueprintCallable, BlueprintCosmetic)
	void Local_CreateBulletTracerFX(const class UFirearmDataAsset* InFirearmAsset, const FVector& InStart, const FVector& InEnd);
	
	UFUNCTION(Category = "Impact", BlueprintCallable, BlueprintCosmetic)
	void Local_CreateBulletImpactFX(const class UFirearmDataAsset* InFirearmAsset, const FHitResult& InHitResult);
	
	UFUNCTION(Category = "Impact", BlueprintCallable, BlueprintCosmetic)
	void Local_CreatePhysicsImpactFX(const FVector& InImpactLocation, const FRotator& InImpactRotation, EPhysicalSurface InSurface, float InImpactVelocity);

protected:
	
	UFUNCTION(Category = "Impact", BlueprintImplementableEvent, meta = (DisplayName = "GetShootTracerImpactDecalMaterialAndFX"))
	void BP_GetShootTracerImpactDecalMaterialAndFX(const FHitResult& InHitResult, const class UFirearmDataAsset* InFirearmAsset, UMaterialInterface*& OutMaterial, UNiagaraSystem*& OutFX);

	UPROPERTY(Category = "Impact", EditAnywhere, BlueprintReadWrite)
	float ShootImpactDecalLifeSpan;
	
	UFUNCTION(Category = "Impact", BlueprintImplementableEvent, meta = (DisplayName = "GetPhysicsImpactFX"))
	void BP_GetPhysicsImpactFX(EPhysicalSurface InSurface, int32 InImpactStrength, UNiagaraSystem*& OutImpactParticles, USoundBase*& OutImpactSound);

	//UPROPERTY(Category = "Impact", EditAnywhere, BlueprintReadWrite)
	//float PhysicsImpactLightThreshold;

	UPROPERTY(Category = "Impact", EditAnywhere, BlueprintReadWrite)
	float PhysicsImpactMediumThreshold;

	UPROPERTY(Category = "Impact", EditAnywhere, BlueprintReadWrite)
	float PhysicsImpactHeavyThreshold;
//~ End Impact
	
//~ Begin Flashlight
public:

	/* Should be called from flashlight gameplay ability */
	UFUNCTION(Category = "Flashlight", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterActivateFlashlight"))
	bool BP_CanCharacterActivateFlashlight(const class AIDCharacter_Base* InCharacter) const;

	/* Should be called from flashlight gameplay ability */
	UFUNCTION(Category = "Flashlight", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterDeactivateFlashlight"))
	bool BP_CanCharacterDeactivateFlashlight(const class AIDCharacter_Base* InCharacter) const;
//~ End Flashlight
	
//~ Begin FX
public:
	
	UFUNCTION(Category = "FX", NetMulticast, UnReliable)
	void NetMulticast_CreateWorldFX(const FVector& InLocation, UNiagaraSystem* InNiagaraFX);
//~ End FX
	
//~ Begin Flash
public:

	UFUNCTION(Category = "Flash", BlueprintCallable, BlueprintAuthorityOnly)
	void CreateFlashImpactOnly(const FVector& InLocation, const float InRadius, AController* InEventInstigator, AActor* InFlashCauser, float InFlashMaxDuration);
//~ End Flash

//~ Begin Sequencer
public:
	void SetupAndPlayReplicatedSequence(class ULevelSequencePlayer* InSequencePlayer, const TArray<FName>& InTeamFilterArray);
	void UpdateReplicatedSequenceState();

	UFUNCTION()
	void ClearReplicatedSequenceData();

protected:

	UPROPERTY(ReplicatedUsing = "OnRep_ReplicatedSequenceData")
	FReplicatedSequenceData ReplicatedSequenceData;

	UFUNCTION()
	virtual void OnRep_ReplicatedSequenceData(const FReplicatedSequenceData& InOldReplicatedSequenceData);
//~ End Sequencer
	
//~ Begin Footsteps
public:
	
	UFUNCTION(Category = "Footsteps", BlueprintCallable, meta = (AutoCreateRefTerm = "InSocketName"))
	void OnCharacterStep(class AIDCharacter_Base* InCharacter, const FName& InSocketName);

	UFUNCTION(Category = "Footsteps", BlueprintNativeEvent, meta = (DisplayName = "OnCharacterStep"))
	void BP_OnCharacterStep(class AIDCharacter_Base* InCharacter, const FName& InSocketName, bool& bOutTryPlayDefaultStepSound);

	UFUNCTION(Category = "Footsteps", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetSurfaceStepSound"))
	USoundBase* BP_GetSurfaceStepSound(EPhysicalSurface InSurface) const;

	void TryPlayDefaultCharacterStepSound(class AIDCharacter_Base* InCharacter, const FName& InSocketName, float InStepStrength = 0.5f);
//~ End Footsteps
	
//~ Begin Interact
public:

	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterPickUpItem"))
	bool BP_CanCharacterPickUpItem(const class AIDCharacter_Base* InCharacter, const class AIDItem* InItem) const;
	
	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterUseSupplyBag"))
	bool BP_CanCharacterUseSupplyBag(const class AIDCharacter_Base* InCharacter, const class AIDSupplyBag* InSupplyBag) const;

	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "AdjustInteractDuration"))
	float BP_AdjustInteractDuration(const TScriptInterface<IInteractInterface>& InSourceInteractInterface, const TScriptInterface<IInteractInterface>& InTargetInteractInterface, float InDuration) const;

	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetInteractMaxDistance"))
	float BP_GetInteractMaxDistance(const TScriptInterface<IInteractInterface>& InSourceInteractInterface) const;
//~ End Interact

//~ Begin Items
public:

	UFUNCTION(Category = "Items", BlueprintNativeEvent, meta = (DisplayName = "GetItemQualityOverrideForPawn"))
	float BP_GetItemQualityOverrideForPawn(const APawn* InPawn, const class UItemDataAsset* InItemAsset) const;
//~ End Items

//~ Begin Vehicles
public:

	UFUNCTION(Category = "Vehicles", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterEnterVehicle"))
	bool BP_CanCharacterEnterVehicle(const class AIDCharacter_Base* InCharacter, const class AIDVehicle* InVehicle) const;
	
	UFUNCTION(Category = "Vehicles", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterLeaveVehicle"))
	bool BP_CanCharacterLeaveVehicle(const class AIDCharacter_Base* InCharacter, const class AIDVehicle* InVehicle) const;
//~ End Vehicles

//~ Begin Phases
public:

	UFUNCTION(Category = "Phases", BlueprintCallable, meta = (AutoCreateRefTerm = "InPhase"))
	bool IsCurrentPhase(const FName& InPhase) const { return CurrentPhase == InPhase; }

	UFUNCTION(Category = "Phases", BlueprintCallable)
	const FName& GetCurrentPhase() const { return CurrentPhase; }
	
	UFUNCTION(Exec, Category = "Phases", BlueprintCallable, BlueprintAuthorityOnly, meta = (KeyWords = "SetPhase, StartPhase", AutoCreateRefTerm = "InNewPhase"))
	void SetCurrentPhase(const FName& InNewPhase);

	/* Call order : Ended->Started, AIDGameMode->AIDLevelScriptActor->AIDGameState */
	UFUNCTION(Category = "Phases", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseStarted"))
	void BP_OnPhaseStarted(const FName& InPhase);

	/* Call order : Ended->Started, AIDGameMode->AIDLevelScriptActor->AIDGameState */
	UFUNCTION(Category = "Phases", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseEnded"))
	void BP_OnPhaseEnded(const FName& InPhase);
	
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
	TSoftClassPtr<class UIDWidget_HUD> BP_GetHUDWidgetClassForPlayer(class AIDPlayerController* InPlayerController);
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
	void SetGhostModeLocked(bool bInLocked);
	
protected:
	
	UPROPERTY(Replicated)
	bool bGhostModeLocked;
//~ End GhostMode
	
//~ Begin Effects
public:

	/**
	 *	Applies MovementModeNoneEffectClass from class data to freeze all characters.
	 *	When used to unfreeze removes one stack of this effect
	 *	@param bInInvulnerable			Whether to apply freeze or to remove it
	 */
	UFUNCTION(Category = "Effects", BlueprintCallable)
	void SetAllCharactersFreeze(const bool bInFreeze);

	/**
	 *	Applies InvulnerableEffectClass from class data to freeze all characters.
	 *	When called with False, removes one stack of this effect
	 *	@param bInInvulnerable			Whether to apply invulnerability or to remove it
	 */
	UFUNCTION(Category = "Effects", BlueprintCallable)
	void SetAllCharactersInvulnerable(const bool bInInvulnerable);
//~ End Effects

//~ Begin Mapping
public:

	UFUNCTION(Category = "Mapping", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterUseButton"))
	bool BP_CanCharacterUseButton(const class AIDCharacter_Base* InCharacter, const class AMeshButton* InButton) const;

	UFUNCTION(Category = "Mapping", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterUseMeshMovable"))
	bool BP_CanCharacterUseMovableMesh(const class AIDCharacter_Base* InCharacter, const class AMeshMovable_Base* InMovableMesh) const;

	UFUNCTION(Category = "Mapping", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterEnterLadder"))
	bool BP_CanCharacterEnterLadder(const class AIDCharacter_Base* InCharacter, const class ALadder_Spline* InLadder) const;

	UFUNCTION(Category = "Mapping", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterLeaveLadder"))
	bool BP_CanCharacterLeaveLadder(const class AIDCharacter_Base* InCharacter, const class ALadder_Spline* InLadder) const;
//~ End Mapping

//~ Begin Stats
public:

	UFUNCTION(Category = "Stats", BlueprintCallable)
	bool IsUsingPerTeamStats() const { return bUsePerTeamStats; }

	UFUNCTION(Category = "Stats", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const FPlayerValidStatTypesData& GetValidStatTypesData(const FName& InTeamName = NAME_None) const;

	UFUNCTION(Category = "Stats", BlueprintCallable, meta = (AutoCreateRefTerm = "InStatType, InTeamName"))
	bool IsValidStatForTeam(const FName& InStatType, const FName& InTeamName) const;

protected:

	UPROPERTY(Category = "Stats", EditDefaultsOnly)
	bool bUsePerTeamStats;

	UPROPERTY(Category = "Stats", EditDefaultsOnly)
	TMap<FName, FPlayerValidStatTypesData> PerTeamValidStatTypesDataMap;
//~ End Stats
};
