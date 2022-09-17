// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "Analyst.generated.h"

DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_TwoParams(FAnalystOnLoudnessExcessSignature, AAnalyst, OnLoudnessExcess, ELoudEventType, InLoudEventType, const FVector&, InLoudLocation);

USTRUCT(BlueprintType)
struct FPawnMovementData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	APawn* Pawn;

	UPROPERTY(BlueprintReadOnly)
	float AverageSpeed; // Units per second

	UPROPERTY(BlueprintReadOnly)
	TArray<FVector> LastLocationArray;

	UPROPERTY(BlueprintReadOnly)
	float UpdateTime;

	FPawnMovementData() {}

	FPawnMovementData(APawn* InPawn, int32 InLastLocationRecordsNum)
	{
		Pawn = InPawn;

		LastLocationArray.Init(FVector::ZeroVector, InLastLocationRecordsNum);

		AverageSpeed = 0.f;
	}
};

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class INTELLIGENCEDELIVERY_API AAnalyst : public AInfo
{
	GENERATED_BODY()

public:

	AAnalyst();

//~ Begin Initialize
protected:
	void PostInitializeComponents() override; // AActor
	void BeginPlay() override; // AActor
	void Tick(float InDeltaTime) override; // AActor
//~ End Initialize

//~ Begin NPCs
public:
	
	UFUNCTION(BlueprintCallable, Category = NPCs)
	void OnNPCSpawn(class ANonPlayableCharacter* InCharacter);

	UFUNCTION(BlueprintCallable, Category = NPCs)
	void OnNPCDie(class ANonPlayableCharacter* InCharacter);

	UFUNCTION(BlueprintCallable, Category = NPCs)
	void GetRelevantDefenceHints(TArray<ASquadHint_Defence*>& OutDefenceTargetArray);

	UFUNCTION(BlueprintCallable, Category = NPCs)
	ASquadHint_Defence* TakeRelevantDefenceTarget(APawn* InInquiringPawn);

	UFUNCTION(BlueprintCallable, Category = NPCs)
	void FreeDefenceTarget(APawn* InInquiringPawn);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = NPCs)
	bool bAnalyseNPC;

protected:

	UFUNCTION(BlueprintCallable, Category = NPCs)
	void AnalyseNPCTick(float InDeltaTime);

	UFUNCTION(BlueprintCallable, Category = NPCs)
	void AnalyseDefenceTargetsTick(float InDeltaTime);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = NPCs)
	float NPCCounterResetTime;
	
	UPROPERTY(BlueprintReadOnly, Category = NPCs)
	int32 NPCSpawnedRecently;

	UPROPERTY(BlueprintReadOnly, Category = NPCs)
	int32 NPCDiedRecently;

	UPROPERTY(BlueprintReadWrite, Category = NPCs)
	float NPCCounterResetTimeLeft;

	FTimerHandle NPCCounterResetHandle;

	UPROPERTY(BlueprintReadWrite, Category = NPCs)
	float DefenceTargetsUpdateTimer = 3.f;

	UPROPERTY(BlueprintReadWrite, Category = NPCs)
	float DefenceTargetsUpdateTimeLeft = 0.f;
//~ End NPCs
	
//~ Begin Mood
public:
	
	UFUNCTION(Category = Mood, BlueprintCallable)
	float GetPlayerMoodValuePreAdjust(class APlayableCharacter* InPlayerCharacter) const;
//~ End Mood

//~ Begin Loudness
public:

	UFUNCTION(BlueprintCallable)
	const FVector& GetLastLoudLocation() const { return LastLoudLocation; }

	UFUNCTION(BlueprintCallable, Category = Loudness)
	void OnLoudEvent(ELoudEventType InLoudEventType, const FVector& InLoudLocation, float InMultiplier = 1.0f);

	UPROPERTY(BlueprintAssignable, Category = Loudness)
	FAnalystOnLoudnessExcessSignature OnLoudnessExcess;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = Loudness)
	bool bAnalyseLoudness;

protected:
	
	UFUNCTION(BlueprintCallable, Category = Loudness)
	void AnalyseLoudnessTick(float InDeltaTime);
	
	UFUNCTION(BlueprintImplementableEvent, Category = Loudness, meta = (DisplayName = ShouldSupressLoudEvents))
	bool K2_ShouldSupressLoudEvents() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float MaxLoudnessValue;

	UPROPERTY(BlueprintReadOnly)
	float CurrentLoudnessValue;

	UPROPERTY()
	FVector LastLoudLocation;
//~ End Loudness

//~ Begin Items
public:

	UFUNCTION(Category = Items, BlueprintCallable)
	float GetCurrentItemSpawnBonus() const;
//~ End Items
	
//~ Begin Cached
protected:

	UPROPERTY(Category = Cached, BlueprintReadOnly)
	class AIDGameMode* IDGameMode;

	UPROPERTY(Category = Cached, BlueprintReadOnly)
	class AIDGameState* IDGameState;
//~ End Cached

//~ Begin Path
public:
	
	UFUNCTION(Category = Path, BlueprintCallable)
	float GetCurrentPathPercentage() const { return CurrentPathPercentage; }

	UFUNCTION(Category = Path, BlueprintCallable)
	void SetCurrentPathPercentage(float InPercentage);

	UFUNCTION(Category = Path, BlueprintCallable)
	void SetAnalysisPathData(TArray<class APathNode*> InUnsortedPathNodeArray);
	
	UFUNCTION(Category = Path, BlueprintCallable)
	void GetAnalysisPathFraction(const TArray<AActor*>& InCheckActorArray, TArray<float>& OutPathFractionArray);

	// OutArray: [0] - Most early and possible location, further descending
	UFUNCTION(Category = Path, BlueprintCallable)
	void GetNextPossibleGroupLocationArray(const TArray<APlayableCharacter*>& InGroupActorArray, float InDisplacementLength, TArray<FVector>& OutLocationArray);
	
	UFUNCTION(Category = Path, BlueprintCallable)
	FVector GetGroupCenter(const TArray<APlayableCharacter*>& InGroupActorArray);

	UFUNCTION(BlueprintCallable)
	FVector GetCurrentGroupMovingDirection(const TArray<APlayableCharacter*>& InGroupActorArray);

protected:
	
	UPROPERTY()
	float CurrentPathPercentage;

	UFUNCTION()
	FVector GetSimplifiedDirection2D(const FVector& InDirection);

	// Returns impact points of 5 traces every 45 degrees from InPointFrom, where InDirection is direction of 3rd trace
	UFUNCTION() void GetTraceImpactPointsAhead(TArray<FVector>& OutImpactPointArray, const FVector& InPointFrom, const FVector& InDirection);

	UPROPERTY()
	TArray<class APathNode*> SortedPathNodeArray;
//~ End Path

//~ Begin Speed
public:

	const FPawnMovementData* TryAddPawnToSpeedAnalysis(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	float GetPawnAverageSpeed(APawn* InPawn); // Units per second

protected:

	void AnalysePawnMovementTick();

	UPROPERTY()
	TArray<FPawnMovementData> PawnMovementDataArray;

	UPROPERTY()
	float AnalysisPawnSpeedForgetTimer = 20.f;

	UPROPERTY()
	float LastPawnLocationRecordTime = 0.f;

	UPROPERTY()
	float LastPawnLocationRecordFrequency = 1.f;

	UPROPERTY()
	float LastUsedRecordsTimeDepth = 5.f;
//~ End Speed
};
