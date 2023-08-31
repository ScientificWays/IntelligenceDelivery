// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTT_PressSprintByCondition.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_PressSprintByCondition : public UBTTaskNode
{
	GENERATED_BODY()
	
public:

	UBTT_PressSprintByCondition();

protected:

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) override;

	UPROPERTY(EditAnywhere, Category = "Conditions")
	float IfDistanceToTargetMoreThan = 1000.f;

	UPROPERTY(EditAnywhere, Category = "Keys")
	FBlackboardKeySelector TargetActorKey;

	UPROPERTY(EditAnywhere, Category = "Keys")
	FBlackboardKeySelector TargetLocationKey;
};
