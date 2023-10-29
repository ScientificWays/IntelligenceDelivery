// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"

#include "BTT_UpdateOwnerHintOccupation.generated.h"

/**
 *
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_UpdateOwnerHintOccupation : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:

	UBTT_UpdateOwnerHintOccupation();

//~ Begin Task
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTTask
public:
	static EBTNodeResult::Type Common_Execute(UBTNode& InTargetNode, UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const FBlackboardKeySelector& InHintKey, const bool bInUpdateAsOccupied);
//~ End Task

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bUpdateAsOccupied;
//~ End Settings
};
