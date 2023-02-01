// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDTacticMeta.generated.h"

// 
UCLASS(/*Abstract, */BlueprintType, Blueprintable)
class INTELLIGENCEDELIVERY_API AIDTacticMeta : public AInfo
{
	GENERATED_BODY()

	AIDTacticMeta();

public:

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	bool IsTacticGoalAchieved(const FName InTeamName);

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	bool IsTacticRelevant(const FName InTeamName);

	const TArray<struct FTacticActionComplex*>& GetTacticActionComplexArray() {	return TacticActionComplexArray; }

protected:

	UPROPERTY(Category = "Tactic", EditDefaultsOnly, BlueprintReadOnly)
	UDataTable* TacticActionsDataTable;

	TArray<struct FTacticActionComplex*> TacticActionComplexArray;

	UPROPERTY(Category = "Owner", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FName> AcceptableTacticOwnerTeamNameArray;

	UPROPERTY(BlueprintReadWrite)
	class UIDCrowdManager* CrowdManager;
};
