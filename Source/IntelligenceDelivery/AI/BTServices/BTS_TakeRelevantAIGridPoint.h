// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_TakeRelevantAIGridPoint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_TakeRelevantAIGridPoint : public UBTService
{
	GENERATED_BODY()

	UBTS_TakeRelevantAIGridPoint();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	bool bCovered = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool bDrawDebug = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector OutAIGridPointKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector LastSeenEnemyActorKey;
};
