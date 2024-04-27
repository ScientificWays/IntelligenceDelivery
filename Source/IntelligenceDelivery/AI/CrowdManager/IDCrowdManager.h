// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/IDMutex.h"
#include "IDCrowdManagerTypes.h"

#include "IDCrowdManager.generated.h"

//DECLARE_LOG_CATEGORY_EXTERN(IDCrowdManagerLogCategory, Display, All);

class AIDCrowdManagerSettings;

class IDMutex;
class AIDTactic;
struct FGroupTacticAction;

struct FPathFindingQuery;
struct FPathFindingResult;
struct FTraceHandle;
struct FTraceDatum;

UCLASS()
class INTELLIGENCEDELIVERY_API UIDCrowdManager final : public UCrowdManager
{
	GENERATED_BODY()

	friend AIDCrowdManagerSettings;

	friend FTacticTask;

// Base
public:

	UIDCrowdManager();

	void RequestSetup(AIDCrowdManagerSettings* InSettings);

	const AIDCrowdManagerSettings* GetSettings() { return Settings; }

	const AIDCrowdManagerSettings* GetPreviousSettings() { return PreviousSettings; }

protected:

	virtual void OnNavDataRegistered(ANavigationData& NavData) override; // UCrowdManagerBase
	virtual void Tick(float InDeltaSeconds) override;

	void TrySetup();

	UPROPERTY()
	AIDCrowdManagerSettings* NewSettings;

	UPROPERTY()
	AIDCrowdManagerSettings* Settings;     IDMutex SettingsMutex;

	UPROPERTY()
	AIDCrowdManagerSettings* PreviousSettings;

	UPROPERTY()
	UNavigationSystemV1* NavSystem;
// ~Base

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

	void DeleteCrowdTeamData(const FName& InTeamName);

	TArray<FCrowdTeamData*> CrowdTeamDataArray;

	TMap<FName, FCrowdTeamData*> CrowdTeamDataMap;
// ~CrowdTeam

// CrowdPawn
public: 

	UFUNCTION(BlueprintCallable)
	void RequestAddCrowdPawn(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	void RequestRemoveCrowdPawn(APawn* InPawn);

	TArray<FCrowdPawnData*>& GetCrowdPawnDataArray();

	const FCrowdPawnData* GetCrowdPawnData(const APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	FName GetCrowdPawnTeamName(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	double GetCrowdPawnCreationTime(APawn* InPawn);
	
	UFUNCTION(BlueprintCallable)
	FVector GetPawnsMeetingCenter(TArray<APawn*> InPawnArray);

	/* @param InSpecificLocationArray - specific locations that traced from for check occlusion before InPawn (can be empty) */
	UFUNCTION(BlueprintCallable)
	bool IsCrowdPawnInCover(APawn* InPawn, TArray<FVector>& InSpecificLocationArray);

protected:

	void TryCreateAndAddCrowdPawnData();

	void RequestDeleteCrowdPawnData(FCrowdPawnData* InCrowdPawnData);

	void TryDeletePendingCrowdPawnData();

	void TryUpdateCrowdPawnData();

	FCrowdPawnData* GetEditableCrowdPawnData(const APawn* InPawn);

	TArray<APawn*> PendingToAddCrowdPawnArray;

	TArray<FCrowdPawnData*> CrowdPawnDataArray;

	TMap<APawn*, FCrowdPawnData*> CrowdPawnDataMap;

	int32 PendingToDeleteCrowdPawnDataNum;
// ~CrowdPawn

// AIGrid
public:

	// @return: result AIGridPoint
	UFUNCTION(BlueprintCallable)
	FVector GetNearestAIGridPointOpenedForPoint(const FVector& InPoint, const APawn* InContextPawn, bool const bUntakenOnly = true);

	UFUNCTION(BlueprintCallable)
	FVector TakeNearestAIGridPointOpenedForPoint(const FVector InPoint, APawn* InContextPawn);

	UFUNCTION(BlueprintCallable)
	FVector TakeNearestAIGridPointOpenedForPointInRadius(const FVector InPoint, APawn* InContextPawn, const FVector InCenterLocation, const float InRadius);

protected:

	FAIGridPointData* GetNearestAIGridPointDataOpenedForPointInRadius(const FVector InPoint, const APawn* InContextPawn, const FVector InCenterLocation = FVector::ZeroVector, const float InRadius = MAX_FLT, const bool bUntakenOnly = true);

	UPROPERTY()
	TArray<FVector> PendingToAddAIGridPointArray;

	TArray<FAIGridPointData*> AIGridPointDataArray;

	UPROPERTY()
	int32 PendingToDeleteAIGridPointDataNum;
// ~AIGrid

// CrowdTeam + CrowdPawn
public:

	void RequestDeleteCrowdTeamAndCrowdPawnLinkData(FCrowdTeamAndCrowdPawnLinkData* InCrowdTeamAndCrowdPawnLinkData);

	void TryDeletePendingCrowdTeamAndCrowdPawnLinkData();

	bool TryUpdateCrowdTeamContactData(APawn* InContextPawn, APawn* InContactCrowdPawn);

	// @param: Nearest youngest LastPerceivedEnemyLocation. ZeroVector, if haven't relevant location
	// @return: True, if found
	UFUNCTION(BlueprintCallable)
	bool TryGetRelevantPerceivedEnemyLastLocation(APawn* InInquiringPawn, FVector& OutLocation, float& OutLocationAge);

protected:

	TArray<FCrowdTeamAndCrowdPawnLinkData*> CrowdTeamAndCrowdPawnLinkDataArray;

	int32 PendingToDeleteCrowdTeamAndCrowdPawnLinkDataNum;

// ~CrowdTeam + CrowdPawn

// CrowdPawn + AIGrid
public:

	FVector TakeRelevantAIGridPoint(APawn* InContextPawn, const bool bCoveredFor);

	void GetAIGridPointsTakenByPawn(APawn* InPawn, TArray<FVector>& OutAIGridPointArray) const;

	bool TryFreeAIGridPoints(const APawn* InPawn);

	const TArray<FCrowdPawnAndAIGridPointLinkData*>* TryGetCrowdPawnAndAIGridPointLinks();

	APawn* GetNearestToLocationCrowdPawn(FVector InLocation);

	void GetPointsBorderingWithCoveredAIGridPoints(const APawn* InContextPawn, TArray<FVector>& OutPointArray);

protected:

	void TryUpdateNewAIGridCenter();

	// @return: true: successfully dispatched to update
	bool RequestAIGridRegeneration();

	void OnAIGridPenetratingTrace(TArray<FHitResult>& InHitResultArray);

	void RequestCreateAndAddAIGridPointData(FVector& InAIGridPoint);

	void TryCreateAndAddAIGridPointData();

	void RequestDeleteAIGridPointData(FAIGridPointData* InAIGridPointData);

	void TryDeletePendingAIGridPointData();

	void TryAddPendingCrowdPawnAndAIGridPointLinkData();

	void RequestDeleteCrowdPawnAndAIGridPointLinkData(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData);

	void TryDeletePendingCrowdPawnAndAIGridPointLinkData();

	// @return: true: just flagged
	bool FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_PathFindingResult(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData);

	// @return: true: successfully dispatched to update
	bool RequestUpdateCrowdPawnAndAIGridPointLinkData_PathFindingResult(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData);

	void RecordCrowdPawnAndAIGridPointLinkData_PathFindingResult(int32 InQueryID, ENavigationQueryResult::Type InNavigationQueryResult, const FNavPathSharedPtr& InPath);

	// @return: true: just flagged
	bool FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFor(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData);

	// @return: true: successfully dispatched to update
	bool RequestUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFor();

	// @return: true: just flagged
	bool FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFrom(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData);

	// @return: true: successfully dispatched to update
	bool RequestUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFrom();

	// @return: true: just flagged
	bool FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_BattlefieldZoneType(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData);

	// @return: true: successfully dispatched to update
	bool RequestUpdateCrowdPawnAndAIGridPointLinkData_BattlefieldZoneType(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData);

	UPROPERTY()
	double LastNewAIGridCenterUpdateTime;

	UPROPERTY()
	double LastAIGridRegenerationTime;

	UPROPERTY()
	FVector NewAIGridCenter;

	UPROPERTY()
	FVector AIGridCenter;

	const AIDCrowdManagerSettings* LastUsedIDCrowdManagerSettings;

	TArray<FCrowdPawnAndAIGridPointLinkData*> CrowdPawnAndAIGridPointLinkDataArray;

	TArray<FCrowdPawnAndAIGridPointLinkData*> PendingToAddCrowdPawnAndAIGridPointLinkDataArray;

	int32 PendingToDeleteCrowdPawnAndAIGridPointLinkDataNum;

	TMap<int32, FCrowdPawnAndAIGridPointLinkData*> PathFindingQueryIDToCrowdPawnAndAIGridPointLinkDataMap;

	FNavPathQueryDelegate NavPathQueryDelegate;
// ~CrowdPawn + AIGrid

// TacticProcess + CrowdPawn
public:

	UFUNCTION(BlueprintCallable)
	FVector GetCrowdPawnsMeetingCenter(FName InTeamName = FName(TEXT("All Crowd Teams")), AIDTactic* InTactic = nullptr, int32 InGroupIndex = -1);

	UFUNCTION(BlueprintCallable)
	void GetCrowdPawns(UPARAM(ref) TArray<APawn*>& InOutCrowdPawnArray, FName InTeamName = FName(TEXT("All Crowd Teams")), AIDTactic* InTactic = nullptr, int32 InGroupIndex = -1);

	void RequestCreateAndAddTactic(TSubclassOf<AIDTactic>& InTacticClass);

	FTacticTask* TryTakeTacticTask(APawn* InPawn, bool bStartExecution = true);

protected:

	void SetupTacticTask(FTacticTask* InTacticTask, const FGroupTacticAction& InGroupTacticAction);

	AIDTactic* TryGetRelevantTacticForCrowdPawn(FCrowdPawnData* InCrowdPawnData, TArray<AIDTactic*> IgnoringTacticArray);

	void TryChangeTacticsForCrowdPawns();

	void TryDeletePendingTacticTasks();

	void TryRecomposeTacticGroups();

	void TryGenerateTacticTasks();

	bool TryDeleteTacticTaskByExecutorPawn(APawn* InPawn);

	void RequestDeleteTacticProcessAndCrowdPawnLinkData(FTacticProcessAndCrowdPawnLinkData* InTacticProcessAndCrowdPawnLinkData);

	void TryDeletePendingTacticProcessAndCrowdPawnLinkData();

	TArray<AIDTactic*> TacticArray;

	TArray<FTacticProcessData*> TacticProcessDataArray;

	TArray<FTacticTask*> TacticTaskArray;

	float LastChangeTacticsForCrowdPawnsTime;

	float LastTryGenerateTacticTaskTime;

	const TArray<FTacticProcessAndCrowdPawnLinkData*>& GetTacticProcessAndCrowdPawnLinks() { return TacticProcessAndCrowdPawnLinkDataArray; }

protected:

	TArray<FTacticProcessAndCrowdPawnLinkData*> TacticProcessAndCrowdPawnLinkDataArray;

	int32 PendingToDeleteTacticProcessAndCrowdPawnLinkDataNum;
// ~TacticProcess + CrowdPawn

// Tactics
public:

	UFUNCTION(BlueprintCallable)
	bool IsPawnFollowThisTactic(APawn* InPawn, AIDTactic* InTactic);

	UFUNCTION(BlueprintCallable)
	AIDTactic* GetPawnTactic(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	float GetGroupPercentage(int32 InGroupIndex, UPARAM(ref) TArray<FGroupedCrowdPawn>& InGroupedCrowdPawnArray) const;

	UFUNCTION(BlueprintCallable)
	void SortGroupedCrowdPawnsByDistanceTo(FVector InLocation, UPARAM(ref) TArray<FGroupedCrowdPawn>& OutGroupedCrowdPawnArray);

	UFUNCTION(BlueprintCallable)
	void SortCrowdPawnsByDistanceTo(FVector InLocation, UPARAM(ref) TArray<APawn*>& OutPawnArray);
// ~Tactics
};
