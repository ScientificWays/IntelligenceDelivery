// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Analyst.h"

#include "AI/IDCrowdManager.h"

#include "IDTacticMeta.generated.h"

struct FTacticActionComplex;

// 
UCLASS(DisplayName = "ID Tactic Meta", BlueprintType, Blueprintable)
class INTELLIGENCEDELIVERY_API AIDTacticMeta : public AInfo
{
	GENERATED_BODY()

	AIDTacticMeta();

public:

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	bool IsAllowedUserTeam(FName InTeamName);

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	bool IsTacticGoalAchieved(const FName InTeamName, const int32 InTacticActionComplexIndex = 0);

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	float GetTacticRelevancePercentage(const FName InTeamName, const int32 InTacticActionComplexIndex = 0);

	// IMPORTANT(!):  Pawns with forced tactic need to be ignored, because they need to be composed by their forced tactic
	// Doesnt guarantee elements order preservatiion of OutGroupedCrowdPawnArray
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	TArray<FGroupedCrowdPawn> GetCrowdPawnGroupsComposition(FName InTeamName, const int32 InTacticActionComplexIndex, UPARAM(ref) TArray<FGroupedCrowdPawn>& OutTeamedCrowdPawnGroupCompositionArray);

	const TArray<FTacticActionComplex*>& GetTacticActionComplexArray() { return TacticActionComplexArray; }

	const FTacticActionComplex* GetTacticActionComplex(const int32 InTacticActionComplexIndex);

	int32 GetTacticActionComplexesNum() { return TacticActionComplexArray.Num(); }

protected:

	UPROPERTY(Category = "Tactic", EditDefaultsOnly, BlueprintReadOnly)
	UDataTable* TacticActionsDataTable;

	UPROPERTY(Category = "Relevance", EditDefaultsOnly, BlueprintReadOnly)
	class UCurveFloat* RelevanceCurve;

	TArray<FTacticActionComplex*> TacticActionComplexArray;

	UPROPERTY(Category = "Tactic user", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FName> AllowedTacticUserTeamNameArray;

	UPROPERTY(BlueprintReadOnly)
	class UIDCrowdManager* CrowdManager;
};
