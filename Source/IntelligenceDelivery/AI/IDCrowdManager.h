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
	AIDTacticMeta* TacticMeta;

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

// Vertices // Begin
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
	//AIDTacticMeta* ActiveTactic;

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

struct FTacticProcessData : public FVertexData<AIDTacticMeta*>
{
	FTacticProcessData() {}

	FTacticProcessData(AIDTacticMeta* InTacticMeta) : FVertexData(InTacticMeta), LoopIndex(0), TacticStepIndex(0) {}

	int32 AddTacticStepIndex(int32 InNumber = 1);

	int32 GetTacticStepIndex() { return TacticStepIndex; }

	int32 LoopIndex;

	int32 TacticStepIndex;
};
// Vertices // End

// Links // Begin
struct FTacticProcessAndCrowdPawnLinkData : public FLinkData<FTacticProcessData*, FCrowdPawnData*>
{
	FTacticProcessAndCrowdPawnLinkData() {}

	FTacticProcessAndCrowdPawnLinkData(FTacticProcessData* InTacticProcessData, FCrowdPawnData* InCrowdPawnData) : FLinkData(InTacticProcessData, InCrowdPawnData) {}

	UPROPERTY(BlueprintReadOnly)
	int32 GroupIndex;
};

struct FCrowdTeamAndAIGridPointLinkData : public FLinkData<FCrowdTeamData*, FAIGridPointData*>
{
	FCrowdTeamAndAIGridPointLinkData() {}

	FCrowdTeamAndAIGridPointLinkData(FCrowdTeamData* InCrowdTeamData, FAIGridPointData* InAIGridPointData) : FLinkData(InCrowdTeamData, InAIGridPointData) {}

	// BattlefieldZoneType of AIGridPoint for CrowdTeam
	//UPROPERTY(BlueprintReadOnly)
	//EBattlefieldZoneType BattlefieldZoneType;
};

struct FCrowdPawnAndAIGridPointLinkData : public FLinkData<FCrowdPawnData*, FAIGridPointData*>
{
	FCrowdPawnAndAIGridPointLinkData() {}

	FCrowdPawnAndAIGridPointLinkData(FCrowdPawnData* InCrowdPawnData, FAIGridPointData* InAIGridPointData) : FLinkData(InCrowdPawnData, InAIGridPointData), LastUpdateTime(0), LastUpdateDeltaSeconds(0) {}

	void SetBattlefieldZoneType(UWorld* InWorld, EBattlefieldZoneType InBattlefieldZoneType);

	// Path finding result from CrowdPawn to AIGridPoint
	UPROPERTY()
	FPathFindingResult PathFindingResult;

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
// Links // End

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

	FGroupedCrowdPawn(FTacticProcessAndCrowdPawnLinkData* InTacticProcessAndCrowdPawnLinkData) : CrowdPawn(InTacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex), GroupIndex(InTacticProcessAndCrowdPawnLinkData->GroupIndex) {}

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<APawn> CrowdPawn;

	UPROPERTY(BlueprintReadWrite)
	int32 GroupIndex;
};

template<typename LinkType, typename FirstVertexType, typename SecondVertexType>
struct FLinkDataArrayAsyncCopyContainer
{
	TArray<LinkType> LinkArray;

	TArray<FirstVertexType> FirstVertexArray;

	TArray<SecondVertexType> SecondVertexArray;
};

//
UCLASS()
class INTELLIGENCEDELIVERY_API UIDCrowdManager : public UCrowdManager
{
	GENERATED_BODY()

	friend AIDCrowdManagerSettings;

// Base // Begin
public:

	UIDCrowdManager();

	void SetSettings(AIDCrowdManagerSettings* InSettings);

protected:
	virtual void OnNavDataRegistered(ANavigationData& NavData) override; // UCrowdManagerBase
	virtual void Tick(float InDeltaSeconds) override;

	//void TryRecordArrayEditAction(bool bRecord, TArray<FArrayEditAction>& InArrayEditActionArray, FArrayEditAction InArrayEditAction);

	//template<typename ElementType>
	//void ApplyArrayEditActions(TArray<FArrayEditAction>& InArrayEditActionArray, TArray<ElementType>& InAsyncArray, TArray<ElementType*>& InOriginalArray);

	UPROPERTY()
	class AIDCrowdManagerSettings* Settings;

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

	UFUNCTION(BlueprintCallable)
	TArray<FName> GetCrowdTeamNames() const;

	const TArray<FCrowdTeamData*>& GetCrowdTeamDataArray() { return CrowdTeamDataArray; }

	FName GetNearestEnemyTeamName(FVector InContextLocation, TArray<FName> InIgnoringTeamNameArray);

	const FCrowdTeamData* GetCrowdTeamData(FName InTeamName);

	//UFUNCTION(BlueprintCallable)
	//FName GetCurrentTargetEnemyTeamNameOf(FName InTeamName);

	//UFUNCTION(BlueprintCallable)
	//AIDTacticMeta* GetActiveTactic(FName InTeamName);

protected:

	TArray<FCrowdTeamData*> CrowdTeamDataArray;

	TArray<FCrowdTeamData> AsyncCrowdTeamDataArray;

	/*TArray<FArrayEditAction> CrowdTeamDataArrayEditActionArray;

	bool bNeedRecordCrowdTeamDataArrayEditActions;*/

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

	const FCrowdPawnData* GetCrowdPawnData(const APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	FVector GetPawnsMeetingCenter(TArray<APawn*> InPawnArray);

	UFUNCTION(BlueprintCallable)
	FVector GetCrowdPawnMeetingCenter(FName InTeamName = FName(TEXT("All Crowd Teams")), AIDTacticMeta* InTacticMeta = nullptr, int32 InGroupIndex = -1);

	UFUNCTION(BlueprintCallable)
	void GetCrowdPawns(UPARAM(ref) TArray<APawn*>& OutCrowdPawnArray, FName InTeamName = FName(TEXT("All Crowd Teams")), AIDTacticMeta* InTacticMeta = nullptr, int32 InGroupIndex = -1);

	UFUNCTION(BlueprintCallable)
	FName GetCrowdPawnTeamName(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	double GetCrowdPawnAdditionTime(APawn* InPawn);

protected:

	//void TryValidateCrowdPawns();

	//bool RemoveDeadCrowdPawns();

	//bool RemoveInvalidCrowdPawns();

	FCrowdPawnData* GetEditableCrowdPawnData(const APawn* InPawn);

	TArray<FCrowdPawnData*> CrowdPawnDataArray;

	TArray<FCrowdPawnData> AsyncCrowdPawnDataArray;

	//TArray<FArrayEditAction> CrowdPawnDataArrayEditActionArray;

	//bool bNeedRecordCrowdPawnDataArrayEditActions;

	float LastCrowdPawnsValidationTime;

// CrowdPawn // End

// AIGrid // Begin
public:

	// return: True, if AIGridPoint found
	UFUNCTION(BlueprintCallable)
	bool GetNearestAIGridPointOpenedFromPoint(FVector InPoint, APawn* InQuerierPawn, FVector& OutAIGridPoint, bool bUntakenOnly = true) const;

	// return: True, if AIGridPoint found
	UFUNCTION(BlueprintCallable)
	bool TakeNearestAIGridPointOpenedFromPoint(FVector InPoint, APawn* InQuerierPawn, FVector& OutAIGridPoint) const;

	// return: True, if AIGridPoint found
	UFUNCTION(BlueprintCallable)
	bool TakeNearestAIGridPointOpenedFromPointInRadius(FVector InPoint, APawn* InQuerierPawn, FVector InCenterLocation, float InRadius, FVector& OutAIGridPoint) const;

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

	FAIGridPointData* GetNearestAIGridPointDataOpenedForPoint(FVector InPoint, APawn* InContextPawn, bool bUntakenOnly = true) const;

	FAIGridPointData* GetNearestAIGridPointDataOpenedForPointInRadius(FVector InPoint, APawn* InContextPawn, FVector InCenterLocation = FVector::ZeroVector, float InRadius = MAX_FLT, bool bUntakenOnly = true) const;

	TArray<FVector> NewAIGridPointArray;

	TArray<FAIGridPointData*> AIGridPointDataArray;

	TArray<FAIGridPointData> AsyncAIGridPointDataArray;

	//TArray<FArrayEditAction> AIGridPointDataArrayEditActionArray;

	//bool bNeedRecordAIGridPointDataArrayEditActions;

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

	//TArray<FArrayEditAction> CrowdTeamAndAIGridPointLinkDataArrayEditActionArray;

	//bool bNeedRecordCrowdTeamAndAIGridPointLinkDataArrayEditActions;
// CrowdTeam + AIGrid // End

// CrowdPawn + AIGrid // Begin
public:

	FVector TakeRelevantAIGridPoint(APawn* InPawn, bool bCovered);

	void GetAIGridPointsTakenByPawn(APawn* InPawn, TArray<FVector>& OutAIGridPointArray) const;

	bool TryFreeAIGridPoints(APawn* InPawn) const;

	const TArray<FCrowdPawnAndAIGridPointLinkData*>& GetCrowdPawnAndAIGridPointLinks() { return CrowdPawnAndAIGridPointLinkDataArray; }

	// Has a few nuances
	void GetPointsBorderingWithCoveredAIGridPoints(const APawn* InInquiringPawn, TArray<FVector>& OutPointArray);

protected:

	UFUNCTION()
	void TryUpdateCrowdPawnAndAIGridPointLinkData();

	void UpdateCrowdPawnAndAIGridPointLinkPathFindingResults(FLinkDataArrayAsyncCopyContainer<FCrowdPawnAndAIGridPointLinkData, FCrowdPawnData, FAIGridPointData>* InLinkDataArrayAsyncCopyContainer);

	//void OnCrowdPawnToAIGridPointNavPathQuery(int32 InUniqueQueryID, ENavigationQueryResult::Type InNavigationQueryResult, FNavPathSharedPtr InNavPathSharedPtr);

	void UpdateAIGridPointsCoverageFromCrowdPawns(FLinkDataArrayAsyncCopyContainer<FCrowdPawnAndAIGridPointLinkData, FCrowdPawnData, FAIGridPointData>* InLinkDataArrayAsyncCopyContainer);

	void UpdateAIGridPointsCoverageForCrowdPawns(FLinkDataArrayAsyncCopyContainer<FCrowdPawnAndAIGridPointLinkData, FCrowdPawnData, FAIGridPointData>* InLinkDataArrayAsyncCopyContainer);

	void UpdateAIGridPointBattlefieldZoneTypesForCrowdPawns(FLinkDataArrayAsyncCopyContainer<FCrowdPawnAndAIGridPointLinkData, FCrowdPawnData, FAIGridPointData>* InLinkDataArrayAsyncCopyContainer);

	//void OnCrowdPawnInvalidity(FCrowdPawnData* InCrowdPawnData);

	//void OnCrowdPawnValidity(FCrowdPawnData* InCrowdPawnData);

	FVector GetNearestToLocationCrowdPawnLocation(FVector InLocation);

	TArray<FCrowdPawnAndAIGridPointLinkData*> CrowdPawnAndAIGridPointLinkDataArray;

	TArray<FCrowdPawnAndAIGridPointLinkData> AsyncCrowdPawnAndAIGridPointLinkDataArray;

	//TArray<FArrayEditAction> CrowdPawnAndAIGridPointLinkDataArrayEditActionArray;

	//bool bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions;

	float LastCrowdPawnAndAIGridPointLinkDataUpdateTime;

	bool bIsCrowdPawnAndAIGridPointLinkDataUpdateInProcess;
// CrowdPawn + AIGrid // End

// CrowdTeam + CrowdPawn // Begin
public: 

	void TryUpdateCrowdTeamContactData(APawn* InQuerierPawn, APawn* InContactCrowdPawn);

	// @param: Nearest youngest LastPerceivedEnemyLocation. ZeroVector, if haven't relevant location
	// @return: True, if found
	UFUNCTION(BlueprintCallable)
	bool GetRelevantPerceivedEnemyLastLocation(APawn* InInquiringPawn, FVector& OutLocation, float& OutLocationAge);

protected:

	TArray<FCrowdTeamAndCrowdPawnLinkData*> CrowdTeamAndCrowdPawnLinkDataArray;

// CrowdTeam + CrowdPawn // End

// Tactics // Begin
public:

	void AddTactic(TSubclassOf<AIDTacticMeta>& InTacticClass);

	FTacticTask* TryTakeTacticTask(APawn* InPawn);

protected:

	AIDTacticMeta* GetRelevantTacticForCrowdPawn(FCrowdPawnData* InCrowdPawnData, TArray<AIDTacticMeta*> IgnoringTacticMetaArray);

	void TryChangeTacticsForCrowdPawns();

	void TryDeleteOldTacticTasks();

	void TryRecomposeTacticGroups();

	void TryGenerateTacticTasks();

	bool TryDeleteTacticTaskByExecutorPawn(APawn* InPawn);

	TArray<AIDTacticMeta*> TacticMetaArray;

	TArray<FTacticProcessData*> TacticProcessDataArray;

	TArray<FTacticTask*> TacticTaskArray;

	float LastChangeTacticsForCrowdPawnsTime;

	float LastTryGenerateTacticTaskTime;
// Tactics // End

// Tactics + CrowdPawn // Begin
public:

	//UFUNCTION(BlueprintCallable)
	//void GetGroupedCrowdPawnArray(FName InTeamName, UPARAM(ref) TArray<FGroupedCrowdPawn>& OutGroupedCrowdPawnArray);

	UFUNCTION(BlueprintCallable)
	bool IsPawnFollowThisTactic(APawn* InPawn, AIDTacticMeta* InTacticMeta);

	UFUNCTION(BlueprintCallable)
	float GetGroupPercentage(int32 InGroupIndex, UPARAM(ref) TArray<FGroupedCrowdPawn>& InGroupedCrowdPawnArray) const;

	UFUNCTION(BlueprintCallable)
	void SortGroupedCrowdPawnsByDistanceTo(FVector InLocation, UPARAM(ref) TArray<FGroupedCrowdPawn>& OutGroupedCrowdPawnArray);

	UFUNCTION(BlueprintCallable)
	void SortCrowdPawnsByDistanceTo(FVector InLocation, UPARAM(ref) TArray<APawn*>& OutPawnArray);

	const TArray<FTacticProcessAndCrowdPawnLinkData*>& GetTacticProcessAndCrowdPawnLinks() { return TacticProcessAndCrowdPawnLinkDataArray; }

protected:

	TArray<FTacticProcessAndCrowdPawnLinkData*> TacticProcessAndCrowdPawnLinkDataArray;
// Tactics + CrowdPawn // End

// CrowdPawn + CrowdPawn // Begin
protected:

	//void TryUpdateCrowdPawnAndCrowdPawnLinkData();

	TArray<FCrowdPawnAndCrowdPawnLinkData*> CrowdPawnAndCrowdPawnLinkDataArray;

	TArray<FCrowdPawnAndCrowdPawnLinkData> AsyncCrowdPawnAndCrowdPawnLinkDataArray;

	//TArray<FArrayEditAction> CrowdPawnAndCrowdPawnLinkDataArrayEditActionArray;

	//bool bNeedRecordCrowdPawnAndCrowdPawnLinkDataArrayEditActions;

	float LastCrowdPawnAndCrowdPawnLinkDataUpdateTime;

	bool bIsCrowdPawnAndCrowdPawnLinkDataUpdateInProcess;

// CrowdPawn + CrowdPawn // End
};
