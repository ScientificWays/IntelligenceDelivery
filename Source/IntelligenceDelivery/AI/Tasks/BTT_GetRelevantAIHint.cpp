// Scientific Ways

#include "AI/Tasks/BTT_GetRelevantAIHint.h"

#include "Framework/Analyst.h"

#include "Mapping/AIHint.h"

UBTT_GetRelevantAIHint::UBTT_GetRelevantAIHint()
{
	NodeName = TEXT("Get Relevant AI Hint");

	OutHintKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutHintKey), AActor::StaticClass());

	HintTag = NAME_None;
}

//~ Begin Task
EBTNodeResult::Type UBTT_GetRelevantAIHint::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTask
{
	return Common_Execute(this, InOwnerTree, InNodeMemory, HintTag, OutHintKey);
}

EBTNodeResult::Type UBTT_GetRelevantAIHint::Common_Execute(UBTNode* InTargetNode, UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const FName& InHintTag, const FBlackboardKeySelector& InOutHintKey)
{
	check(InTargetNode);

	AAIController* OwnerController = InOwnerTree.GetAIOwner();
	UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent();
	AAnalyst* Analyst = AAnalyst::GetAnalyst(InTargetNode);

	if (OwnerController && BlackboardComponent && Analyst)
	{
		if (AAIHint* AIHint = Analyst->K2_GetRelevantAIHintFor(OwnerController, InHintTag))
		{
			BlackboardComponent->SetValueAsObject(InOutHintKey.SelectedKeyName, AIHint);
			return EBTNodeResult::Succeeded;
		}
	}
	return EBTNodeResult::Failed;
}
//~ End Task
