// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/AI/IDCrowdManagerSettings.h"
#include "Gameplay/AI/Tactics/TacticSettingTypes.h"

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

	FTacticTask() {}

	FTacticTask(APawn* InExecutor) : Executor(InExecutor) {}

	void operator << (const FGroupTacticAction& InGroupTacticAction);

	void Init(const FGroupTacticAction& InGroupTacticAction) { *this << InGroupTacticAction; }

	bool IsCompleted();

	UPROPERTY()
	APawn* Executor;

	UPROPERTY()
	float ExecutionStartTime;

	UPROPERTY()
	float MinExecutionTime;

	UPROPERTY()
	EGroupTacticActionType GroupTacticActionType;

	UPROPERTY()
	EMoveToTargetType MoveToTargetType;

	UPROPERTY()
	FVector TargetLocationForMoving;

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
	FCrowdPawnData() : GroupIndex(-1) {}

	FCrowdPawnData(APawn* InPawn, FName InTeamName) : FVertexData(InPawn), TeamName(InTeamName) 
	{ 
		bValid = false;
		GroupIndex = -1; 
	}

// Vertex: APawn* CrowdPawn;

// Metadata
	UPROPERTY(BlueprintReadOnly)
	bool bValid;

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

	FAIGridPointData(FVector& InAIGridPointLocation) : FVertexData(InAIGridPointLocation), bValid(true) {}

// Vertex: FVector AIGridPoint;

// Metadata
	UPROPERTY(BlueprintReadOnly)
	bool bValid;

	//UPROPERTY(BlueprintReadOnly)
	//EBattlefieldZoneType CommonBattlefieldZoneType;
};

struct FCrowdTeamAndAIGridPointLinkData : public FLinkData<FName, FVector>
{
	FCrowdTeamAndAIGridPointLinkData() {}

	FCrowdTeamAndAIGridPointLinkData(FName& InTeamName, FVector& InAIGridPoint) : FLinkData(InTeamName, InAIGridPoint) {}

// Vertices: FName* TeamName, FVector* AIGridPoint

// Link Metadata

	// BattlefieldZoneType of AIGridPoint for CrowdTeam
	//UPROPERTY(BlueprintReadOnly)
	//EBattlefieldZoneType BattlefieldZoneType;
};

struct FCrowdPawnAndAIGridPointLinkData : public FLinkData<APawn*, FVector>
{
	FCrowdPawnAndAIGridPointLinkData() {}

	FCrowdPawnAndAIGridPointLinkData(APawn* InPawn, FVector& InAIGridPoint) : FLinkData(InPawn, InAIGridPoint) {}

	void SetBattlefieldZoneType(EBattlefieldZoneType InBattlefieldZoneType);

// Vertices: APawn* CrowdPawn, FVector* AIGridPoint;

// Link Metadata
	FPathFindingResult PathFindingResult;

	UPROPERTY(BlueprintReadOnly)
	bool bCoveredFrom; // AIGridPoint Covered From CrowdPawn

	UPROPERTY(BlueprintReadOnly)
	bool bCoveredFor; // AIGridPoint Covered For CrowdPawn;

	UPROPERTY(BlueprintReadOnly)
	bool bTaken; // AIGridPoint taken by CrowdPawn

	UPROPERTY(BlueprintReadOnly)
	EBattlefieldZoneType BattlefieldZoneType;

	UPROPERTY(BlueprintReadOnly)
	float LastBattlefieldZoneTypeChangeTime;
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

	UPROPERTY()
	class UIDCrowdManagerSettings* Settings;

	UNavigationSystemV1* NavSystem;

// Base // End

// Graph structure common // Begin
protected:

	template<typename LinkDataType, typename FirstVertexType, typename SecondVertexType>
	LinkDataType* MakeLink(FirstVertexType& InFirstVertex, SecondVertexType& InSecondVertex);

	template<typename FirstVertexType, typename LinkDataType>
	bool DeleteLinksByFirstVertex(FirstVertexType& InVertex, TArray<LinkDataType*>& InLinkDataArray);

	template<typename SecondVertexType, typename LinkDataType>
	bool DeleteLinksBySecondVertex(SecondVertexType& InVertex, TArray<LinkDataType*>& InLinkDataArray);

// Graph structure common // End

// Debug // Begin
public:

	UFUNCTION(BlueprintCallable)
	void SetDebugContextPawn(APawn* InPawn) { DebugContextPawn = InPawn; };

protected:

	void DrawAIGridDebug();

	float LastDrawAIGridDebugTime;

	APawn* DebugContextPawn;
// Debug // End

// CrowdTeam // Begin
public:

	const TArray<FCrowdTeamData*>& GetCrowdTeamDataArray() { return CrowdTeamDataArray; }

	FName GetRelevantEnemyTeamName(FName InInquiringTeamName);

protected:

	TArray<FCrowdTeamData*> CrowdTeamDataArray;

	UPROPERTY()
	bool bCanEditCrowdTeamData;

// CrowdTeam // End

// CrowdPawn // Begin
public: 

	UFUNCTION(BlueprintCallable)
	void TryAddCrowdPawn(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	bool RemoveCrowdPawn(APawn* InPawn);

	TArray<FCrowdPawnData*>& GetCrowdPawnDataArray() { return CrowdPawnDataArray; }

	FCrowdPawnData* GetCrowdPawnData(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	FVector GetPawnsMeetingCenter(TArray<APawn*> InPawnArray);

	UFUNCTION(BlueprintCallable)
	FVector GetCrowdPawnMeetingCenter(FName InTeamName = FName(TEXT("All Crowd Teams")), int32 InGroupIndex = -1);

protected:

	void ValidateCrowdPawns();

	//bool RemoveDeadCrowdPawns();

	bool RemoveInvalidCrowdPawns();

	TArray<FCrowdPawnData*> CrowdPawnDataArray;

	UPROPERTY()
	bool bCanEditCrowdPawnData;

	float LastCrowdPawnsValidationTime;

// CrowdPawn // End

// AIGrid // Begin
protected:

	UFUNCTION()
	void TryUpdateNewAIGridCenter();

	UFUNCTION()
	void TryRegenerateAIGrid();

	void OnAIGridRegenerationTrace(const FTraceHandle& InTraceHandle, FTraceDatum& InTraceDatum);

	UFUNCTION()
	void DeleteInvalidAIGridPoints();

	UFUNCTION()
	void AddNewAIGridPoints();

	TArray<FAIGridPointData*> NewAIGridPointDataArray;

	TArray<FAIGridPointData*> AIGridPointDataArray;

	UPROPERTY()
	bool bCanEditAIGridPointData;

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

	UPROPERTY()
	bool bCanEditCrowdTeamAndAIGridPointLinkData;

// CrowdTeam + AIGrid // End

// CrowdPawn + AIGrid // Begin
public:

	FVector TakeRelevantAIGridPoint(APawn* InPawn, bool bCovered);

	bool TryFreeAIGridPoint(APawn* InPawn);

	const TArray<FCrowdPawnAndAIGridPointLinkData*>& GetCrowdPawnAndAIGridPointLinks() { return CrowdPawnAndAIGridPointLinkDataArray; }

protected:

	UFUNCTION()
	void TryUpdateCrowdPawnAndAIGridPointLinkData();

	UFUNCTION()
	void TryUpdateCrowdPawnAndAIGridPointLinkPathFindingResults();

	void OnCrowdPawnToAIGridPointNavPathQuery(int32 InUniqueQueryID, ENavigationQueryResult::Type InNavigationQueryResult, FNavPathSharedPtr InNavPathSharedPtr);

	UFUNCTION()
	void TryUpdateAIGridPointsCoverageFromCrowdPawns();

	UFUNCTION()
	void TryUpdateAIGridPointsCoverageForCrowdPawns();

	UFUNCTION()
	void TryUpdateAIGridPointBattlefieldZoneTypesForCrowdPawns();

	TArray<FCrowdPawnAndAIGridPointLinkData*> CrowdPawnAndAIGridPointLinkDataArray;

	UPROPERTY()
	bool bCanEditCrowdPawnAndAIGridPointLinkData;

	UPROPERTY()
	float LastCrowdPawnAndAIGridPointLinkPathFindingResultsUpdateTime;

	UPROPERTY()
	float LastAIGridPointFromCrowdPawnsCoverageUpdateTime;

	UPROPERTY()
	float LastAIGridPointForCrowdPawnsCoverageUpdateTime;

	UPROPERTY()
	float LastAIGridPointBattlefieldZoneTypesUpdateTime;

	//UPROPERTY()
	//int32 PathFindingQueryIDToRemoveNum;

	FNavPathQueryDelegate CrowdPawnToAIGridPointNavPathQueryDelegate;

	TDoubleLinkedList<TPair<int32, FCrowdPawnAndAIGridPointLinkData*>> CrowdPawnAndAIGridPointLinkDataForPathFindingQueryIDList;

// CrowdPawn + AIGrid // End

// Tactics // Begin
public:

	void AddTactic(TSubclassOf<AIDTacticMeta>& InTacticClass);

	void TakeTacticTask(APawn* InPawn);

protected:

	void TryChangeActiveTacticsForCrowdTeams();

	void TryGenerateTacticTasks();

	void RecomposeGroupsForNextTacticAction(FCrowdTeamData* InCrowdTeamData);

	TArray<AIDTacticMeta*> TacticMetaArray;

	TArray<FTacticTask*> TacticTaskArray;

	float LastChangeActiveTacticsForCrowdTeamsTime;

	float LastTryGenerateTacticTask;

// Tactics // End
};
