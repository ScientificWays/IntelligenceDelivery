// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"

#include "BTS_GetRelevantEnemy.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetRelevantEnemy : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_GetRelevantEnemy();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY(Category = "Settings", EditAnywhere)
	TArray<FGameplayTag> IgnoreActorsWithTags;

	UPROPERTY(Category = "Settings", EditAnywhere)
	FName PriorityTeamName = FDefaultTeamNames::Agents;

	UPROPERTY(Category = "Settings", EditAnywhere)
	float NotPriorityTeamsCheckedRadius = 10e15;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutRelevantEnemyActorKey;
};
