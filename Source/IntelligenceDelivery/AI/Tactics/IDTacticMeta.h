// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Analyst.h"

#include "AI/IDCrowdManager.h"

#include "IDTacticMeta.generated.h"

struct FTacticStep;

// 
UCLASS(DisplayName = "ID Tactic Meta", BlueprintType, Blueprintable)
class INTELLIGENCEDELIVERY_API AIDTacticMeta : public AInfo
{
	GENERATED_BODY()

	AIDTacticMeta();

public:

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	bool IsAllowedFollowerTeam(FName InTeamName);

	//UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	//bool IsCurrentlyAllowedForTeam(const FName InTeamName) const;

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	bool IsCurrentlyAllowedForPawn(const APawn* InPawn) const;

	//UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	//bool IsTacticGoalAchievedForTeam(const FName InTeamName/*, const int32 InTacticStepIndex = 0*/);

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	bool IsTacticGoalAchievedForPawn(const APawn* InPawn/*, const int32 InTacticStepIndex = 0*/);

	//UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	//float GetTacticRelevanceForTeam(const FName InTeamName/*, const int32 InTacticStepIndex = 0*/);

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	float GetTacticRelevanceForPawn(const APawn* InPawn) const;

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	int32 GetMinFollowerPawnsNum();

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	int32 GetMaxFollowerPawnsNum();

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	FName GetRelevantEnemyTeamName(FName InQuerierTeamName/*, AIDTacticMeta* InQuerierTacticMeta = nullptr, int32 InQuerierGroupIndex = -1*/);

	// Doesnt guarantee elements order preservatiion of OutGroupedCrowdPawnArray
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	TArray<FGroupedCrowdPawn> GetCrowdPawnGroupsComposition(UPARAM(ref) TArray<FGroupedCrowdPawn>& OutOneTacticCrowdPawnGroupCompositionArray, const int32 InTacticStepIndex/*, const FName InTeamName*/) const;

	const TArray<FTacticStep*>& GetTacticStepArray() { return TacticStepArray; }

	const FTacticStep* GetTacticStep(const int32 InTacticStepIndex);

	const FGroupTacticAction* GetGroupTacticAction(const int32 InTacticStepIndex, const int32 InGroupIndex);

	int32 GetTacticStepsNum() { return TacticStepArray.Num(); }

protected:

	UPROPERTY(Category = "Tactic", EditDefaultsOnly, BlueprintReadOnly)
	UDataTable* TacticStepsDataTable;

	UPROPERTY(Category = "Relevance", EditDefaultsOnly, BlueprintReadOnly)
	TArray<class UCurveFloat*> RelevanceCurveArray;

	UPROPERTY(Category = "Tactic follower", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FName> AllowedTacticFollowerTeamNameArray;

	//UPROPERTY(Category = "Tactic follower", EditDefaultsOnly, BlueprintReadOnly)
	//int32 MinFollowerPawnsNum;

	//UPROPERTY(Category = "Tactic target", EditDefaultsOnly, BlueprintReadOnly)
	//FName PriorityEnemyTeamName;

	TArray<FTacticStep*> TacticStepArray;

	UPROPERTY(BlueprintReadOnly)
	class UIDCrowdManager* CrowdManager;

	UPROPERTY(BlueprintReadOnly)
	class AAnalyst* Analyst;
};
