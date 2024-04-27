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

	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY()
	class UIDCrowdManager* IDCrowdManager;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	bool bCoveredFor = true;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutAIGridPointKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool bDrawDebug = false;
};
