// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Lobby.h"

#include "Interfaces/InteractInterface.h"

#include "GameplayFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UGameplayFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

//~ Begin Info
public:

	UFUNCTION(Category = "Info", BlueprintCallable, BlueprintPure)
	static const FText& TryGetPawnDisplayName(APawn* InPawn);

	UFUNCTION(Category = "Info", BlueprintCallable, BlueprintPure)
	static const FText& TryGetPawnDisplayNameFromClass(TSubclassOf<APawn> InPawnClass);
	
	UFUNCTION(Category = "Info", BlueprintCallable, BlueprintPure)
	static const FString& TryGetPawnBotName(APawn* InPawn);

	UFUNCTION(Category = "Info", BlueprintCallable, BlueprintPure)
	static const FString& TryGetPawnBotNameFromClass(TSubclassOf<APawn> InPawnClass);

	UFUNCTION(Category = "Info", BlueprintCallable, BlueprintPure)
	static const FTeamIdentity& TryGetActorTeamIdentity(AActor* InActor);

	UFUNCTION(Category = "Info", BlueprintCallable, BlueprintPure)
	static const FTeamIdentity& TryGetActorTeamIdentityFromClass(TSubclassOf<AActor> InActorClass);

	UFUNCTION(Category = "Info", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InTeamName"))
	static const FTeamDefinition& TryGetTeamDefinitionForTeam(const UObject* InWCO, const FName& InTeamName);

	UFUNCTION(Category = "Info", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO"))
	static void BuildSourceToTargetEvent_PawnDied(
		const UObject* InWCO,
		TSubclassOf<APawn> InDiedPawnClass,
		TSubclassOf<UDamageType> InLastHitByDamageType,
		class AIDPlayerState* InDiedPlayerState,
		APawn* InInstigatorPawn,
		FText& OutSourceText,
		FText& OutEventText,
		TSoftObjectPtr<UTexture2D>& OutEventImage,
		FText& OutTargetText,
		FLinearColor& OutSourceColor,
		FLinearColor& OutEventColor,
		FLinearColor& OutTargetColor
	);

	UFUNCTION(Category = "Info", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO"))
	static void BuildSourceToTargetEvent_Incapped(
		const UObject* InWCO,
		class APlayerCharacter* InPlayerCharacter,
		TSubclassOf<UDamageType> InLastHitByDamageType,
		APawn* InInstigatorPawn,
		FText& OutSourceText,
		FText& OutEventText,
		TSoftObjectPtr<UTexture2D>& OutEventImage,
		FText& OutTargetText,
		FLinearColor& OutSourceColor,
		FLinearColor& OutEventColor,
		FLinearColor& OutTargetColor
	);
	
	UFUNCTION(Category = "Info", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO"))
	static void BuildSourceToTargetEvent_Revived(
		const UObject* InWCO,
		class APlayerCharacter* InRevivedPlayerCharacter,
		class APlayerCharacter* InInstigatorPlayerCharacter,
		FText& OutSourceText, FText& OutEventText,
		TSoftObjectPtr<UTexture2D>& OutEventImage,
		FText& OutTargetText,
		FLinearColor& OutSourceColor,
		FLinearColor& OutEventColor,
		FLinearColor& OutTargetColor
	);
//~ End Info
	
//~ Begin Teams
public:

	UFUNCTION(Category = "Teams", BlueprintCallable, BlueprintPure, meta = (AutoCreateRefTerm = "InA, InB"))
	static bool IsEqualTeamIdentity(const FTeamIdentity& InA, const FTeamIdentity& InB);
//~ End Teams

//~ Begin Trace
public:

	/**
	 *	Advanced version of SphereTrace from KismetSystemLibrary.
	 *	@param InWCO					World Context Object
	 *	@param bInMulti					Set to true to use SphereTraceMulti instead of SphereTraceSingle.
	 *	@param bInHitActorOnce			Set to true to filter secondary actor hits.
	 *	@param InTraceStart				Trace start location
	 *	@param InBaseDirection			Trace base direction
	 *	@param InTraceTypeQuery			Trace channel to use
	 *	@param InTraceDebugData			Optional debug settings
	 *	@param InTraceNum				Number of traces to perform
	 *	@param InRadius					Trace sphere radius
	 *	@param InMaxSpread				Max trace direction deviation in degrees
	 *	@param InMaxRange				Distance of trace from start location
	 *	@param InActorFilterArray		Actors to ignor during trace. Does not seem to work with multi trace
	 *	@param OutTraceEndLocationArray	A list of all traces end locations
	 *	@param OutHitResultArray			A list of all hits
	 *	@return							True if there was a blocking hit, false otherwise.
	 */
	UFUNCTION(Category = "Trace", BlueprintCallable, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InActorFilterArray"))
	static bool SphereTraceAdvanced(const UObject* InWCO, bool bInMulti, bool bInHitActorOnce, FVector InTraceStart, FRotator InBaseDirection, ETraceTypeQuery InTraceTypeQuery, const FTraceDebugData& InTraceDebugData, int32 InTraceNum, float InRadius, float InMaxSpread, float InMaxRange, const TArray<AActor*>& InActorFilterArray, TArray<FVector>& OutTraceEndLocationArray, TArray<FHitResult>& OutHitResultArray);
	
	UFUNCTION(Category = "Trace", BlueprintCallable, BlueprintPure)
	static void GetTraceEndFromTraceStartAndRotation(const FVector& InStart, const FRotator& InRotation, float InDistance, FVector& OutEnd);
//~ End Trace

//~ Begin Visibility
public:

	UFUNCTION(Category = "Trace", BlueprintCallable, BlueprintPure)
	static bool CheckPawnHasLineOfSightTo(const APawn* InPawn, const AActor* ToActor);

	UFUNCTION(Category = "Trace", BlueprintCallable, BlueprintPure)
	static bool CheckPawnArrayHasLineOfSightTo(const TArray<APawn*> InPawnArray, const AActor* ToActor, const bool bCheckAllPawnsHasLOS = false);
//~ End Visibility

//~ Begin Characters
public:
	
	UFUNCTION(Category = "Characters", BlueprintCallable, BlueprintPure)
	static bool IsCharacterInsideWall(class AIDCharacter_Base* InCharacter);
	
	UFUNCTION(Category = "Characters", BlueprintCallable, meta = (WorldContext = "InWCO", DeterminesOutputType = "InCharacterArray"))
	static TArray<class AIDCharacter_Base*> FilterCharactersByVisibility(const UObject* InWCO, const TArray<class AIDCharacter_Base*>& InCharacterArray, const FVector& InCheckLocation, const bool bInExcludeVisible);

	UFUNCTION(Category = "Characters", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", DeterminesOutputType = "InCharacterArray"))
	static TArray<class AIDCharacter_Base*> FilterCharactersByTeam(const TArray<class AIDCharacter_Base*>& InCharacterArray, const FName& InTeamName, const bool bInExcludeTeam);

	UFUNCTION(Category = "Characters", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName", DeterminesOutputType = "InCharacterArray", KeyWords = "FilterCharactersByAI, FilterCharactersByBots"))
	static TArray<class AIDCharacter_Base*> FilterCharactersByHumanity(const TArray<class AIDCharacter_Base*>& InCharacterArray, const bool bInExcludeHumans);

	UFUNCTION(Category = "Characters", BlueprintCallable, BlueprintPure)
	static void GetCharacterSaveData(class AIDCharacter_Base* InCharacter, struct FCharacterSaveData& OutData);

	UFUNCTION(Category = "Characters", BlueprintCallable)
	static void ApplyCharacterSaveData(class AIDCharacter_Base* InCharacter, const struct FCharacterSaveData& InData);
//~ End Characters

//~ Begin Items
public:

	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InName", KeyWords = "GetItemDataAssetFromName"))
	static const class UItemDataAsset* GetItemAssetFromName(const UObject* InWCO, const FName& InName);

	UFUNCTION(Category = "Inventory | Ammo", BlueprintCallable)
	static const class UAmmoDataAsset* GetAmmoAssetByWeaponAsset(const class UWeaponDataAsset* InWeaponAsset);

	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintAuthorityOnly, meta = (WorldContext = "InWCO"))
	static class AIDItem* SpawnItem(const UObject* InWCO, const struct FItemPickupData& InPickupData, const FTransform& InTransform, ESpawnActorCollisionHandlingMethod InCollisionHandlingMethod = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn, const bool bSimulatePhysics = false, const bool bUnlimitedPickup = false, const bool bLockPickUp = false, class AIDCharacter_Base* InInstigator = nullptr, float InDropImpulseMul = -1.0f);
	
	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InLocation, InFilterItemName"))
	static void GetAllItemsInRadius(const UObject* InWCO, const FVector& InLocation, float InRadius, TSubclassOf<class AIDItem> InFilterItemClass, const FName& InFilterItemName, TArray<class AIDItem*>& OutItemArray);
	
	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO"))
	static class AIDItem* GetItemFiltered(const UObject* InWCO, TSubclassOf<class AIDItem> InFilterItemClass, const bool bFindNearest, UPARAM(Ref) struct FItemFilterData& InFilterData);

	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO"))
	static TArray<int32> InitializeAmmoDataForItem(const UObject* InWCO, const class UItemDataAsset* InItemAsset, const bool bInFullAmmo);

	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InWeaponName", KeyWords = "GetCharactersItemNum"))
	static int32 GetCharactersWeaponNum(const UObject* InWCO, const FName& InWeaponName, const TArray<class AIDCharacter_Base*>& InCharacterArray);
	
	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InWeaponName", DeterminesOutputType = "InFilterCharacterClass", DynamicOutputParam = "OutCharacterArray", KeyWords = "GetCharactersWithItem"))
	static void GetCharactersWithWeapon(const UObject* InWCO, const FName& InWeaponName, TSubclassOf<class AIDCharacter_Base> InFilterCharacterClass, TArray<class AIDCharacter_Base*>& OutCharacterArray);

	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InItemName", KeyWords = "GetItemArray, GetWorldItemArray", DeterminesOutputType = "InFilterItemClass", DynamicOutputParam = "OutItemArray"))
	static void GetItemActorArray(const UObject* InWCO, const FName& InItemName, TSubclassOf<class AIDItem> InFilterItemClass, TArray<class AIDItem*>& OutItemArray, const bool bSkipItemsInAcceptors, const bool bOnlyItemsInAcceptors);

	/**
	 *	Removes weapons iterating over all characters in the world
	 *	@param	InFilterWeaponName		Target weapon name, none means any
	 *	@param	InNum					How many weapons to remove, value less than 0 means no limit
	 *	@param	InFilterChClass			Character's class filter
	 *	@param	InFilterTeam			Character's team filter
	 *	@return	How many weapons were removed
	 */
	UFUNCTION(Category = "Items", BlueprintCallable, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InFilterWeaponName, InFilterTeam", InMaxNum = "-1"))
	static int32 RemoveWeaponsFromCharacters(const UObject* InWCO, const FName& InFilterWeaponName, int32 InMaxNum, const bool bInDrop, TSubclassOf<class AIDCharacter_Base> InFilterChClass, const FName& InFilterTeam);
	
	/**
	 *	Removes items iterating over all item actors in the world
	 *	@param	InItemAsset				Target item's asset
	 *	@param	InNum					How many items to remove, value less than 0 means no limit
	 *	@param	InFilterItemClass		Item's class filter
	 *	@return	How many items were removed
	 */
	UFUNCTION(Category = "Items", BlueprintCallable, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InItemName, InFilterTeam", InMaxNum = "-1"))
	static int32 RemoveItemsInWorld(const UObject* InWCO, const FName& InItemName, int32 InMaxNum, TSubclassOf<class AIDItem> InFilterItemClass, const bool bSkipItemsInAcceptors, const bool bOnlyItemsInAcceptors);
//~ End Items
	
//~ Begin Effects
public:

	UFUNCTION(Category = "Effects", BlueprintCallable)
	static FGameplayEffectSpecHandle& SetGameplayEffectPeriod(UPARAM(ref) FGameplayEffectSpecHandle& InEffectHandle, float InNewPeriod);
//~ End Effects

//~ Begin FX
public:

	UFUNCTION(Category = "FX", BlueprintCallable, BlueprintAuthorityOnly, meta = (WorldContext = "InWCO"))
	static void CreateWorldFX_Replicated(const UObject* InWCO, const FVector& InLocation, UNiagaraSystem* InNiagaraFX);
//~ End FX
	
//~ Begin Explosion
public:

	UFUNCTION(Category = "Effects", BlueprintCallable, BlueprintAuthorityOnly, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InActorsToIgnoreArray", AdvancedDisplay = "InDamageTypeClass, InActorsToIgnoreArray, InDamageCauser, InInstigator, InDamagePreventionChannel"))
	static void CreateExplosion_Replicated(const UObject* InWCO, float InBaseDamage, float InMinDamage, const FVector& InOrigin, float InInnerRadius, float InOuterRadius, float InDamageFalloff, TSubclassOf<UIDDamageType_Explosion> InDamageTypeClass, const TArray<AActor*>& InActorsToIgnoreArray, AActor* InDamageCauser = nullptr, AController* InInstigator = nullptr, ECollisionChannel InDamagePreventionChannel = ECC_Visibility, UNiagaraSystem* InExplosionFX = nullptr);
//~ End Explosion
	
//~ Begin Flash
public:

	UFUNCTION(Category = "Flash", BlueprintCallable, BlueprintAuthorityOnly, meta = (WorldContext = "InWCO"))
	static void CreateFlash_Replicated(const UObject* InWCO, const FVector& InLocation, const float InRadius, AController* InEventInstigator, AActor* InFlashCauser, float InFlashMaxDuration, UNiagaraSystem* InExplosionFX);

	UFUNCTION(Category = "Flash", BlueprintCallable, BlueprintAuthorityOnly, meta = (WorldContext = "InWCO"))
	static void CreateFlashImpactOnly(const UObject* InWCO, const FVector& InLocation, const float InRadius, AController* InEventInstigator, AActor* InFlashCauser, float InFlashMaxDuration);
//~ End Flash

//~ Begin Sequencer
public:

	UFUNCTION(Category = "Sequencer", BlueprintCallable, BlueprintAuthorityOnly, meta = (AutoCreateRefTerm = "InTeamFilterArray"))
	static void PlaySequence_Replicated(class ULevelSequencePlayer* InSequencePlayer, const TArray<FName>& InTeamFilterArray);

	UFUNCTION(Category = "Sequencer", BlueprintCallable, BlueprintAuthorityOnly, meta = (WorldContext = "InWCO"))
	static void StopCurrentSequence_Replicated(const UObject* InWCO);
//~ End Sequencer
	
//~ Begin Damage
public:

	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintAuthorityOnly)
	static float ApplyPointDamage(AActor* InSourceActor, AActor* InTargetActor, float InDamage, const FVector& InHitFromDirection, const FHitResult& InHitResult, AController* InInstigator, TSubclassOf<UDamageType> InDamageTypeClass);
	
	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintAuthorityOnly)
	static void HandleFirearmBulletHit(UIDASC_Base* InShootingASC, const FHitResult& InHitResult, const class UFirearmDataAsset* InFirearmAsset);
	
	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintAuthorityOnly)
	static void HandleMeleeSwingHit(UIDASC_Character* InSwingingASC, const FHitResult& InHitResult, const UMeleeDataAsset* InMeleeAsset);
	
	UFUNCTION(Category = "Damage", BlueprintCallable, BlueprintAuthorityOnly)
	static void HandleShoveHit(UIDASC_Character* InShovingASC, const FHitResult& InHitResult, const FShoveData& InShoveData);
//~ End Damage

//~ Begin Interact
public:

	UFUNCTION(Category = "Interact", BlueprintCallable, meta = (WorldContext = "InWCO", DeterminesOutputType = "InActorArray"))
	static TArray<AActor*> FilterActorsByCanInteract(const UObject* InWCO, TScriptInterface<IInteractInterface> InSourceInteractInterface, const TArray<AActor*>& InActorArray, const bool bReverseCondition, const bool bInReturnAllInsteadOfNothing = false, const bool bInReturnFirstValidActor = false);

	UFUNCTION(Category = "Interact", BlueprintCallable, meta = (WorldContext = "InWCO"))
	static bool TryStartInteract(const UObject* InWCO, TScriptInterface<IInteractInterface> InSourceInteractInterface, TScriptInterface<IInteractInterface> InTargetInteractInterface, FInteractData& OutInteractData);

	UFUNCTION(Category = "Interact", BlueprintCallable, meta = (WorldContext = "InWCO"))
	static bool TryFinishInteract(const UObject* InWCO, TScriptInterface<IInteractInterface> InSourceInteractInterface, const FVector& InTargetInteractLocation, const bool bInWasCancelled);

	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InTraceDebugData, InActorFilterArray"))
	static TScriptInterface<IInteractInterface> TryGetInteractTargetInLocation(const UObject* InWCO, const FVector& InLocation, const float InRadius, const FTraceDebugData& InTraceDebugData, const TArray<AActor*>& InActorFilterArray);
//~ End Interact

//~ Begin Firearm
public:

	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintPure)
	static float GetCharacterFirearmSpread(const UIDASC_Character* InCharacterASC, UCharacterMovementComponent* InCharacterMovement, const class UFirearmDataAsset* InFirearmAsset, const bool bInWithLastTimeShootAdditive);
	
	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintPure)
	static float GetCharacterFirearmLastTimeShootSpreadAdditive(const UIDASC_Character* InCharacterASC, const class UFirearmDataAsset* InFirearmAsset);
//~ End Firearm
	
//~ Begin Animation
public:

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintPure, meta = (AdvancedDisplay = "InOptionalFallbackValue", KeyWords = "GetDuration"))
	static float GetMontagePlayLength(const UAnimMontage* InMontage, float InTimeMul = 1.0f, float InOptionalFallbackValue = -1.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintPure, meta = (AdvancedDisplay = "InOptionalFallbackValue", KeyWords = "GetDuration"))
	static float GetMontageSectionLength(const UAnimMontage* InMontage, int32 InIndex, float InTimeMul = 1.0f, float InOptionalFallbackValue = -1.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintPure, meta = (KeyWords = "GetRelevantTimingMontage"))
	static UAnimMontage* GetCharacterRelevantTimingMontage(const struct FCharacterMontageData& InData);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintPure, meta = (AdvancedDisplay = "InOptionalFallbackValue", KeyWords = "GetMontage, GetDuration"))
	static float GetCharacterMontagePlayLength(const struct FCharacterMontageData& InData, float InOptionalFallbackValue = -1.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintPure, meta = (AdvancedDisplay = "InOptionalFallbackValue", KeyWords = "GetMontage, GetDuration"))
	static float GetCharacterMontageSectionLength(const struct FCharacterMontageData& InData, int32 InIndex, float InOptionalFallbackValue = -1.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintPure, meta = (KeyWords = "GetRelevantTimingMontage"))
	static UAnimMontage* GetBuildingRelevantTimingMontage(const struct FBuildingMontageData& InData);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintPure, meta = (AdvancedDisplay = "InOptionalFallbackValue", KeyWords = "GetMontage, GetDuration"))
	static float GetBuildingMontagePlayLength(const struct FBuildingMontageData& InData, float InOptionalFallbackValue = -1.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintPure, meta = (AdvancedDisplay = "InOptionalFallbackValue", KeyWords = "GetMontage, GetDuration"))
	static float GetBuildingMontageSectionLength(const struct FBuildingMontageData& InData, int32 InIndex, float InOptionalFallbackValue = -1.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintAuthorityOnly, meta = (AutoCreateRefTerm = "InDeltaRotation"))
	static void AddControllerViewRotation(AController* InController, const FRotator& InDeltaRotation);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintAuthorityOnly, meta = (AutoCreateRefTerm = "InTargetLocation"))
	static void TurnControllerViewRotationToLocation(AController* InController, const FVector& InTargetLocation, float InAlpha = 1.0f);
//~ End Animation

//~ Begin DataTable
public:

	UFUNCTION(Category = "DataTable", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InClassName"))
	static const FCharacterClassData& GetCharacterClassData(const UObject* InWCO, const FName& InClassName);
//~ End DataTable

//~ Begin Physics
public:
	
	UFUNCTION(Category = "Physics", BlueprintCallable, BlueprintAuthorityOnly)
	static void TryApplyHitImpulse(const FHitResult& InHitResult, float InImpulseScale);
//~ End Physics
	
//~ Begin Utility
public:

	UFUNCTION(Category = "Utility", BlueprintCallable, BlueprintPure, meta = (KeyWords = "GetActorArray, GetLocationArray"))
	static void GetLocationsFromActors(const TArray<AActor*>& InActorArray, TArray<FVector>& OutLocationArray);

	UFUNCTION(Category = "Utility", BlueprintCallable)
	static void GetActorAllMaterialsMap(AActor* InActor, TMap<UPrimitiveComponent*, FPrimitiveMaterialData>& OutMaterialMap);

	UFUNCTION(Category = "Utility", BlueprintCallable)
	static void ApplyPrimitiveMaterialData(UPrimitiveComponent* InPrimitiveComponent, const FPrimitiveMaterialData& InPrimitiveMaterialData);
	
	UFUNCTION(Category = "Utility", BlueprintCallable)
	static void ApplyActorAllMaterialsMap(AActor* InActor, const TMap<UPrimitiveComponent*, FPrimitiveMaterialData>& InMaterialMap);
	
	UFUNCTION(Category = "Utility", BlueprintCallable)
	static void SetActorAllMaterials(AActor* InActor, UMaterialInterface* InMaterial);

	UFUNCTION(Category = "Utility", BlueprintCallable, BlueprintPure)
	static bool CheckActorFacingSameDirection(AActor* InFirstActor, AActor* InSecondActor, const float InMaxAngleCos = 0.0f);
//~ End Utility
	
//~ Begin Path
public:

	UFUNCTION(Category = "Path", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO"))
	static void GetNavMeshPathLengthArray(const UObject* InWCO, const TArray<FVector>& InLocationArray, const FVector& InPathEnd, TArray<float>& OutPathLengthArray);

	UFUNCTION(Category = "Path", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO"))
	static double GetNavMeshPathLength(const UObject* InWCO, const FVector& InPathStart, const FVector& InPathEnd, FVector& OutProjectedPathStart, FVector& OutProjectedPathEnd);
//~ End Path

//~ Begin Audio
public:

	//UFUNCTION(Category = Audio, BlueprintCallable, meta = (WorldContext = "InWCO", AdvancedDisplay = "3", UnsafeDuringActorConstruction = "true", KeyWords = "play"))
	//static void PlaySoundWithParametersAtLocation(const UObject* InWCO, USoundBase* Sound, FVector Location, FRotator Rotation, float VolumeMultiplier = 1.0f, float PitchMultiplier = 1.0f, float StartTime = 0.0f, class USoundAttenuation* AttenuationSettings = nullptr, USoundConcurrency* ConcurrencySettings = nullptr, const AActor* OwningActor = nullptr, TArray<FAudioParameter> InParameterArray = TArray<FAudioParameter>());
//~ End Audio

//~ Begin Input
public:

	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic, meta = (AutoCreateRefTerm = "InOptions", KeyWords = "AddInputMappingContextTo"))
	static void AddEnhancedInputMappingContextTo(APlayerController* InPlayerController, const UInputMappingContext* InMappingContext, int32 InPriority, const FModifyContextOptions& InOptions = FModifyContextOptions());

	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic, meta = (AutoCreateRefTerm = "InOptions", KeyWords = "RemoveInputMappingContextFrom"))
	static void RemoveEnhancedInputMappingContextFrom(APlayerController* InPlayerController, const UInputMappingContext* InMappingContext, const FModifyContextOptions& InOptions = FModifyContextOptions());
	
	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintCosmetic, BlueprintPure)
	static void GetActionMappedKeyDisplayName(APlayerController* InPlayerController, const UInputAction* InInputAction, const bool bLongDisplayName, FText& OutDisplayName);
//~ End Input
};
