// Scientific Ways

#include "AI/Tasks/BTT_GetAnalystInteractTarget.h"

#include "AI/Types_AI.h"
#include "AI/IDAIController.h"

#include "Framework/Analyst.h"

UBTT_GetAnalystInteractTarget::UBTT_GetAnalystInteractTarget()
{
	NodeName = TEXT("Get Analyst Interact Target");

	BlackboardKey.AllowNoneAsValue(false);
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey), AActor::StaticClass());
	BlackboardKey.SelectedKeyName = FIDBlackboard::KeyFollowActor;

	QueryType = NAME_None;
}

//~ Begin Task
FString UBTT_GetAnalystInteractTarget::GetStaticDescription() const // UBTNode
{
	FString TagDescription = QueryType.ToString();
	FString KeyDescription = BlackboardKey.IsSet() ? BlackboardKey.SelectedKeyName.ToString() : TEXT("(invalid)");
	return FString::Printf(TEXT("Tag: \"%s\"\nAssign to: %s"), *TagDescription, *KeyDescription);
}

EBTNodeResult::Type UBTT_GetAnalystInteractTarget::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTask
{
	return Common_Execute(*this, InOwnerTree, InNodeMemory, QueryType, BlackboardKey);
}

EBTNodeResult::Type UBTT_GetAnalystInteractTarget::Common_Execute(UBTNode& InTargetNode, UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const FName& InQueryType, const FBlackboardKeySelector& InOutHintKey)
{
	check(InOwnerTree.GetAIOwner() && InOwnerTree.GetBlackboardComponent());

	if (AAnalyst* Analyst = AAnalyst::GetAnalyst(&InTargetNode))
	{
		if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
		{
			if (AActor* InteractTarget = Analyst->BP_GetInteractTargetFor(OwnerController, InQueryType))
			{
				InOwnerTree.GetBlackboardComponent()->SetValueAsObject(InOutHintKey.SelectedKeyName, InteractTarget);
				return EBTNodeResult::Succeeded;
			}
			else
			{
				InOwnerTree.GetBlackboardComponent()->ClearValue(InOutHintKey.GetSelectedKeyID());
			}
		}
	}
	return EBTNodeResult::Failed;
}
//~ End Task
