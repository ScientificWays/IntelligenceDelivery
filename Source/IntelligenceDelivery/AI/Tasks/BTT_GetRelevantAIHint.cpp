// Scientific Ways

#include "AI/Tasks/BTT_GetRelevantAIHint.h"

#include "Framework/Analyst.h"

#include "Mapping/AIHint.h"

UBTT_GetRelevantAIHint::UBTT_GetRelevantAIHint()
{
	NodeName = TEXT("Get relevant AI hint");

	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey), AActor::StaticClass());

	HintTag = NAME_None;
}

//~ Begin Task
FString UBTT_GetRelevantAIHint::GetStaticDescription() const // UBTNode
{
	FString ActionDescription = Super::GetStaticDescription();
	FString TagDescription = TEXT("None");
	FString KeyDescription = TEXT("invalid Key");

	if (!HintTag.IsNone())
	{
		TagDescription = HintTag.ToString();
	}
	if (BlackboardKey.IsSet())
	{
		KeyDescription = BlackboardKey.SelectedKeyName.ToString();
	}
	return FString::Printf(TEXT("%s: with tag \"%s\"\nAssign to Key: %s"), *ActionDescription, *TagDescription, *KeyDescription);
}

EBTNodeResult::Type UBTT_GetRelevantAIHint::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTask
{
	return Common_Execute(this, InOwnerTree, InNodeMemory, HintTag, BlackboardKey);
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
