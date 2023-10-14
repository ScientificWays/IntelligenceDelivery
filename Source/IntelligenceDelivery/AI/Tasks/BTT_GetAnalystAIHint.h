// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"

#include "BTT_GetAnalystAIHint.generated.h"

/**
 *	Ask Analyst for relevant hint actor in current world.
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_GetAnalystAIHint : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:

	UBTT_GetAnalystAIHint();

//~ Begin Task
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTTask
public:
	static EBTNodeResult::Type Common_Execute(UBTNode& InTargetNode, UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const FName& InHintTag, const FBlackboardKeySelector& InOutHintKey);
//~ End Task

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	FName HintTag;
//~ End Settings
};
