// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/IDGraphStructureHelpers.h"

#include "AI/Tactics/TacticSettingTypes.h"

#include "IDCrowdManagerTypes.generated.h"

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

	void StartExecution();

	bool IsInfinite();

	bool CanBeCompletedNow();

	bool IsCompleted();

	UPROPERTY()
	class AIDTactic* Tactic;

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

	UPROPERTY()
	FVector Location;                           IDMutex LocationMutex;

	UPROPERTY()
	FVector ViewLocation;                       IDMutex ViewLocationMutex;

	UPROPERTY()
	FVector ViewDirection;                      IDMutex ViewDirectionMutex;

	UPROPERTY()
	FNavAgentProperties NavAgentProperties;     IDMutex NavAgentPropertiesMutex;

	UPROPERTY()
	const FName TeamName;                       

	UPROPERTY()
	double CreationTime;                        IDMutex AdditionTimeMutex;

	UPROPERTY()
	bool bPendingToDelete;
};

struct FAIGridPointData : public FVertexData<FVector>
{
	FAIGridPointData() {}

	FAIGridPointData(FVector& InAIGridPointLocation) : FVertexData(InAIGridPointLocation), HolderPawn(nullptr), bPendingToDelete(false)  {}

	UPROPERTY()
	APawn* HolderPawn;     IDMutex HolderPawnMutex;

	UPROPERTY()
	bool bPendingToDelete;
};

struct FTacticProcessData : public FVertexData<class AIDTactic*>
{
	FTacticProcessData() {}

	FTacticProcessData(class AIDTactic* InTactic) : FVertexData(InTactic), LoopIndex(0), TacticStepIndex(0) {}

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

	FTacticProcessAndCrowdPawnLinkData(FTacticProcessData* InTacticProcessData, FCrowdPawnData* InCrowdPawnData) : FLinkData(InTacticProcessData, InCrowdPawnData), bPendingToDelete(false) {}

	UPROPERTY(BlueprintReadOnly)
	int32 GroupIndex;

	bool bPendingToDelete;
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

	FCrowdPawnAndAIGridPointLinkData(FCrowdPawnData* InCrowdPawnData, FAIGridPointData* InAIGridPointData) : FLinkData(InCrowdPawnData, InAIGridPointData) {}

	UPROPERTY()
	int32 PathFindingQueryID;

	// Path finding result from CrowdPawn to AIGridPoint
	UPROPERTY()
	FPathFindingResult PathFindingResult;         IDMutex PathFindingResultMutex;       double PathFindingResultLastUpdateTime;              float PathFindingResultLastUpdateDeltaTime;       bool bPathFindingResultPendingToUpdate;

	// AIGridPoint Covered For CrowdPawn
	UPROPERTY()
	bool bCoveredFor;                             IDMutex CoveredForMutex;              double CoveredForLastUpdateTime;                     float CoveredForLastUpdateDeltaTime;              bool bCoveredForPendingToUpdate;

	// AIGridPoint Covered From CrowdPawn
	UPROPERTY()
	bool bCoveredFrom;                            IDMutex CoveredFromMutex;             double CoveredFromLastUpdateTime;                    float CoveredFromLastUpdateDeltaTime;             bool bCoveredFromPendingToUpdate;

	UPROPERTY()
	EBattlefieldZoneType BattlefieldZoneType;     IDMutex BattlefieldZoneTypeMutex;     double BattlefieldZoneTypeLastUpdateTime;            float BattlefieldZoneTypeLastUpdateDeltaTime;     bool BattlefieldZoneTypePendingToUpdate;

	bool bPendingToDelete;
};

struct FCrowdTeamAndCrowdPawnLinkData : public FLinkData<FCrowdTeamData*, FCrowdPawnData*>
{
	FCrowdTeamAndCrowdPawnLinkData() {}

	FCrowdTeamAndCrowdPawnLinkData(FCrowdTeamData* InCrowdTeamData, FCrowdPawnData* InCrowdPawnData) : FLinkData(InCrowdTeamData, InCrowdPawnData), CrowdPawnLastPerceivedLocation(FVector::ZeroVector), CrowdPawnLastPerceivedLocationRecordTime(MIN_dbl), bPendingToDelete(false) {}
	
	UPROPERTY()
	FVector CrowdPawnLastPerceivedLocation;

	UPROPERTY()
	float CrowdPawnLastPerceivedLocationRecordTime;

	bool bPendingToDelete;
};

//struct FCrowdPawnAndCrowdPawnLinkData : public FLinkData<FCrowdPawnData*, FCrowdPawnData*>
//{
//	FCrowdPawnAndCrowdPawnLinkData() {}
//
//	FCrowdPawnAndCrowdPawnLinkData(FCrowdPawnData* InFirstCrowdPawnData, FCrowdPawnData* InSecondCrowdPawnData) : FLinkData(InFirstCrowdPawnData, InSecondCrowdPawnData) {}
//
//	UPROPERTY()
//	bool bContinuousPathFromFirstToSecond = false;
//
//	UPROPERTY()
//	bool bContinuousPathFromSecondToFirst = false;
//};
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

