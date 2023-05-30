// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"

#include "BTS_GetRelevantFocalPoint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetRelevantFocalPoint : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_GetRelevantFocalPoint();

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector bUsePriorityFocalLocationKey;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InPriorityFocalLocationKey;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutFocalPointKey;

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override;
};
