// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_CheckThreat.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_CheckThreat : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_CheckThreat();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector bHasThreatKey;

};
