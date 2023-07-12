// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_GetNearestOpenedAIGridPoint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetNearestOpenedAIGridPoint : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_GetNearestOpenedAIGridPoint();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InPointKey;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InContextActorKey;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InContextLocationKey;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutAIGridPointLocationKey;

	UPROPERTY(Category = "Debug", EditAnywhere)
	bool bDrawDebug = false;
};
