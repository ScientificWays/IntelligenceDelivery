// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/IDCrowdManagerSettings.h"
#include "AI/Tactics/TacticSettingTypes.h"
#include "Framework/IDMutex.h"

#include "IDCrowdManager.generated.h"

struct FPathFindingQuery;
struct FPathFindingResult;
struct FTraceHandle;
struct FTraceDatum;

class AIDTactic;

USTRUCT(BlueprintType)
struct FTacticTask
{
	GENERATED_BODY()

	FTacticTask() :
		Executor(nullptr),
		bExecutionStarted(false),
		ExecutionStartTime(0.0),
		MinExecutionTime(0.0f),
		GroupTacticActionType(EGroupTacticActionType::DefaultBehavior),
		ActionRequirementLevel(EActionRequirementLevel::Normal),
		bSuppressiveFire(false),
		TargetCenterType(ETargetCenterType::AIGridPoint),
		CenterActor(nullptr),
		TargetCenterLocation(FVector::ZeroVector),
		DesiredRadius(0.0f),
		RequiredRadius(0.0f) 
	{}

	FTacticTask(APawn* InExecutor) : Executor(InExecutor) { bExecutionStarted = false; ExecutionStartTime = MAX_dbl; }

	void operator << (const FGroupTacticAction& InGroupTacticAction);

	void Init(const FGroupTacticAction& InGroupTacticAction) { *this << InGroupTacticAction; }

	bool IsInfinite();

	bool CanBeCompletedNow();

	bool IsCompleted();

	UPROPERTY()
	AIDTactic* Tactic;

	UPROPERTY()
	TObjectPtr<APawn> Executor;

	UPROPERTY()
	bool bExecutionStarted;

	UPROPERTY()
	double ExecutionStartTime;

	UPROPERTY()
	float MinExecutionTime;

	UPROPERTY()
	EGroupTacticActionType GroupTacticActionType;

	UPROPERTY()
	EActionRequirementLevel ActionRequirementLevel;

	UPROPERTY()
	bool bSuppressiveFire;

	UPROPERTY()
	ETargetCenterType TargetCenterType;

	UPROPERTY()
	AActor* CenterActor;

	UPROPERTY()
	FVector TargetCenterLocation;

	UPROPERTY()
	float DesiredRadius;

	UPROPERTY()
	float RequiredRadius;

	//UPROPERTY()
	//FVector TargetDestination;
};

// Vertices
struct FCrowdTeamData : public FVertexData<FName>
{
	FCrowdTeamData() {}

	FCrowdTeamData(FName InTeamName) : FVertexData(InTeamName) 
	{ 
		//ActiveTactic = nullptr; 
		//TacticStepIndex = 0; 
	}

// Vertex: FName* TeamName;

// Metadata
	//UPROPERTY(BlueprintReadOnly)
	//AIDTactic* ActiveTactic;

	//UPROPERTY(BlueprintReadOnly)
	//FName CurrentTargetEnemyTeamName;

	//UPROPERTY(BlueprintReadOnly)
	//int32 TacticStepIndex;

	//UPROPERTY(BlueprintReadOnly)
	//bool bCanTryGenerateNewTacticTasks;
};

struct FCrowdPawnData : public FVertexData<APawn*>
{
	FCrowdPawnData();

	FCrowdPawnData(APawn* InPawn, FName InTeamName);

	/*UPROPERTY(BlueprintReadOnly)
	bool bValid;*/

	UPROPERTY(BlueprintReadOnly)
	FVector Location;

	UPROPERTY(BlueprintReadOnly)
	FVector ViewLocation;

	UPROPERTY(BlueprintReadOnly)
	FVector ViewDirection;

	UPROPERTY(BlueprintReadOnly)
	FNavAgentProperties NavAgentProperties;

	UPROPERTY(BlueprintReadOnly)
	FName TeamName;

	UPROPERTY(BlueprintReadOnly)
	double AdditionTime;
};

struct FAIGridPointData : public FVertexData<FVector>
{
	FAIGridPointData() {}

	FAIGridPointData(FVector& InAIGridPointLocation) : FVertexData(InAIGridPointLocation), bValid(true), HolderPawn(nullptr) {}

	UPROPERTY(BlueprintReadOnly)
	bool bValid;

	UPROPERTY(BlueprintReadOnly)
	APawn* HolderPawn;
};

struct FTacticProcessData : public FVertexData<AIDTactic*>
{
	FTacticProcessData() {}

	FTacticProcessData(AIDTactic* InTactic) : FVertexData(InTactic), LoopIndex(0), TacticStepIndex(0) {}

	int32 AddTacticStepIndex(int32 InNumber = 1);

	int32 GetTacticStepIndex() { return TacticStepIndex; }

	int32 LoopIndex;

	int32 TacticStepIndex;
};
// Vertices

// Links
struct FTacticProcessAndCrowdPawnLinkData : public FLinkData<FTacticProcessData*, FCrowdPawnData*>
{
	FTacticProcessAndCrowdPawnLinkData() {}

	FTacticProcessAndCrowdPawnLinkData(FTacticProcessData* InTacticProcessData, FCrowdPawnData* InCrowdPawnData) : FLinkData(InTacticProcessData, InCrowdPawnData) {}

	UPROPERTY(BlueprintReadOnly)
	int32 GroupIndex;
};

//struct FCrowdTeamAndAIGridPointLinkData : public FLinkData<FCrowdTeamData*, FAIGridPointData*>
//{
//	FCrowdTeamAndAIGridPointLinkData() {}
//
//	FCrowdTeamAndAIGridPointLinkData(FCrowdTeamData* InCrowdTeamData, FAIGridPointData* InAIGridPointData) : FLinkData(InCrowdTeamData, InAIGridPointData) {}
//
//	// BattlefieldZoneType of AIGridPoint for CrowdTeam
//	//UPROPERTY(BlueprintReadOnly)
//	//EBattlefieldZoneType BattlefieldZoneType;
//};

struct FCrowdPawnAndAIGridPointLinkData : public FLinkData<FCrowdPawnData*, FAIGridPointData*>
{
	FCrowdPawnAndAIGridPointLinkData() {}

	FCrowdPawnAndAIGridPointLinkData(FCrowdPawnData* InCrowdPawnData, FAIGridPointData* InAIGridPointData) : FLinkData(InCrowdPawnData, InAIGridPointData), LastUpdateTime(0), LastUpdateDeltaSeconds(0) {}

	void SetBattlefieldZoneType(UWorld* InWorld, EBattlefieldZoneType InBattlefieldZoneType);

	// Path finding result from CrowdPawn to AIGridPoint
	UPROPERTY()
	FPathFindingResult PathFindingResult;

	UPROPERTY()
	int32 PathFindingQueryID;

	UPROPERTY()
	double LastUpdateTime;

	UPROPERTY()
	float LastUpdateDeltaSeconds;

	UPROPERTY()
	bool bCoveredFrom; // AIGridPoint Covered From CrowdPawn

	UPROPERTY()
	bool bCoveredFor; // AIGridPoint Covered For CrowdPawn;

	UPROPERTY()
	EBattlefieldZoneType BattlefieldZoneType;

	UPROPERTY()
	float LastBattlefieldZoneTypeChangeTime;
};

struct FCrowdTeamAndCrowdPawnLinkData : public FLinkData<FCrowdTeamData*, FCrowdPawnData*>
{
	FCrowdTeamAndCrowdPawnLinkData() {}

	FCrowdTeamAndCrowdPawnLinkData(FCrowdTeamData* InCrowdTeamData, FCrowdPawnData* InCrowdPawnData) : FLinkData(InCrowdTeamData, InCrowdPawnData) 
	{
		CrowdPawnLastPerceivedLocation = FVector::ZeroVector;

		CrowdPawnLastPerceivedLocationRecordTime = MIN_dbl;
	}

	// Link Metadata
	UPROPERTY()
	FVector CrowdPawnLastPerceivedLocation;

	UPROPERTY()
	float CrowdPawnLastPerceivedLocationRecordTime;
};

struct FCrowdPawnAndCrowdPawnLinkData : public FLinkData<FCrowdPawnData*, FCrowdPawnData*>
{
	FCrowdPawnAndCrowdPawnLinkData() {}

	FCrowdPawnAndCrowdPawnLinkData(FCrowdPawnData* InFirstCrowdPawnData, FCrowdPawnData* InSecondCrowdPawnData) : FLinkData(InFirstCrowdPawnData, InSecondCrowdPawnData) {}

	UPROPERTY()
	bool bContinuousPathFromFirstToSecond = false;

	UPROPERTY()
	bool bContinuousPathFromSecondToFirst = false;
};
// Links

USTRUCT(BlueprintType)
struct FGroupedCrowdPawn
{
	GENERATED_BODY()

	FGroupedCrowdPawn() : CrowdPawn(nullptr), GroupIndex(INDEX_NONE) {}

	FGroupedCrowdPawn(APawn* InCrowdPawn, int32 InGroupIndex) : CrowdPawn(InCrowdPawn), GroupIndex(InGroupIndex) {}

	FGroupedCrowdPawn(FTacticProcessAndCrowdPawnLinkData* InTacticProcessAndCrowdPawnLinkData) : CrowdPawn(InTacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex), GroupIndex(InTacticProcessAndCrowdPawnLinkData->GroupIndex) {}

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<APawn> CrowdPawn;

	UPROPERTY(BlueprintReadWrite)
	int32 GroupIndex;
};

//
UCLASS()
class INTELLIGENCEDELIVERY_API UIDCrowdManager : public UCrowdManager
{
	GENERATED_BODY()

	friend AIDCrowdManagerSettings;

	friend FTacticTask;

// Base
public:

	UIDCrowdManager();

	void SetSettings(AIDCrowdManagerSettings* InSettings);

protected:
	virtual void OnNavDataRegistered(ANavigationData& NavData) override; // UCrowdManagerBase
	virtual void Tick(float InDeltaSeconds) override;

	UPROPERTY()
	class AIDCrowdManagerSettings* Settings;

	UPROPERTY()
	UNavigationSystemV1* NavSystem;

// Base

// Graph structure common
protected:

	template<typename LinkDataType, typename FirstVertexType, typename SecondVertexType>
	LinkDataType* MakeLink(FirstVertexType* InFirstVertex, SecondVertexType* InSecondVertex);

	template<typename FirstVertexType, typename LinkDataArrayType>
	bool DeleteLinksByFirstVertex(FirstVertexType* InVertex, TArray<LinkDataArrayType>& InLinkDataArray, TFunction<void(int32)> InBeforeDeleteLinkExecution = TFunction<void(int32)>(nullptr));

	template<typename SecondVertexType, typename LinkDataArrayType>
	bool DeleteLinksBySecondVertex(SecondVertexType* InVertex, TArray<LinkDataArrayType>& InLinkDataArray, TFunction<void(int32)> InBeforeDeleteLinkExecution = TFunction<void(int32)>(nullptr));
	
	template<typename FirstVertexType, typename LinkDataArrayType>
	bool FindLinksByFirstVertex(const FirstVertexType* InVertex, const TArray<LinkDataArrayType>& InLinkDataArray, TArray<LinkDataArrayType>& OutFoundLinkDataArray);

	template<typename SecondVertexType, typename LinkDataArrayType>
	bool FindLinksBySecondVertex(const SecondVertexType* InVertex, const TArray<LinkDataArrayType>& InLinkDataArray, TArray<LinkDataArrayType>& OutFoundLinkDataArray);

	template<typename FirstVertexType, typename SecondVertexType, typename LinkDataArrayType>
	bool FindLinks(const FirstVertexType* InFirstVertex, const SecondVertexType* InSecondVertex, const TArray<LinkDataArrayType>& InLinkDataArray, TArray<LinkDataArrayType>& OutFoundLinkDataArray);

// Graph structure common

// Debug
public:

	UFUNCTION(BlueprintCallable)
	void SetDebugContextPawn(APawn* InPawn) { DebugContextPawn = InPawn; };

protected:

	void TryDrawAIGridDebug();

	float LastDrawAIGridDebugTime;

	APawn* DebugContextPawn;
// ~Debug

// CrowdTeam
public:

	UFUNCTION(BlueprintCallable)
	TArray<FName> GetCrowdTeamNames() const;

	const TArray<FCrowdTeamData*>& GetCrowdTeamDataArray() { return CrowdTeamDataArray; }

	FName GetNearestEnemyTeamName(FVector InContextLocation, TArray<FName> InIgnoringTeamNameArray);

	const FCrowdTeamData* GetCrowdTeamData(FName InTeamName);

protected:

	TArray<FCrowdTeamData*> CrowdTeamDataArray;

	TArray<FCrowdTeamData> AsyncCrowdTeamDataArray;

// ~CrowdTeam

// CrowdPawn
public: 

	UFUNCTION(BlueprintCallable)
	void RequestAddCrowdPawn(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	void RequestRemoveCrowdPawn(APawn* InPawn);

	TArray<FCrowdPawnData*>& GetCrowdPawnDataArray() { return CrowdPawnDataArray; }

	const FCrowdPawnData* GetCrowdPawnData(const APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	FVector GetPawnsMeetingCenter(TArray<APawn*> InPawnArray);

	UFUNCTION(BlueprintCallable)
	FVector GetCrowdPawnMeetingCenter(FName InTeamName = FName(TEXT("All Crowd Teams")), AIDTactic* InTactic = nullptr, int32 InGroupIndex = -1);

	UFUNCTION(BlueprintCallable)
	void GetCrowdPawns(UPARAM(ref) TArray<APawn*>& OutCrowdPawnArray, FName InTeamName = FName(TEXT("All Crowd Teams")), AIDTactic* InTactic = nullptr, int32 InGroupIndex = -1);

	UFUNCTION(BlueprintCallable)
	FName GetCrowdPawnTeamName(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	double GetCrowdPawnAdditionTime(APawn* InPawn);

protected:

	void TryAddPendingCrowdPawns();

	void TryRemovePendingCrowdPawns();

	bool RemoveCrowdPawnData(FCrowdPawnData* InCrowdPawnData);

	void TryUpdateCrowdPawnData();

	FCrowdPawnData* GetEditableCrowdPawnData(const APawn* InPawn);

	TArray<APawn*> PendingToAddCrowdPawnArray;

	//int32 PendingToAddCrowdPawnsNum;

	TArray<APawn*> PendingToRemoveCrowdPawnArray;

	//int32 PendingToRemoveCrowdPawnsNum;

	TArray<FCrowdPawnData*> CrowdPawnDataArray;

	IDMutex CrowdPawnDataArrayMutex;

	float LastCrowdPawnsValidationTime;

// ~CrowdPawn

// AIGrid
public:

	UFUNCTION(BlueprintCallable)
	bool TryGetNearestAIGridPointOpenedFromPoint(const FVector InPoint, const APawn* InQuerierPawn, FVector& OutAIGridPoint, bool const bUntakenOnly = true);

	UFUNCTION(BlueprintCallable)
	bool TryTakeNearestAIGridPointOpenedFromPoint(const FVector InPoint, APawn* InQuerierPawn, FVector& OutAIGridPoint);

	UFUNCTION(BlueprintCallable)
	bool TryTakeNearestAIGridPointOpenedFromPointInRadius(const FVector InPoint, APawn* InQuerierPawn, const FVector InCenterLocation, const float InRadius, FVector& OutAIGridPoint);

protected:

	UFUNCTION()
	void TryUpdateNewAIGridCenter();

	UFUNCTION()
	void TryRegenerateAIGrid();

	void OnAIGridPenetratingTrace(TArray<FHitResult>& InHitResultArray);

	UFUNCTION()
	void DeleteInvalidAIGridPoints();

	UFUNCTION()
	void TryAddSomeNewAIGridPoints();

	void AddNewAIGridPoint(FAIGridPointData* InAIGridPointData);

	FAIGridPointData* TryGetNearestAIGridPointDataOpenedForPoint(const FVector InPoint, const APawn* InContextPawn, const bool bUntakenOnly = true);

	FAIGridPointData* TryGetNearestAIGridPointDataOpenedForPointInRadius(const FVector InPoint, const APawn* InContextPawn, const FVector InCenterLocation = FVector::ZeroVector, const float InRadius = MAX_FLT, const bool bUntakenOnly = true);

	TArray<FVector> NewAIGridPointArray;

	TArray<FAIGridPointData*> AIGridPointDataArray;

	IDMutex AIGridPointDataArrayMutex;

	UPROPERTY()
	bool bAIGridRegenerationInProcess;

	UPROPERTY()
	float LastNewAIGridCenterUpdateTime;

	UPROPERTY()
	float LastAIGridRegenerationTime;

	UPROPERTY()
	FVector NewAIGridCenter;

	UPROPERTY()
	FVector AIGridCenter;

	UPROPERTY()
	int32 CurrAIGridTraceIndex;

	//FTraceDelegate AIGridTraceDelegate;
// ~AIGrid
	
// CrowdTeam + AIGrid
//public:

	//const TArray<FCrowdTeamAndAIGridPointLinkData*>& GetCrowdTeamAndAIGridPointLinks() { return CrowdTeamAndAIGridPointLinkDataArray; }

//protected:

	//void TryUpdateCrowdTeamAndAIGridPointLinkData();

	//TArray<FCrowdTeamAndAIGridPointLinkData*> CrowdTeamAndAIGridPointLinkDataArray;

// ~CrowdTeam + AIGrid

// CrowdPawn + AIGrid
public:

	bool TryTakeRelevantAIGridPoint(APawn* InQuerierPawn, const bool bCovered, FVector& OutAIGridPoint);

	void GetAIGridPointsTakenByPawn(APawn* InPawn, TArray<FVector>& OutAIGridPointArray) const;

	bool TryFreeAIGridPoints(const APawn* InPawn);

	// Has a few nuances
	void GetPointsBorderingWithCoveredAIGridPoints(const APawn* InInquiringPawn, TArray<FVector>& OutPointArray);

protected:

	const TArray<FCrowdPawnAndAIGridPointLinkData*>* TryGetCrowdPawnAndAIGridPointLinks();

	UFUNCTION()
	void TryUpdateCrowdPawnAndAIGridPointLinkData();

	void UpdateCrowdPawnAndAIGridPointLinkPathFindingResults();

	void RecordCrowdPawnAndAIGridPointLinkDataPathFindingResult(int32 InQueryID, ENavigationQueryResult::Type InNavigationQueryResult, const FNavPathSharedPtr& InPath);

	void UpdateAIGridPointsCoverageFromCrowdPawns();

	void UpdateAIGridPointsCoverageForCrowdPawns();

	void UpdateAIGridPointBattlefieldZoneTypesForCrowdPawns();

	FVector GetNearestToLocationCrowdPawnLocation(FVector InLocation);

	TArray<FCrowdPawnAndAIGridPointLinkData*> CrowdPawnAndAIGridPointLinkDataArray;

	IDMutex CrowdPawnAndAIGridPointLinkDataArrayMutex;

	float LastCrowdPawnAndAIGridPointLinkDataUpdateTime;

	FNavPathQueryDelegate NavPathQueryDelegate;
// ~CrowdPawn + AIGrid

// CrowdTeam + CrowdPawn
public: 

	bool TryUpdateCrowdTeamContactData(APawn* InQuerierPawn, APawn* InContactCrowdPawn);

	// @param: Nearest youngest LastPerceivedEnemyLocation. ZeroVector, if haven't relevant location
	// @return: True, if found
	UFUNCTION(BlueprintCallable)
	bool TryGetRelevantPerceivedEnemyLastLocation(APawn* InInquiringPawn, FVector& OutLocation, float& OutLocationAge);

protected:

	TArray<FCrowdTeamAndCrowdPawnLinkData*> CrowdTeamAndCrowdPawnLinkDataArray;

// ~CrowdTeam + CrowdPawn

// Tactics
public:

	void AddTactic(TSubclassOf<AIDTactic>& InTacticClass);

	FTacticTask* TryTakeTacticTask(APawn* InPawn);

protected:

	AIDTactic* TryGetRelevantTacticForCrowdPawn(FCrowdPawnData* InCrowdPawnData, TArray<AIDTactic*> IgnoringTacticArray);

	void TryChangeTacticsForCrowdPawns();

	void TryDeleteOldTacticTasks();

	void TryRecomposeTacticGroups();

	void TryGenerateTacticTasks();

	bool TryDeleteTacticTaskByExecutorPawn(APawn* InPawn);

	TArray<AIDTactic*> TacticArray;

	TArray<FTacticProcessData*> TacticProcessDataArray;

	TArray<FTacticTask*> TacticTaskArray;

	float LastChangeTacticsForCrowdPawnsTime;

	float LastTryGenerateTacticTaskTime;
// ~Tactics

// Tactics + CrowdPawn
public:

	UFUNCTION(BlueprintCallable)
	bool IsPawnFollowThisTactic(APawn* InPawn, AIDTactic* InTactic);

	UFUNCTION(BlueprintCallable)
	float GetGroupPercentage(int32 InGroupIndex, UPARAM(ref) TArray<FGroupedCrowdPawn>& InGroupedCrowdPawnArray) const;

	UFUNCTION(BlueprintCallable)
	void SortGroupedCrowdPawnsByDistanceTo(FVector InLocation, UPARAM(ref) TArray<FGroupedCrowdPawn>& OutGroupedCrowdPawnArray);

	UFUNCTION(BlueprintCallable)
	void SortCrowdPawnsByDistanceTo(FVector InLocation, UPARAM(ref) TArray<APawn*>& OutPawnArray);

	const TArray<FTacticProcessAndCrowdPawnLinkData*>& GetTacticProcessAndCrowdPawnLinks() { return TacticProcessAndCrowdPawnLinkDataArray; }

protected:

	TArray<FTacticProcessAndCrowdPawnLinkData*> TacticProcessAndCrowdPawnLinkDataArray;
// ~Tactics + CrowdPawn

// CrowdPawn + CrowdPawn
//protected:

	//void TryUpdateCrowdPawnAndCrowdPawnLinkData();

	//TArray<FCrowdPawnAndCrowdPawnLinkData*> CrowdPawnAndCrowdPawnLinkDataArray;

	//TArray<FCrowdPawnAndCrowdPawnLinkData> AsyncCrowdPawnAndCrowdPawnLinkDataArray;

	//float LastCrowdPawnAndCrowdPawnLinkDataUpdateTime;

	//bool bIsCrowdPawnAndCrowdPawnLinkDataUpdateInProcess;

// ~CrowdPawn + CrowdPawn
};
