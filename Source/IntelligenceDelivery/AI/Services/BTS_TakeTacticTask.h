// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_TakeTacticTask.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_TakeTacticTask : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_TakeTacticTask();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY()
	class UIDCrowdManager* IDCrowdManager;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutSuppressiveFireKey; // bool

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutDesiredRadiusKey; // float

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutRequiredRadiusKey; // float

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutTargetCenterLocationKey; // FVector
};
