// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Audio/Types_Audio.h"

#include "Framework/Types_Framework.h"

#include "Analyst.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogAnalyst, Log, All);

USTRUCT(BlueprintType)
struct FAnalystAIHintData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	TArray<TObjectPtr<class AAIHint>> HintArray;

	static const FAnalystAIHintData Invalid;
};

USTRUCT(BlueprintType)
struct FPawnMovementData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<APawn> Pawn;

	UPROPERTY(BlueprintReadOnly)
	FVector AverageVelocity;

	UPROPERTY(BlueprintReadOnly)
	float AverageSpeed; // Units per second

	UPROPERTY(BlueprintReadOnly)
	TArray<FVector> LastLocationArray;

	UPROPERTY(BlueprintReadOnly)
	TArray<float> LastLocationRecordTimeArray;

	FPawnMovementData() : Pawn(nullptr),
		AverageVelocity(FVector::ZeroVector),
		AverageSpeed(0.0f),
		LastLocationArray(TArray<FVector>()),
		LastLocationRecordTimeArray(TArray<float>())
	{}

	FPawnMovementData(APawn* InPawn, int32 InLastLocationRecordsNum)
	{
		Pawn = InPawn;

		LastLocationArray.Init(FVector::ZeroVector, InLastLocationRecordsNum);
		LastLocationRecordTimeArray.Init(0.0f, InLastLocationRecordsNum);

		AverageVelocity = FVector::ZeroVector;
		AverageSpeed = 0.f;
	}
};

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable, meta = (PrioritizeCategories = "NPCs, Loudness, Path"))
class INTELLIGENCEDELIVERY_API AAnalyst : public AInfo
{
	GENERATED_BODY()

public:

	AAnalyst();

	UFUNCTION(Category = "Analyst", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO"))
	static AAnalyst* GetAnalyst(const UObject* InWCO);
	
//~ Begin Editor
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void Tick(float InDeltaSeconds) override; // AActor
//~ End Initialize

//~ Begin Characters
public:
	const TArray<AIDCharacter_Base*>& GetAliveCharacterArray() const { return AliveCharacterArray; }
	const TArray<AIDCharacter_Base*>& GetCapturedCharacterArray() const { return CapturedCharacterArray; }
	const TArray<APlayerCharacter*>& GetIncappedPlayerCharacterArray() const { return IncappedPlayerCharacterArray; }
	void OnCharacterSpawned(class AIDCharacter_Base* InCharacter);
	void OnCharacterDiedOrEndedPlay(class AIDCharacter_Base* InCharacter);
	void OnCharacterCaptured(class AIDCharacter_Base* InPlayerCharacter);
	void OnCharacterUnCaptured(class AIDCharacter_Base* InPlayerCharacter);
	void OnPlayerCharacterIncapped(class APlayerCharacter* InPlayerCharacter);
	void OnPlayerCharacterRevived(class APlayerCharacter* InPlayerCharacter);

	/**
	 *	Get Pawn array to check their LOS to target character.
	 *	Will NOT be called by default if BP_UpdateCanLeaveGhostMode() was overriden in target character!
	 *	Default implementation gets hostile characters from current AliveCharacterArray.
	 *	@param		InPlayerCharacter	Target character
	 *	@return		Pawn array to check LOS from
	 */
	UFUNCTION(Category = "Characters", BlueprintNativeEvent, meta = (DisplayName = "GetGhostModeCheckPawnsLOSFor"))
	TArray<APawn*> BP_GetGhostModeCheckPawnsLOSFor(class APlayerCharacter* InPlayerCharacter) const;

	UFUNCTION(Category = "Characters", BlueprintCallable, meta = (AutoCreateRefTerm = "InReferenceTeam, InReferenceLocation"))
	TArray<class AIDCharacter_Base*> QueryCharacters(const FName& InReferenceTeam, const bool bInGetFriendlies, const bool bInGetNeutrals, const bool bInGetHostiles, const FVector& InReferenceLocation = FVector::ZeroVector, const float InRadius = -1.0f) const;

protected:

	UFUNCTION(Category = "Characters", BlueprintImplementableEvent, meta = (DisplayName = "OnAliveCharacterArrayUpdated"))
	void BP_OnAliveCharacterArrayUpdated(const TArray<class AIDCharacter_Base*>& InArray);

	UFUNCTION(Category = "Characters", BlueprintImplementableEvent, meta = (DisplayName = "OnCapturedCharacterArrayUpdated"))
	void BP_OnCapturedCharacterArrayUpdated(const TArray<class AIDCharacter_Base*>& InArray);

	UFUNCTION(Category = "Characters", BlueprintImplementableEvent, meta = (DisplayName = "OnIncappedPlayerCharacterArrayUpdated"))
	void BP_OnIncappedPlayerCharacterArrayUpdated(const TArray<class APlayerCharacter*>& InArray);

	UPROPERTY(Category = "Characters", BlueprintReadOnly)
	TArray<class AIDCharacter_Base*> AliveCharacterArray;

	UPROPERTY(Category = "Characters", BlueprintReadOnly)
	TArray<class AIDCharacter_Base*> CapturedCharacterArray;

	UPROPERTY(Category = "Characters", BlueprintReadOnly)
	TArray<class APlayerCharacter*> IncappedPlayerCharacterArray;
//~ End Characters

//~ Begin Hints
public:

	UFUNCTION(Category = "Hints", BlueprintCallable, meta = (AutoCreateRefTerm = "InHintTag", KeyWords = "HasHintData, ContainsHintData"))
	bool HasAIHintData(const FName& InHintTag) const;

	UFUNCTION(Category = "Hints", BlueprintCallable, meta = (AutoCreateRefTerm = "InHintTag", KeyWords = "GetRelevantHintArray"))
	TArray<class AAIHint*> GetAIHintArray(const class AIDAIController* InQuerier, const FName& InHintTag, const bool bInOnlyEnabledHints = true, const bool bInOnlyValidHints = true) const;

	UFUNCTION(Category = "Hints", BlueprintCallable, meta = (AutoCreateRefTerm = "InHintTag", KeyWords = "GetRelevantHintData"))
	const FAnalystAIHintData& GetAIHintData(const FName& InHintTag) const;

	UFUNCTION(Category = "Hints", BlueprintCallable, meta = (KeyWords = "FilterForValidHints"))
	static TArray<class AAIHint*> FilterForValidAIHints(const TArray<AAIHint*>& InHintArray, const class AIDAIController* InQuerier);

	/**
	 *	Get AI Hint for specific AI and specific case tag.
	 *	Default implementation returns random AI Hint with provided tag.
	 *	@param	InQuerierController		Querier AI Controller
	 *	@param	InHintTag			Desired hint type tag
	 *	@return	Relevant AI Hint actor
	 */
	UFUNCTION(Category = "Hints", BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InHintTag", DisplayName = "GetAIHintFor"))
	class AAIHint* BP_GetAIHintFor(const class AIDAIController* InQuerier, const FName& InHintTag) const;

	UFUNCTION(Category = "Hints", BlueprintCallable, meta = (KeyWords = "RegisterHint"))
	void RegisterAIHint(class AAIHint* InHint);

	UFUNCTION(Category = "Hints", BlueprintCallable, meta = (KeyWords = "UnRegisterHint"))
	void UnRegisterAIHint(class AAIHint* InHint);

	UFUNCTION(Category = "Hints", BlueprintImplementableEvent, meta = (DisplayName = "OnAIHintRegistered"))
	void BP_OnAIHintRegistered(class AAIHint* InHint);

	UFUNCTION(Category = "Hints", BlueprintImplementableEvent, meta = (DisplayName = "OnAIHintUnRegistered"))
	void BP_OnAIHintUnRegistered(class AAIHint* InHint);

protected:

	UPROPERTY()
	TMap<FName, FAnalystAIHintData> TagToAIHintMap;
//~ End Hints
	
//~ Begin Follow
public:

	/**
	 *	Get Follow Target for specific AI and specific query type tag.
	 *	Default implementation supports "Map" tag, which returns Follow Target set by current map.
	 *	@param	InQuerier				Querier AI Controller
	 *	@param	InQueryType				Follow query type
	 *	@return	Relevant Follow Target actor
	 */
	UFUNCTION(Category = "Follow", BlueprintCallable, BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InQueryType", DisplayName = "GetRelevantFollowTargetFor"))
	AActor* BP_GetFollowTargetFor(const class AIDAIController* InQuerier, const FName& InQueryType) const;
//~ End Follow
	
//~ Begin Interact
public:

	/**
	 *	Get Interact Target for specific AI and specific query type tag.
	 *	Default implementation supports "Item" tag, which returns nearest pickable item as Interact Target.
	 *	@param	InQuerier				Querier AI Controller
	 *	@param	InQueryType				Interact query type
	 *	@return	Relevant Follow Target actor
	 */
	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (AutoCreateRefTerm = "InQueryType", DisplayName = "GetInteractTargetFor"))
	AActor* BP_GetInteractTargetFor(const class AIDAIController* InQuerier, const FName& InQueryType) const;
//~ End Interact

//~ Begin NPCs
public:
	int32 GetNPCSpawnedRecently() const { return NPCSpawnedRecently; }
	int32 GetNPCDiedRecently() const { return NPCDiedRecently; }
	float GetNPCCounterResetTimeLeft() const { return NPCCounterResetTimeLeft; }
	
	UFUNCTION(Category = "NPCs", BlueprintCallable)
	void OnNPCSpawn(class ANonPlayerCharacter* InCharacter);

	UFUNCTION(Category = "NPCs", BlueprintCallable)
	void OnNPCDied(class ANonPlayerCharacter* InCharacter);

	UPROPERTY(Category = "NPCs", BlueprintReadWrite, EditDefaultsOnly)
	bool bAnalyseNPCs;

protected:
	void AnalyseNPCsTick(float InDeltaSeconds);

	UPROPERTY(Category = "NPCs", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bAnalyseNPCs", ClampMin = "0.001"))
	float NPCCounterResetTime;
	
	UPROPERTY(Category = "NPCs", BlueprintReadOnly)
	int32 NPCSpawnedRecently;

	UPROPERTY(Category = "NPCs", BlueprintReadOnly)
	int32 NPCDiedRecently;

	UPROPERTY(Category = "NPCs", BlueprintReadWrite)
	float NPCCounterResetTimeLeft;

	UPROPERTY(Category = "NPCs", BlueprintReadOnly)
	FTimerHandle NPCCounterResetHandle;
//~ End NPCs
	
//~ Begin Mood
public:

	UFUNCTION(Category = "Mood", BlueprintCallable)
	const TMap<class APlayerCharacter*, FPlayerMoodData>& GetPlayerMoodDataMap() const { return PlayerMoodDataMap; }

	UFUNCTION(Category = "Mood", BlueprintCallable)
	float GetMoodValueOverride() const { return MoodValueOverride; }

	UFUNCTION(Category = "Mood", BlueprintCallable)
	void SetMoodValueOverride(float InValue = -1.0f);

	UFUNCTION(Category = "Mood", BlueprintCallable)
	void RegisterPlayerForMood(class APlayerCharacter* InPlayerCharacter);

	UFUNCTION(Category = "Mood", BlueprintCallable)
	void UnRegisterPlayerFromMood(class APlayerCharacter* InPlayerCharacter);

	UFUNCTION(Category = "Mood", BlueprintCallable, meta = (AutoCreateRefTerm = "InFactorType"))
	void HandlePlayerMoodFactorEvent(class APlayerCharacter* InPlayerCharacter, const FName& InFactorType, float InMagnitude = 1.0f, const EMoodFactorCalcType InCalcType = EMoodFactorCalcType::Set, const bool bInUpdateImmediately = false);

	UPROPERTY(Category = "Mood", BlueprintReadWrite, EditDefaultsOnly)
	bool bAnalyseMood;

protected:
	void AnalyseMoodTick(float InDeltaSeconds);

	UFUNCTION(Category = "Mood", BlueprintCallable)
	void UpdateAllPlayersMoodValues();

	UFUNCTION(Category = "Mood", BlueprintCallable)
	void UpdatePlayerMoodValue(class APlayerCharacter* InPlayerCharacter);

	UPROPERTY(Category = "Mood", EditDefaultsOnly)
	TMap<FName, FMoodFactorData> MoodFactorDataMap;

	/**
	 *	Array of conditions for specific mood values.
	 *	Checks from first to last and stops at first successful match.
	 */
	UPROPERTY(Category = "Mood", EditDefaultsOnly)
	TArray<FMoodConditionsData> MoodConditionsDataArray;

	UPROPERTY(Transient)
	TMap<class APlayerCharacter*, FPlayerMoodData> PlayerMoodDataMap;

	UPROPERTY(Transient)
	float MoodValueOverride;
//~ End Mood

//~ Begin Loudness
public:

	UFUNCTION(Category = "Loudness", BlueprintCallable)
	const TMap<ELoudEventType, float>& GetLoudEventDefaultValues() const { return LoudEventDefaultValues; }

	UFUNCTION(Category = "Loudness", BlueprintCallable)
	float GetCurrentLoudnessValue() const { return CurrentLoudnessValue; }

	UFUNCTION(Category = "Loudness", BlueprintCallable)
	const FVector& GetLastLoudLocation() const { return LastLoudLocation; }

	UFUNCTION(Category = "Loudness", BlueprintCallable)
	void HandleLoundEvent(const AActor* InSource, ELoudEventType InLoudEventType, float InMultiplier = 1.0f);
	
	UFUNCTION(Category = "Loudness", BlueprintCallable)
	void AddLoudnessDirect(float InValue, ELoudEventType InLoudEventType);

	UFUNCTION(Category = "Loudness", BlueprintImplementableEvent, meta = (DisplayName = "OnLoudnessExcess"))
	void BP_OnLoudnessExcess(ELoudEventType InLastLoudEventType);

	UPROPERTY(Category = "Loudness", EditDefaultsOnly, BlueprintReadWrite)
	bool bAnalyseLoudness;

protected:
	void AnalyseLoudnessTick(float InDeltaSeconds);
	
	UFUNCTION(Category = "Loudness", BlueprintImplementableEvent, meta = (DisplayName = "ShouldSupressLoudEvent"))
	bool BP_ShouldSupressLoudEvent(const AActor* InSource, ELoudEventType InLoudEventType, float InMultiplier) const;

	UPROPERTY(Category = "Loudness", BlueprintReadOnly, EditDefaultsOnly)
	TMap<ELoudEventType, float> LoudEventDefaultValues;

	UPROPERTY(Category = "Loudness", EditDefaultsOnly, BlueprintReadWrite, meta = (EditCondition = "bAnalyseLoudness", ClampMin = "0.0"))
	float LoudnessValueResetSpeed;

	UPROPERTY(Category = "Loudness", EditDefaultsOnly, BlueprintReadWrite, meta = (EditCondition = "bAnalyseLoudness", ClampMin = "0.001"))
	float LoudnessValueExcess;

	UPROPERTY(Category = "Loudness", EditDefaultsOnly, BlueprintReadWrite, meta = (EditCondition = "bAnalyseLoudness", ClampMin = "0.001"))
	float MaxLoudnessValue;

	UPROPERTY()
	float CurrentLoudnessValue;

	UPROPERTY()
	FVector LastLoudLocation;
//~ End Loudness

//~ Begin Items
public:

	UFUNCTION(Category = "Items", BlueprintCallable)
	float GetCurrentItemSpawnBonus() const;
//~ End Items
	
//~ Begin Path
public:

	UFUNCTION(Category = "Path", BlueprintCallable)
	float GetCurrentPathPercentage() const { return CurrentPathPercentage; }

	UFUNCTION(Category = "Path", BlueprintCallable)
	float GetCurrentPathLength() const { return CurrentPathLength; }

	UFUNCTION(Category = "Path", BlueprintCallable)
	void SetCurrentPathPercentage(float InPercentage);

	UFUNCTION(Category = "Path", BlueprintCallable)
	void SetAnalysisPathData(TArray<class APathNode*> InUnsortedPathNodeArray);

	UFUNCTION(Category = "Path", BlueprintCallable)
	float GetAnalysisPathPercentageForLocation(const FVector& InLocation) const;

	UFUNCTION(Category = "Path", BlueprintCallable)
	float GetAnalysisPathPercentageForActor(const AActor* InActor) const;

	UFUNCTION(Category = "Path", BlueprintCallable)
	void GetAnalysisPathPercentageForLocationArray(const TArray<FVector>& InLocationArray, TArray<float>& OutPathPercentageArray) const;

	UFUNCTION(Category = "Path", BlueprintCallable)
	void GetAnalysisPathPercentageForActorArray(const TArray<AActor*>& InActorArray, TArray<float>& OutPathPercentageArray) const;

	// OutArray: [0] - Most early and possible location, further descending
	UFUNCTION(Category = "Path", BlueprintCallable)
	void GetNextPossibleGroupLocationArray(const TArray<APlayerCharacter*>& InGroupActorArray, float InDisplacementLength, TArray<FVector>& OutLocationArray);
	
	UFUNCTION(Category = "Path", BlueprintCallable)
	FVector GetGroupCenter(const TArray<APlayerCharacter*>& InGroupActorArray);

	UFUNCTION(Category = "Path", BlueprintCallable)
	FVector GetCurrentGroupMovingDirection(const TArray<APlayerCharacter*>& InGroupActorArray);

	UPROPERTY(Category = "Path", EditDefaultsOnly, BlueprintReadWrite)
	bool bAnalysePath;

protected:

	UPROPERTY()
	float CurrentPathPercentage;

	UPROPERTY()
	float CurrentPathLength;

	UFUNCTION()
	FVector GetSimplifiedDirection2D(const FVector& InDirection);

	// Returns impact points of 5 traces every 45 degrees from InPointFrom, where InDirection is direction of 3rd trace
	UFUNCTION() void GetTraceImpactPointsAhead(TArray<FVector>& OutImpactPointArray, const FVector& InPointFrom, const FVector& InDirection);

	UPROPERTY()
	TArray<class APathNode*> SortedPathNodeArray;
//~ End Path

//~ Begin PawnMovementData
public:

	const FPawnMovementData* TryAddPawnToMovementAnalysis(APawn* InPawn);

	void EndPawnMovementAnalysis(APawn* InPawn);

	UFUNCTION(Category = "Movement data", BlueprintCallable)
	const TArray<FPawnMovementData>& GetPawnMovementDataArray() { return PawnMovementDataArray; }

	UFUNCTION(Category = "Movement data", BlueprintCallable)
	const FPawnMovementData& GetPawnMovementData(APawn* InPawn);

protected:

	void AnalysePawnMovementTick();

	UPROPERTY()
	TArray<FPawnMovementData> PawnMovementDataArray;

	UPROPERTY()
	float LastPawnLocationRecordTime = 0.f;

	UPROPERTY()
	float LastPawnLocationRecordFrequency = 1.f;

	UPROPERTY()
	float LastUsedRecordsTimeDepth = 5.f;
//~ End PawnMovementData

//~ Start Threat
public:

	void AddThreatenedPawn(APawn* InPawn);

	bool IsThreatenedPawn(const APawn* InPawn);

protected:

	void AnalysePawnThreatTick();

	UPROPERTY()
	TArray<APawn*> ThreatenedPawnArray;

	UPROPERTY()
	TArray<float> ThreatenedPawnAdditionTimeArray;

	UPROPERTY()
	float ThreatenedPawnStorageTime = 5.0f;
//~ End Threat
	
//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameMode> IDGameMode;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameState> IDGameState;
//~ End Cached
};
