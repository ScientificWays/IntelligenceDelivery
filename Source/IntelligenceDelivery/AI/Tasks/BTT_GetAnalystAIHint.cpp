// Scientific Ways

#include "AI/Tasks/BTT_GetAnalystAIHint.h"

#include "AI/Types_AI.h"
#include "AI/IDAIController.h"

#include "Framework/Analyst.h"

#include "Mapping/AIHint.h"

UBTT_GetAnalystAIHint::UBTT_GetAnalystAIHint()
{
	NodeName = TEXT("Get relevant AI Hint");

	BlackboardKey.AllowNoneAsValue(false);
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey), AActor::StaticClass());
	BlackboardKey.SelectedKeyName = FIDBlackboard::KeyHintActor;

	HintTag = NAME_None;
}

//~ Begin Task
FString UBTT_GetAnalystAIHint::GetStaticDescription() const // UBTNode
{
	FString TagDescription = HintTag.ToString();
	FString KeyDescription = BlackboardKey.IsSet() ? BlackboardKey.SelectedKeyName.ToString() : TEXT("(invalid)");
	return FString::Printf(TEXT("Tag: \"%s\"\nAssign to: %s"), *TagDescription, *KeyDescription);
}

EBTNodeResult::Type UBTT_GetAnalystAIHint::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTask
{
	return Common_Execute(*this, InOwnerTree, InNodeMemory, HintTag, BlackboardKey);
}

EBTNodeResult::Type UBTT_GetAnalystAIHint::Common_Execute(UBTNode& InTargetNode, UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const FName& InHintTag, const FBlackboardKeySelector& InOutHintKey)
{
	check(InOwnerTree.GetAIOwner() && InOwnerTree.GetBlackboardComponent());

	if (AAnalyst* Analyst = AAnalyst::GetAnalyst(&InTargetNode))
	{
		if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
		{
			if (AAIHint* AIHint = Analyst->BP_GetAIHintFor(OwnerController, InHintTag))
			{
				InOwnerTree.GetBlackboardComponent()->SetValueAsObject(InOutHintKey.SelectedKeyName, AIHint);
				return EBTNodeResult::Succeeded;
			}
		}
	}
	return EBTNodeResult::Failed;
}
//~ End Task
