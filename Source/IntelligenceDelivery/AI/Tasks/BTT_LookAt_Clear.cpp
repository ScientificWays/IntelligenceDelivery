// Scientific Ways

#include "AI/Tasks/BTT_LookAt_Clear.h"

#include "AI/Types_AI.h"
#include "AI/IDAIController.h"

UBTT_LookAt_Clear::UBTT_LookAt_Clear()
{
	NodeName = "Clear look at";

	FocusPriorityToClear = EIDAIFocusPriority::Gameplay3;
	bClearAllFocuses = false;
}

//~ Begin Task
FString UBTT_LookAt_Clear::GetStaticDescription() const // UBTNode
{
	static const UEnum* FocusPriorityEnum = StaticEnum<EIDAIFocusPriority>();
	FString FocusPriorityName = FocusPriorityEnum->GetNameStringByIndex(static_cast<int32>(FocusPriorityToClear));
	return bClearAllFocuses ? TEXT("Clear all focuses") : FString::Printf(TEXT("Clear %s focus"), *FocusPriorityName);
}

EBTNodeResult::Type UBTT_LookAt_Clear::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTaskNode
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (bClearAllFocuses)
		{
			OwnerController->ClearAllFocuses();
		}
		else
		{
			OwnerController->ClearFocus(static_cast<EBTNodeResult::Type>(FocusPriorityToClear));
		}
		return EBTNodeResult::Succeeded;
	}
	return EBTNodeResult::Failed;
}
//~ End Task
