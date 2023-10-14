// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"

#include "BTT_GetAnalystFollowTarget.generated.h"

/**
 *	Ask Analyst for relevant hint actor in current world.
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_GetAnalystFollowTarget : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:

	UBTT_GetAnalystFollowTarget();

//~ Begin Task
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTTask
public:
	static EBTNodeResult::Type Common_Execute(UBTNode& InTargetNode, UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const FName& InQueryType, const FBlackboardKeySelector& InOutHintKey);
//~ End Task

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	FName QueryType;
//~ End Settings
};
