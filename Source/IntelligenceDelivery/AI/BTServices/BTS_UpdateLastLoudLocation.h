// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_UpdateLastLoudLocation.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_UpdateLastLoudLocation : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_UpdateLastLoudLocation();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector LastLoudLocationKey;
};
