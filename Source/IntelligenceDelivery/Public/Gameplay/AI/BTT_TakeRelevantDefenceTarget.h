// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_TakeRelevantDefenceTarget.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_TakeRelevantDefenceTarget : public UBTTaskNode
{
	GENERATED_BODY()

public:

	UBTT_TakeRelevantDefenceTarget();

protected:

	UPROPERTY(EditAnywhere, Category = "Keys")
	FBlackboardKeySelector OutRelevantDefenceHintKey;

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
