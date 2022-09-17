// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"
#include "Navigation/CrowdManager.h"
#include "Templates/SharedPointer.h"
#include "IDCrowdManager.generated.h"

struct FAIGridPoint;
struct FPathFindingQuery;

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

	UPROPERTY(Category = "Attacking Group", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float TryClearAttackingGroupDeltaTime = 1.f;

	UPROPERTY(Category = "Attacking Group", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float OldPawnForgettingDeltaTime = 10.f;

	UPROPERTY(Category = "Attacking Group", DisplayName = "Relevant AIGrid Points For Pawns Update Delta Time", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float RelevantAIGridPointsForPawnsUpdateDeltaTime = 1.f;

	UPROPERTY(DisplayName = "AIGrid Params", EditDefaultsOnly, BlueprintReadOnly)
	FAIGridParams AIGridParams;
};

USTRUCT()
struct FAttackingGroup
{
	GENERATED_BODY()

	FAttackingGroup();

	UPROPERTY()
	TArray<APawn*> AttackingPawnArray;

	UPROPERTY()
	FName TeamName;

	UPROPERTY()
	TArray<float> PawnUpdateTimeArray;

	TArray<FAIGridPoint*> RelevantToPawnCoveredAIGridPointArray;

	TArray<FAIGridPoint*> RelevantToPawnUncoveredAIGridPointArray;

	UPROPERTY()
	FIDCrowdManagerConfig IDCrowdManagerConfig;

	UPROPERTY()
	TArray<bool> IsCoveredGridPointForGroupArray;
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

/** To manage covered and uncovered points for each AI pawn in game and that pawns itself, which actually in battle */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDCrowdManager : public UCrowdManager
{
	GENERATED_BODY()

public:

	UIDCrowdManager();

	const FAttackingGroup* TryAddAttackingPawn(APawn* InPawn);

	const FAttackingGroup* GetAttackingGroup(APawn* InPawn);

	const FAIGridPoint* TakeRelevantAIGridPointForPawn(APawn* InInquiringPawn, bool bCovered);

	const TArray<FAIGridPoint*>& GetAllGridPointArray() { return AllAIGridPointArray; }

	const TArray<FAttackingGroup>& GetAllAttackingGroupArray() { return AttackingGroupArray; }

protected:

	virtual void Tick(float InDeltaTime) override;

	int32 GetAIGridPointIndex(FAIGridPoint* InAIGridPoint);

	int32 GetAttackingPawnIndex(APawn* InAttackingPawn, FAttackingGroup* InAttackingGroup = nullptr);

	void AddAttackingPlayerPawn(APawn* InPlayerPawn);

	FAttackingGroup* GetEditableAttackingGroup(APawn* InPawn);

	// @return True, if cleared
	bool RemoveAttackingGroupIfNeed();

	void RemoveAttackingPawn(FAttackingGroup& InAttackingGroup, int32 InPawnIndex);

	// @param InAttackingGroup - optional
	// @return True, if cleared
	bool RemoveAttackingPawnIfNeed(APawn* InPawn, FAttackingGroup* InAttackingGroup = nullptr);

	FVector GetMeetingCenter();

	FVector GetAliquotGridLocation();

	void UpdateCoverageOfGridPointsFor(FAttackingGroup& InFAttackingGroup);

	void TryClearAttackingGroups();

	// Updates all cover points from all attacking pawns
	void TryUpdateCoverageOfAllGridPoints();

	void TryRegenerateAIGrid();

	void UpdateRelevantAIGridPointsForAttackingPawn(APawn* InInquiringPawn);

	void TryUpdateRelevantAIGridPointsForAttackingPawns();

	void OnAIGridRegenerationTrace(const FTraceHandle& Handle, FTraceDatum& InTraceDatum);

	void OnPathCheckForRelevantAIGridPointsForPawn(uint32 InUniqueQueryID, ENavigationQueryResult::Type InNavigationQueryResult, FNavPathSharedPtr InNavPathSharedPtr);

	TArray<FAttackingGroup> AttackingGroupArray;

	TArray<FAIGridPoint*> AllAIGridPointArray;

	TArray<APawn*> HavingUpdatedRelevantAIGridPointsPawnArray;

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
	FIDCrowdManagerConfig MainParams;

//~ Start For AIGrid regeneration only
	FTraceDelegate TraceDelegate;

	int32 CurrTracesRow = 0;
//~ End For AIGrid regeneration only

	FNavPathQueryDelegate NavPathQueryDelegate;
};
