// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "BTS_FindRelevantEnemy.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_FindRelevantEnemy : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_FindRelevantEnemy();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector NearestEnemyActorKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings", meta = (ClampMin = "0.0", ClampMax = "5000.0", UIMin = "0.0", UIMax = "5000.0"))
	float ForgetTimer = 30.f;

	UPROPERTY()
	float CurrForgetTimer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector ForgettableLastSeenEnemyActorKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector LastSeenEnemyActorKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector LastSeenEnemyActorLocationKey;

	UPROPERTY(EditAnywhere, Category = "Settings")
	TArray<FGameplayTag> IgnoreActorsWithTags;

	UPROPERTY(EditAnywhere, Category = "Settings")
	FName PriorityTeamName = FDefaultTeams::Agent;

	UPROPERTY(EditAnywhere, Category = "Settings")
	float NotPriorityTeamsCheckedRadius = 10e15;

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override;
};
