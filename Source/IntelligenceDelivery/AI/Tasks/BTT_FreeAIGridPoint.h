// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTT_FreeAIGridPoint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_FreeAIGridPoint : public UBTTaskNode
{
	GENERATED_BODY()
	
public:

	UBTT_FreeAIGridPoint();

protected:

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	UPROPERTY()
	class UIDCrowdManager* IDCrowdManager;
};
