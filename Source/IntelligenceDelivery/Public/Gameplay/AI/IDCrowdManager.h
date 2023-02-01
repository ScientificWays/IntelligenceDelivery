// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"
#include "Navigation/CrowdManager.h"
#include "Templates/SharedPointer.h"
#include "Gameplay/AI/Tactics/TacticSettingTypes.h"
#include "IDCrowdManager.generated.h"

struct FAIGridPoint;
struct FPathFindingQuery;

class AIDTacticMeta;

USTRUCT(BlueprintType)
struct FAIGridParams
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float HalfSize = 3500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float SpaceBetween = 200.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float AverageSpaceBetweenLayers = 1500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float MinSpaceBetweenLayers = 200.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1", ClampMax = "100"))
	int32 MaxLayersNum = 4;

	UPROPERTY()
	int32 GridSize;

	UPROPERTY()
	int32 GridSizeSquared;

	FAIGridParams() : GridSize((HalfSize * 2) / SpaceBetween), GridSizeSquared(GridSize * GridSize) {}
};

USTRUCT(BlueprintType)
struct FIDCrowdManagerConfig
{
	GENERATED_BODY()

	// Show debug boxes on AIGridPoints in AIGrid regeneration process
	UPROPERTY(Category = "AIGrid Regeneration", DisplayName = "Show AIGrid", EditDefaultsOnly, BlueprintReadOnly)
	bool bShowAIGrid = false;

	// Center here is center of gravity of all attaking pawns with same mass, is like center of the battle
	UPROPERTY(Category = "AIGrid Regeneration", DisplayName = "Min Center Displacement To AIGrid Regeneration", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float MinCenterDisplacementToAIGridRegeneration = 700.f;

	UPROPERTY(Category = "AIGrid Regeneration", DisplayName = "AIGrid Regeneration Min Delta Time", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "2.0"))
	float AIGridRegenerationMinDeltaTime = 3.f;

	// Makes AIGridPoints coverage updates more optimized by checking coverage from cluster of pawns instead of each pawn
	UPROPERTY(Category = "AIGridPoint as cover update", EditDefaultsOnly, BlueprintReadOnly)
	bool bUsePawnClustering = true;

	UPROPERTY(Category = "AIGridPoint as cover update", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bUsePawnClustering", ClampMin = "0.0", ClampMax = "500.0"))
	float PawnClusterRadius = 200.f;

	UPROPERTY(Category = "AIGridPoint as cover update", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float CoverPointsUpdateDeltaTime = 1.f;

	UPROPERTY(Category = "Attacking Team", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float TryClearAttackingTeamDeltaTime = 1.f;

	UPROPERTY(Category = "Attacking Team", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float OldPawnForgettingDeltaTime = 30.f;

	UPROPERTY(Category = "Attacking Team", DisplayName = "Relevant AIGrid Points For Pawns Update Delta Time", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float RelevantAIGridPointsForPawnsUpdateDeltaTime = 1.f;

	UPROPERTY(Category = "Tactics", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float TeamZoneRadiusCoefficient = 1.2f;

	UPROPERTY(Category = "Tactics", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float BattlefieldZonesUpdateDeltaTime = 1.0f;

	UPROPERTY(DisplayName = "AIGrid Params", EditDefaultsOnly, BlueprintReadOnly)
	FAIGridParams AIGridParams;
};

USTRUCT()
struct FTacticTask
{
	GENERATED_BODY()

	UPROPERTY()
	bool bValid;

	UPROPERTY()
	APawn* Executor;

	UPROPERTY()
	EGroupTacticActionType GroupTacticActionType;

	UPROPERTY()
	EMoveToTargetType MoveToTargetType;

	UPROPERTY()
	FVector TargetLocationForMoving;

	void operator << (const FGroupTacticAction& InGroupTacticAction);
};

USTRUCT(BlueprintType)
struct FAttackingTeam
{
	GENERATED_BODY()

	FAttackingTeam();

	UPROPERTY(BlueprintReadOnly)
	TArray<APawn*> AttackingPawnArray;

	// Stores ID of group for each pawn from AttackingPawnArray
	UPROPERTY(BlueprintReadOnly)
	TArray<int32> AttackingPawnGroupIndexArray;

	UPROPERTY(BlueprintReadOnly)
	FName TeamName;

	UPROPERTY(BlueprintReadOnly)
	TArray<float> PawnUpdateTimeArray;

	UPROPERTY(BlueprintReadOnly)
	AIDTacticMeta* ActiveTactic = nullptr;

	TArray<FAIGridPoint*> RelevantToPawnCoveredAIGridPointArray;

	TArray<FAIGridPoint*> RelevantToPawnUncoveredAIGridPointArray;

	UPROPERTY()
	FIDCrowdManagerConfig IDCrowdManagerConfig;

	UPROPERTY(BlueprintReadOnly)
	TArray<bool> IsCoveredGridPointForGroupArray;

	UPROPERTY(BlueprintReadOnly)
	FVector TeamZoneCenter;

	UPROPERTY(BlueprintReadOnly)
	float TeamZoneRadius;

	TArray<FAIGridPoint*> TeamBattlefieldZoneTypeAIGridPointArray;

	TArray<FAIGridPoint*> RearBattlefieldZoneTypeAIGridPointArray;

	UPROPERTY(BlueprintReadOnly)
	int32 NextTacticActionComplexIndex = 0;

	TArray<FTacticTask*> TacticTaskForPawnArray;

	UPROPERTY()
	bool bCanTryGenerateNewTacticTasks;
};

USTRUCT()
struct FPawnCluster
{
	GENERATED_BODY()

	UPROPERTY()
	APawn* CenterPawn;

	UPROPERTY()
	TArray<APawn*> PawnInClusterArray;

	UPROPERTY()
	FIDCrowdManagerConfig IDCrowdManagerConfig;

	void TryAddPotentialPawns(TArray<APawn*>& PawnArrayToPotentialAdding);

	FPawnCluster() {}

	FPawnCluster(APawn* InCenterPawn) : CenterPawn(InCenterPawn) {}
};

// Main tool for manage crowd here is grid of AIGridPoints
// It's permanetly has certain number of this points and certain number of layers defined by FAIGridParams
// Grid stored in AllAIGridPointArray
// Grid generates by grid of traces, which has multiple overlap through map from up to down on shapes
// Grid locates in abstract volume with center in "meeting center", which calculated as center of gravity of all pawns in all attacking teams, which added when some AI or player seen it
// 
// In manager AIGridPoints defines is as covered or uncovered, defines BattlefieldZoneType (like front, rear, flank, ...)
// ...
UCLASS()
class INTELLIGENCEDELIVERY_API UIDCrowdManager : public UCrowdManager
{
	GENERATED_BODY()

public:

	UIDCrowdManager();

	const FAttackingTeam* TryAddAttackingPawn(APawn* InPawn);

	const FAttackingTeam* GetAttackingTeam(APawn* InPawn);

	const FAIGridPoint* TakeRelevantAIGridPointForPawn(APawn* InInquiringPawn, bool bCovered);

	UFUNCTION(BlueprintCallable)
	FVector GetMeetingCenterOfPawns(TArray<APawn*> InPawnArray);

	// If according AIGridPoint == nullptr, location will be equal ZeroVector // Need for blueprint
	UFUNCTION(BlueprintCallable)
	void GetAllGridPointLocationArray(TArray<FVector>& OutAIGridPointLocationArray);

	const TArray<FAIGridPoint*>& GetAllGridPointArray() { return AllAIGridPointArray; }

	UFUNCTION(BlueprintCallable)
	const TArray<FAttackingTeam>& GetAllAttackingTeamArray() { return AttackingTeamArray; }

	UFUNCTION(BlueprintCallable)
	const TArray<EBattlefieldZoneType>& GetAIGridPointBattlefieldZoneTypeArray() { return AIGridPointBattlefieldZoneTypeArray; }

	FTacticTask TakeTacticTask(APawn* InPawn);

	void AddTactic(TSubclassOf<AIDTacticMeta>& InTacticClass);

protected:

	virtual void Tick(float InDeltaTime) override;

	int32 GetAIGridPointIndex(FAIGridPoint* InAIGridPoint);

	int32 GetAttackingPawnIndex(APawn* InAttackingPawn, FAttackingTeam* InAttackingTeam = nullptr);

	void AddAttackingPlayerPawn(APawn* InPlayerPawn);

	FAttackingTeam* GetEditableAttackingTeam(APawn* InPawn);

	// @return True, if cleared
	bool RemoveAttackingTeamIfNeed();

	void RemoveAttackingPawn(FAttackingTeam& InAttackingTeam, int32 InPawnIndex);

	// @param InAttackingTeam - optional
	// @return True, if cleared
	bool RemoveAttackingPawnIfNeed(APawn* InPawn, FAttackingTeam* InAttackingTeam = nullptr);

	FVector GetMeetingCenter();

	FVector GetAliquotGridLocation();

	void UpdateCoverageOfGridPointsFor(FAttackingTeam& InAttackingTeam);

	// Need for determine each AIGridPoint as unit of battlefield zone by EBattlefieldZoneType
	void UpdateBattlefieldZoneTypeOfGridPointsForAllTeams();

	void TryClearAttackingTeams();

	// Updates all cover points from all attacking pawns
	void TryUpdateCoverageOfAllGridPoints();

	void CorrectAIGridPointsLayerAffiliation();

	void TryRegenerateAIGrid();

	void UpdateRelevantAIGridPointsForAttackingPawn(APawn* InInquiringPawn);

	void TryUpdateRelevantAIGridPointsForAttackingPawns();

	void OnAIGridRegenerationTrace(const FTraceHandle& Handle, FTraceDatum& InTraceDatum);

	void OnPathCheckForRelevantAIGridPointsForPawn(int32 InUniqueQueryID, ENavigationQueryResult::Type InNavigationQueryResult, FNavPathSharedPtr InNavPathSharedPtr);

	// @return thue, if changed
	bool TryChangeActiveTacticForAttackingTeam(FAttackingTeam& InAttackingTeam);

	void RecomposeGroupsForNextTacticAction(FAttackingTeam& InAttackingTeam);

	void TryGenerateTacticTasks(FAttackingTeam& InAttackingTeam);

	void TryGenerateTacticTasksForAllAttackingTeams();

	TArray<FAttackingTeam> AttackingTeamArray;

	TArray<FAIGridPoint*> AllAIGridPointArray;

	TArray<EBattlefieldZoneType> AIGridPointBattlefieldZoneTypeArray;

	TArray<APawn*> HavingUpdatedRelevantAIGridPointsPawnArray;

	TArray<AIDTacticMeta*> TacticMetaArray;

	UPROPERTY()
	float RelevantAIGridPointsForPawnsUpdateCooldown = 0;

	UPROPERTY()
	float LastAttackingGrowpUpdate = FMath::RandRange(0.f, 10.f);

	UPROPERTY()
	float LastUpdateRelevantAIGridPointsForPawnTime = FMath::RandRange(0.f, 10.f);

	UPROPERTY()
	float LastClearingDestroyedAttackingPawnTime = FMath::RandRange(0.f, 10.f);

	UPROPERTY()
	float LastCoverPointsUpdate = FMath::RandRange(0.f, 10.f);

	UPROPERTY()
	FVector NewGridCenter = FVector::ZeroVector;

	UPROPERTY()
	FVector OldGridCenter = FVector::ZeroVector;

	UPROPERTY()
	float LastAIGridRegenerationTime = FMath::RandRange(0.f, 10.f);

	UPROPERTY()
	float LastBattlefieldZonesUpdateTime = 0.0f;

	UPROPERTY()
	FIDCrowdManagerConfig MainParams;

//~ Start For AIGrid regeneration only
	FTraceDelegate TraceDelegate;

	int32 CurrTracesRow = 0;
//~ End For AIGrid regeneration only

	FNavPathQueryDelegate NavPathQueryDelegate;
};
