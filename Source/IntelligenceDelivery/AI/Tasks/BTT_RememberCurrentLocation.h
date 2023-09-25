// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTT_RememberCurrentLocation.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_RememberCurrentLocation : public UBTTaskNode
{
	GENERATED_BODY()

public:

	UBTT_RememberCurrentLocation();

protected:

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) override;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutLocationKey;
};
