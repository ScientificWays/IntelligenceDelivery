// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_TakeNearestOpenedAIGridPoint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_TakeNearestOpenedAIGridPoint : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_TakeNearestOpenedAIGridPoint();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY()
	class UIDCrowdManager* IDCrowdManager;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InPointKey;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InContextPawnKey;

	//UPROPERTY(Category = "Input keys", EditAnywhere)
	//FBlackboardKeySelector InContextLocationKey;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutAIGridPointLocationKey;

	UPROPERTY(Category = "Debug", EditAnywhere)
	bool bDrawDebug = false;
};
