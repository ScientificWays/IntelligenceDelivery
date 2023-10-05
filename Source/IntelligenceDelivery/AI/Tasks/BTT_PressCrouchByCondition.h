// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTT_PressCrouchByCondition.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_PressCrouchByCondition : public UBTTaskNode
{
	GENERATED_BODY()

public:

	UBTT_PressCrouchByCondition();

protected:

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override;

	UPROPERTY(Category = "Conditions", EditAnywhere)
	bool bCrouchIfBlackboardKeyIsSet = true;

	//UPROPERTY(Category = "Settings", EditAnywhere)
	//bool bInverseCondition = false;

	UPROPERTY(Category = "Keys", EditAnywhere)
	FBlackboardKeySelector InBlackboardKey;
};
