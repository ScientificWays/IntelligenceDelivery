// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"

#include "BTS_GetRelevantPerceivedEnemyLastLocation.generated.h"

/** Getting relevant (nearest and newest) last seen enemy location by any teammate or owner itself
 *
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetRelevantPerceivedEnemyLastLocation : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_GetRelevantPerceivedEnemyLastLocation();

protected:

	UPROPERTY()
	class UIDCrowdManager* IDCrowdManager;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bEyeLocation = true;

	//UPROPERTY(Category = "Settings", EditAnywhere)
	//float RelevantLastSeenEnemyLocationAge = MAX_FLT;

	UPROPERTY(Category = "Settings", EditAnywhere)
	TArray<FGameplayTag> IgnoreActorsWithTags;

	UPROPERTY(Category = "Settings", EditAnywhere)
	FName PriorityTeamName = FDefaultTeamNames::Agents;

	UPROPERTY(Category = "Settings", EditAnywhere)
	float NotPriorityTeamsCheckedRadius = 10e15;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutRelevantEnemyLocationKey; // FVector

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutRelevantEnemyLocationAgeKey; // float

	virtual void OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree) override; // UBTNode
	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTNode
};
