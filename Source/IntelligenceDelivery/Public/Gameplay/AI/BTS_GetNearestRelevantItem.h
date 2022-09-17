// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_GetNearestRelevantItem.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetNearestRelevantItem : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_GetNearestRelevantItem();

protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings", meta = (ClampMin = "0.0", ClampMax = "5000.0", UIMin = "0.0", UIMax = "5000.0"))
	float SearchRadius = 2000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector OutItemActorKey;

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
