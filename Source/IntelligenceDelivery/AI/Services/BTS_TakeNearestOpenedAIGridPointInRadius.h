// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_TakeNearestOpenedAIGridPointInRadius.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_TakeNearestOpenedAIGridPointInRadius : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_TakeNearestOpenedAIGridPointInRadius();

protected:

	void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY()
	class UIDCrowdManager* IDCrowdManager;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bUseRadiusFromKey = false;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!bUseRadiusFromKey"));
	float Radius = MAX_FLT;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InPointKey;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InContextPawnKey;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InCenterLocationKey;

	UPROPERTY(Category = "Input keys", EditAnywhere, meta = (EditCondition = "bUseRadiusFromKey"))
	FBlackboardKeySelector InRadiusKey;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutAIGridPointLocationKey;

	UPROPERTY(Category = "Debug", EditAnywhere)
	bool bDrawDebug = false;
};
