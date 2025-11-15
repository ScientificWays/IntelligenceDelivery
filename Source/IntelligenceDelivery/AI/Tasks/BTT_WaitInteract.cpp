// Scientific Ways

#include "AI/Tasks/BTT_WaitInteract.h"

#include "Framework/Types_Delegates.h"

#include "Interfaces/InteractInterface.h"

UBTT_WaitInteract::UBTT_WaitInteract()
{
	NodeName = TEXT("Wait interact");
	INIT_TASK_NODE_NOTIFY_FLAGS();
	bCreateNodeInstance = true;

	bWaitStartOrFinish = false;
	bCheckStateOnExecute = true;

	TargetKey.AllowNoneAsValue(false);
	TargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, TargetKey), AActor::StaticClass());
	TargetKey.SelectedKeyName = FBlackboard::KeySelf;
}

//~ Begin Task
FString UBTT_WaitInteract::GetStaticDescription() const // UBTNode
{
	FString TargetDescription = TargetKey.IsSet() ? TargetKey.SelectedKeyName.ToString() : TEXT("(invalid)");
	FString InteractDescription = bWaitStartOrFinish ? TEXT("finish") : TEXT("start");
	FString TimeDescription = (RandomDeviation.IsBoundOrNonZero()
		? FString::Printf(TEXT("Time limit: %s+-%s"), *WaitTime.ToString(), *RandomDeviation.ToString())
		: FString::Printf(TEXT("Time limit: %s"), *WaitTime.ToString()));
	return FString::Printf(TEXT("Wait %s's interact %s\n%s"), *TargetDescription, *InteractDescription, *TimeDescription);
}

void UBTT_WaitInteract::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = GetBlackboardAsset())
	{
		TargetKey.ResolveSelectedKey(*BlackboardData);
	}
}

void UBTT_WaitInteract::OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree) // UBTNode
{
	Super::OnInstanceCreated(InOwnerTree);
	OwnerTree = &InOwnerTree;
}

EBTNodeResult::Type UBTT_WaitInteract::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTaskNode
{
	if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
	{
		if (TScriptInterface<IInteractInterface> InteractInterface = BlackboardComponent->GetValueAsObject(TargetKey.SelectedKeyName))
		{
			if (bCheckStateOnExecute)
			{
				if (bWaitStartOrFinish == !InteractInterface->IsInInteract())
				{
					return EBTNodeResult::Succeeded;
				}
			}
			InteractDelegatePtr = const_cast<FDefaultEventSignature*>(bWaitStartOrFinish
				? InteractInterface->GetOnInteractFinishDelegatePtr()
				: InteractInterface->GetOnInteractStartDelegatePtr());

			if (InteractDelegatePtr)
			{
				(*InteractDelegatePtr).AddDynamic(this, &UBTT_WaitInteract::OnInteractEventCallback);
				return Super::ExecuteTask(InOwnerTree, InNodeMemory); // Setup wait time
			}
		}
	}
	return EBTNodeResult::Failed;
}

void UBTT_WaitInteract::TickTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) // UBTTaskNode
{
	// Using the SetNextTickTime in ExecuteTask we are certain we are only getting ticked when the wait is finished
	ensure(GetSpecialNodeMemory<FBTTaskMemory>(InNodeMemory)->NextTickRemainingTime <= 0.f);

	// Fail execution (time out)
	FinishLatentTask(InOwnerTree, EBTNodeResult::Failed);
}

void UBTT_WaitInteract::OnTaskFinished(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, EBTNodeResult::Type InTaskResult) // UBTTaskNode
{
	if (InteractDelegatePtr)
	{
		(*InteractDelegatePtr).RemoveDynamic(this, &UBTT_WaitInteract::OnInteractEventCallback);
		InteractDelegatePtr = nullptr;
	}
	Super::OnTaskFinished(InOwnerTree, InNodeMemory, InTaskResult);
}

void UBTT_WaitInteract::OnInteractEventCallback()
{
	if (OwnerTree)
	{
		FinishLatentTask(*OwnerTree, EBTNodeResult::Succeeded);
	}
}
//~ End Task
