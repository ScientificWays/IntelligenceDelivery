// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTT_TakeAIGridPoint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_TakeAIGridPoint : public UBTTaskNode
{
	GENERATED_BODY()
	
public:

	UBTT_TakeAIGridPoint();

protected:

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
