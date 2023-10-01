// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTT_GetRelevantAIHint.generated.h"

/**
 *	Ask Analyst for relevant hint actor in current world
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_GetRelevantAIHint : public UBTTaskNode
{
	GENERATED_BODY()

public:

	UBTT_GetRelevantAIHint();

//~ Begin Task
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTTask
public:
	static EBTNodeResult::Type Common_Execute(UBTNode* InTargetNode, UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const FName& InHintTag, const FBlackboardKeySelector& InOutHintKey);
//~ End Task

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	FName HintTag;
//~ End Settings
	
//~ Begin Output
protected:

	UPROPERTY(Category = "Output", EditAnywhere)
	FBlackboardKeySelector OutHintKey;
//~ End Output
};
