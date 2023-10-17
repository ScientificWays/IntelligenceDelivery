// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_TakeRelevantDefenceHint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_TakeRelevantDefenceHint : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_TakeRelevantDefenceHint();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY(EditAnywhere, Category = "Output keys")
	FBlackboardKeySelector OutRelevantDefenceHintKey;

	UPROPERTY(EditAnywhere, Category = "Output keys")
	FBlackboardKeySelector OutDefenceDesiredRadiusKey;

	UPROPERTY(EditAnywhere, Category = "Output keys")
	FBlackboardKeySelector OutDefenceRequiredRadiusKey;

	UPROPERTY(EditAnywhere, Category = "Output keys")
	FBlackboardKeySelector OutDefenseTargetDirectionFocalPointKey;
};
