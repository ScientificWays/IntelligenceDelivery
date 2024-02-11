// Scientific Ways

#include "AI/Tasks/BTT_GetAnalystFollowTarget.h"

#include "AI/Types_AI.h"
#include "AI/IDAIController.h"

#include "Framework/Analyst.h"

UBTT_GetAnalystFollowTarget::UBTT_GetAnalystFollowTarget()
{
	NodeName = TEXT("Get Analyst Follow Target");

	BlackboardKey.AllowNoneAsValue(false);
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey), AActor::StaticClass());
	BlackboardKey.SelectedKeyName = FIDBlackboard::KeyFollowActor;

	QueryType = NAME_None;
}

//~ Begin Task
FString UBTT_GetAnalystFollowTarget::GetStaticDescription() const // UBTNode
{
	FString TagDescription = QueryType.ToString();
	FString KeyDescription = BlackboardKey.IsSet() ? BlackboardKey.SelectedKeyName.ToString() : TEXT("(invalid)");;
	return FString::Printf(TEXT("Tag: \"%s\"\nAssign to: %s"), *TagDescription, *KeyDescription);
}

EBTNodeResult::Type UBTT_GetAnalystFollowTarget::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTask
{
	return Common_Execute(*this, InOwnerTree, InNodeMemory, QueryType, BlackboardKey);
}

EBTNodeResult::Type UBTT_GetAnalystFollowTarget::Common_Execute(UBTNode& InTargetNode, UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const FName& InQueryType, const FBlackboardKeySelector& InOutHintKey)
{
	check(InOwnerTree.GetAIOwner() && InOwnerTree.GetBlackboardComponent());
	
	if (AAnalyst* Analyst = AAnalyst::GetAnalyst(&InTargetNode))
	{
		if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
		{
			if (AActor* FollowTarget = Analyst->BP_GetFollowTargetFor(OwnerController, InQueryType))
			{
				InOwnerTree.GetBlackboardComponent()->SetValueAsObject(InOutHintKey.SelectedKeyName, FollowTarget);
				return EBTNodeResult::Succeeded;
			}
		}
	}
	return EBTNodeResult::Failed;
}
//~ End Task
