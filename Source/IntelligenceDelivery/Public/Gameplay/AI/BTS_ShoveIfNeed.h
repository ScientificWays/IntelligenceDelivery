// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_ShoveIfNeed.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_ShoveIfNeed : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_ShoveIfNeed();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector TargetActorKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	float IfDistanceLessThan = 300.0f;
};
