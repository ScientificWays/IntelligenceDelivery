// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTT_PlaceBuilding.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_PlaceBuilding : public UBTTaskNode
{
	GENERATED_BODY()
	
public:

	UBTT_PlaceBuilding();

protected:

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

};
