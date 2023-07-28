// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/IDCrowdManagerSettings.h"
#include "AI/Tactics/TacticSettingTypes.h"

#include "IDCrowdManager.generated.h"

struct FPathFindingQuery;
struct FPathFindingResult;
struct FTraceHandle;
struct FTraceDatum;

class AIDTacticMeta;

USTRUCT(BlueprintType)
struct FTacticTask
{
	GENERATED_BODY()

	FTacticTask() : Executor(nullptr),
		bExecutionStarted(false),
		ExecutionStartTime(0.0),
		MinExecutionTime(0.0f),
		GroupTacticActionType(EGroupTacticActionType::DefaultBehavior),
		MoveToTargetType(EMoveToTargetType::AIGridPoint),
		TargetDestination(FVector::ZeroVector),
		MaxAcceptableRadius(0.0f)
	{
		bExecutionStarted = false;
		ExecutionStartTime = MAX_dbl;
	}

	FTacticTask(APawn* InExecutor) : Executor(InExecutor) { bExecutionStarted = false; ExecutionStartTime = MAX_dbl; }

	void operator << (const FGroupTacticAction& InGroupTacticAction);

	void Init(const FGroupTacticAction& InGroupTacticAction) { *this << InGroupTacticAction; }

	bool IsCompleted();

	UPROPERTY()
	TObjectPtr<APawn> Executor;

	UPROPERTY()
	bool bExecutionStarted;

	UPROPERTY()
	double ExecutionStartTime;

	UPROPERTY()
	float MinExecutionTime;

	UPROPERTY()
	EActionRequirementLevel ActionRequirementLevel;

	UPROPERTY()
	EGroupTacticActionType GroupTacticActionType;

	UPROPERTY()
	EMoveToTargetType MoveToTargetType;

	UPROPERTY()
	FVector TargetDestination;

	UPROPERTY()
	float MaxAcceptableRadius;
};

struct FCrowdTeamData : public FVertexData<FName>
{
	FCrowdTeamData() {}

	FCrowdTeamData(FName InTeamName) : FVertexData(InTeamName) 
	{ 
		ActiveTactic = nullptr; 
		NextTacticActionComplexIndex = 0; 
	}

// Vertex: FName* TeamName;

// Metadata
	UPROPERTY(BlueprintReadOnly)
	AIDTacticMeta* ActiveTactic;

	UPROPERTY(BlueprintReadOnly)
	FName CurrentTargetEnemyTeamName;

	UPROPERTY(BlueprintReadOnly)
	int32 NextTacticActionComplexIndex;

	//UPROPERTY(BlueprintReadOnly)
	//bool bCanTryGenerateNewTacticTasks;
};

struct FCrowdPawnData : public FVertexData<APawn*>
{
	FCrowdPawnData();

	FCrowdPawnData(APawn* InPawn, FName InTeamName);

// Vertex: APawn* CrowdPawn;

// Metadata
	UPROPERTY(BlueprintReadOnly)
	bool bValid;

	UPROPERTY(BlueprintReadOnly)
	FVector Location;

	UPROPERTY(BlueprintReadOnly)
	FVector ViewLocation;

	UPROPERTY(BlueprintReadOnly)
	FVector ViewDirection;

	UPROPERTY(BlueprintReadOnly)
	FNavAgentProperties NavAgentProperties;

	UPROPERTY(BlueprintReadOnly)
	int32 GroupIndex;

	UPROPERTY(BlueprintReadOnly)
	FName TeamName;

	//UPROPERTY(BlueprintReadOnly)
	//float UpdateTime;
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

struct FCrowdTeamAndAIGridPointLinkData : public FLinkData<FCrowdTeamData*, FAIGridPointData*>
{
	FCrowdTeamAndAIGridPointLinkData() {}

	FCrowdTeamAndAIGridPointLinkData(FCrowdTeamData* InCrowdTeamData, FAIGridPointData* InAIGridPointData) : FLinkData(InCrowdTeamData, InAIGridPointData) {}

// Vertices: FName* TeamName, FVector* AIGridPoint

// Link Metadata

	// BattlefieldZoneType of AIGridPoint for CrowdTeam
	//UPROPERTY(BlueprintReadOnly)
	//EBattlefieldZoneType BattlefieldZoneType;
};

struct FCrowdPawnAndAIGridPointLinkData : public FLinkData<FCrowdPawnData*, FAIGridPointData*>
{
	FCrowdPawnAndAIGridPointLinkData() {}

	FCrowdPawnAndAIGridPointLinkData(FCrowdPawnData* InCrowdPawnData, FAIGridPointData* InAIGridPointData) : FLinkData(InCrowdPawnData, InAIGridPointData) {}

	void SetBattlefieldZoneType(UWorld* InWorld, EBattlefieldZoneType InBattlefieldZoneType);

// Vertices: APawn* CrowdPawn, FVector* AIGridPoint;

// Link Metadata
	//UPROPERTY(BlueprintReadOnly)
	//bool bPathExists;

	UPROPERTY()
	bool bCoveredFrom; // AIGridPoint Covered From CrowdPawn

	UPROPERTY()
	bool bCoveredFor; // AIGridPoint Covered For CrowdPawn;

	//UPROPERTY()
	//bool bTaken; // AIGridPoint taken by CrowdPawn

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
		CrowdPawnLastSeenLocation = FVector::ZeroVector;

		CrowdPawnLastSeenLocationRecordTime = MIN_dbl;
	}

	// Link Metadata
	UPROPERTY()
	FVector CrowdPawnLastSeenLocation;

	UPROPERTY()
	float CrowdPawnLastSeenLocationRecordTime;
};

UENUM()
enum class EArrayEditActionType : uint8
{
	RemoveAtSwap,
	Add
};

USTRUCT()
struct FArrayEditAction
{
	GENERATED_BODY()

	FArrayEditAction() : ArrayEditActionType(EArrayEditActionType::RemoveAtSwap), ElementIndex(INDEX_NONE) {}

	FArrayEditAction(EArrayEditActionType InArrayEditActionType, int32 InElementIndex) : ArrayEditActionType(InArrayEditActionType), ElementIndex(InElementIndex) {}

	UPROPERTY()
	EArrayEditActionType ArrayEditActionType;

	UPROPERTY()
	int32 ElementIndex;
};

USTRUCT(BlueprintType)
struct FGroupedCrowdPawn
{
	GENERATED_BODY()

	FGroupedCrowdPawn() : CrowdPawn(nullptr), GroupIndex(INDEX_NONE) {}

	FGroupedCrowdPawn(APawn* InCrowdPawn, int32 InGroupIndex) : CrowdPawn(InCrowdPawn), GroupIndex(InGroupIndex) {}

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

// Base // Begin
public:

	UIDCrowdManager();

protected:
	virtual void OnNavDataRegistered(ANavigationData& NavData) override; // UCrowdManagerBase
	virtual void Tick(float InDeltaTime) override;

	void TryRecordArrayEditAction(bool bRecord, TArray<FArrayEditAction>& InArrayEditActionArray, FArrayEditAction InArrayEditAction);

	template<typename ElementType>
	void ApplyArrayEditActions(TArray<FArrayEditAction>& InArrayEditActionArray, TArray<ElementType>& InAsyncArray, TArray<ElementType*>& InOriginalArray);

	UPROPERTY()
	class UIDCrowdManagerSettings* Settings;

	UPROPERTY()
	UNavigationSystemV1* NavSystem;

	//UPROPERTY()
	//AIDGameMode* IDGameMode;

	//UPROPERTY()
	//AAnalyst* Analyst;

// Base // End

// Graph structure common // Begin
protected:

	template<typename LinkDataType, typename FirstVertexType, typename SecondVertexType>
	LinkDataType* MakeLink(FirstVertexType& InFirstVertex, SecondVertexType& InSecondVertex);

	template<typename FirstVertexType, typename LinkDataType>
	bool DeleteLinksByFirstVertex(FirstVertexType& InVertex, TArray<LinkDataType>& InLinkDataArray, TFunction<void(int32)> InBeforeDeleteLinkExecution = TFunction<void(int32)>(nullptr));

	template<typename SecondVertexType, typename LinkDataType>
	bool DeleteLinksBySecondVertex(SecondVertexType& InVertex, TArray<LinkDataType>& InLinkDataArray, TFunction<void(int32)> InBeforeDeleteLinkExecution = TFunction<void(int32)>(nullptr));

// Graph structure common // End

// Debug // Begin
public:

	UFUNCTION(BlueprintCallable)
	void SetDebugContextPawn(APawn* InPawn) { DebugContextPawn = InPawn; };

protected:

	void TryDrawAIGridDebug();

	float LastDrawAIGridDebugTime;

	APawn* DebugContextPawn;
// Debug // End

// CrowdTeam // Begin
public:

	const TArray<FCrowdTeamData*>& GetCrowdTeamDataArray() { return CrowdTeamDataArray; }

	FName GetRelevantEnemyTeamName(FName InInquiringTeamName);

	const FCrowdTeamData* GetCrowdTeamData(FName InTeamName);

	UFUNCTION(BlueprintCallable)
	FName GetCurrentTargetEnemyTeamNameOf(FName InTeamName);

	UFUNCTION(BlueprintCallable)
	AIDTacticMeta* GetActiveTactic(FName InTeamName);

protected:

	TArray<FCrowdTeamData*> CrowdTeamDataArray;

	TArray<FCrowdTeamData> AsyncCrowdTeamDataArray;

	TArray<FArrayEditAction> CrowdTeamDataArrayEditActionArray;

	bool bNeedRecordCrowdTeamDataArrayEditActions;

	//UPROPERTY()
	//bool bCanEditCrowdTeamData;

// CrowdTeam // End

// CrowdPawn // Begin
public: 

	UFUNCTION(BlueprintCallable)
	void TryAddCrowdPawn(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	bool RemoveCrowdPawn(APawn* InPawn);

	bool RemoveCrowdPawnData(FCrowdPawnData* InCrowdPawnData);

	void TryUpdateCrowdPawnData();

	TArray<FCrowdPawnData*>& GetCrowdPawnDataArray() { return CrowdPawnDataArray; }

	const FCrowdPawnData* GetCrowdPawnData(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	FVector GetPawnsMeetingCenter(TArray<APawn*> InPawnArray);

	UFUNCTION(BlueprintCallable)
	FVector GetCrowdPawnMeetingCenter(FName InTeamName = FName(TEXT("All Crowd Teams")), int32 InGroupIndex = -1);

	UFUNCTION(BlueprintCallable)
	void GetCrowdPawns(UPARAM(ref) TArray<APawn*>& OutCrowdPawnArray, FName InTeamName = FName(TEXT("All Crowd Teams")), int32 InGroupIndex = -1);

protected:

	void TryValidateCrowdPawns();

	//bool RemoveDeadCrowdPawns();

	bool RemoveInvalidCrowdPawns();

	FCrowdPawnData* GetEditableCrowdPawnData(APawn* InPawn);

	TArray<FCrowdPawnData*> CrowdPawnDataArray;

	TArray<FCrowdPawnData> AsyncCrowdPawnDataArray;

	TArray<FArrayEditAction> CrowdPawnDataArrayEditActionArray;

	bool bNeedRecordCrowdPawnDataArrayEditActions;

	float LastCrowdPawnsValidationTime;

// CrowdPawn // End

// AIGrid // Begin
public:

	// @param InContextLocation - location for check distance from AIGridPoints to this location
	UFUNCTION(BlueprintCallable)
	FVector GetNearestAIGridPointOpenedForPoint(FVector InPoint, APawn* InQuerierPawn, bool bUntakenOnly = true) const;

	UFUNCTION(BlueprintCallable)
	FVector TakeNearestAIGridPointOpenedForPoint(FVector InPoint, APawn* InQuerierPawn) const;

protected:

	UFUNCTION()
	void TryUpdateNewAIGridCenter();

	UFUNCTION()
	void TryRegenerateAIGrid();

	void OnAIGridRegenerationTrace(const FTraceHandle& InTraceHandle, FTraceDatum& InTraceDatum);

	UFUNCTION()
	void DeleteInvalidAIGridPoints();

	UFUNCTION()
	void TryAddSomeNewAIGridPoints();

	void AddNewAIGridPoint(FAIGridPointData* InAIGridPointData);

	// @param InContextLocation - location for check distance from AIGridPoints to this location
	FAIGridPointData* GetNearestAIGridPointDataOpenedForPoint(FVector InPoint, APawn* InContextPawn, bool bUntakenOnly = true) const;

	TArray<FVector> NewAIGridPointArray;

	TArray<FAIGridPointData*> AIGridPointDataArray;

	TArray<FAIGridPointData> AsyncAIGridPointDataArray;

	TArray<FArrayEditAction> AIGridPointDataArrayEditActionArray;

	bool bNeedRecordAIGridPointDataArrayEditActions;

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

	FTraceDelegate AIGridTraceDelegate;
// AIGrid // End
	
// CrowdTeam + AIGrid // Begin
public:

	const TArray<FCrowdTeamAndAIGridPointLinkData*>& GetCrowdTeamAndAIGridPointLinks() { return CrowdTeamAndAIGridPointLinkDataArray; }

protected:

	void TryUpdateCrowdTeamAndAIGridPointLinkData();

	TArray<FCrowdTeamAndAIGridPointLinkData*> CrowdTeamAndAIGridPointLinkDataArray;

	TArray<FArrayEditAction> CrowdTeamAndAIGridPointLinkDataArrayEditActionArray;

	bool bNeedRecordCrowdTeamAndAIGridPointLinkDataArrayEditActions;
// CrowdTeam + AIGrid // End

// CrowdPawn + AIGrid // Begin
public:

	FVector TakeRelevantAIGridPoint(APawn* InPawn, bool bCovered);

	bool TryFreeAIGridPoint(APawn* InPawn) const;

	const TArray<FCrowdPawnAndAIGridPointLinkData*>& GetCrowdPawnAndAIGridPointLinks() { return CrowdPawnAndAIGridPointLinkDataArray; }

	// Has a few nuances
	void GetPointsBorderingWithCoveredAIGridPoints(const APawn* InInquiringPawn, TArray<FVector>& OutPointArray);

protected:

	UFUNCTION()
	void TryUpdateCrowdPawnAndAIGridPointLinkData();

	//UFUNCTION()
	//void UpdateCrowdPawnAndAIGridPointLinkPathFindingResults();

	//void OnCrowdPawnToAIGridPointNavPathQuery(int32 InUniqueQueryID, ENavigationQueryResult::Type InNavigationQueryResult, FNavPathSharedPtr InNavPathSharedPtr);

	UFUNCTION()
	void UpdateAIGridPointsCoverageFromCrowdPawns();

	UFUNCTION()
	void UpdateAIGridPointsCoverageForCrowdPawns();

	UFUNCTION()
	void UpdateAIGridPointBattlefieldZoneTypesForCrowdPawns();

	void OnCrowdPawnInvalidity(FCrowdPawnData* InCrowdPawnData);

	void OnCrowdPawnValidity(FCrowdPawnData* InCrowdPawnData);

	FVector GetNearestToLocationCrowdPawnLocation(FVector InLocation);

	TArray<FCrowdPawnAndAIGridPointLinkData*> CrowdPawnAndAIGridPointLinkDataArray;

	TArray<FCrowdPawnAndAIGridPointLinkData> AsyncCrowdPawnAndAIGridPointLinkDataArray;

	TArray<FArrayEditAction> CrowdPawnAndAIGridPointLinkDataArrayEditActionArray;

	bool bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions;

	float LastCrowdPawnAndAIGridPointLinkDataUpdateTime;

	bool bIsCrowdPawnAndAIGridPointLinkDataUpdateInProcess;
// CrowdPawn + AIGrid // End

// CrowdTeam + CrowdPawn // Begin
public: 

	void TryUpdateCrowdTeamContactData(APawn* InQuerierPawn, APawn* InContactCrowdPawn);

	// @return: Nearest youngest LastSeenEnemyLocation. ZeroVector, if haven't relevant location
	FVector GetRelevantLastSeenEnemyLocation(APawn* InInquiringPawn, float OutLocationAge = 0.0f);

protected:

	TArray<FCrowdTeamAndCrowdPawnLinkData*> CrowdTeamAndCrowdPawnLinkDataArray;

// CrowdTeam + CrowdPawn // End

// Tactics // Begin
public:

	void AddTactic(TSubclassOf<AIDTacticMeta>& InTacticClass);

	FTacticTask* TryTakeTacticTask(APawn* InPawn);

protected:

	void TryChangeActiveTacticsForCrowdTeams();

	void TryGenerateTacticTasks();

	void TryRecomposeCrowdTeamGroups(FCrowdTeamData* InCrowdTeamData);

	TArray<AIDTacticMeta*> TacticMetaArray;

	TArray<FTacticTask*> TacticTaskArray;

	float LastChangeActiveTacticsForCrowdTeamsTime;

	float LastTryGenerateTacticTaskTime;
// Tactics // End

// CrowdPawn + Tactics // Begin
public:

	UFUNCTION(BlueprintCallable)
	void GetGroupedCrowdPawnArray(FName InTeamName, UPARAM(ref) TArray<FGroupedCrowdPawn>& OutGroupedCrowdPawnArray);

	UFUNCTION(BlueprintCallable)
	float GetGroupPercentage(int32 InGroupIndex, UPARAM(ref) TArray<FGroupedCrowdPawn>& InGroupedCrowdPawnArray) const;

	UFUNCTION(BlueprintCallable)
	void SortGroupedCrowdPawnsByDistanceTo(FVector InLocation, UPARAM(ref) TArray<FGroupedCrowdPawn>& OutGroupedCrowdPawnArray);

	UFUNCTION(BlueprintCallable)
	void SortCrowdPawnsByDistanceTo(FVector InLocation, UPARAM(ref) TArray<APawn*>& OutPawnArray);

// CrowdPawn + Tactics // End
};
