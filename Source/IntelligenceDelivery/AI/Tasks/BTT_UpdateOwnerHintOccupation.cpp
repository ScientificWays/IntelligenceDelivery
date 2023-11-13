// Scientific Ways

#include "AI/Tasks/BTT_UpdateOwnerHintOccupation.h"

#include "AI/Types_AI.h"
#include "AI/IDAIController.h"

#include "Mapping/AIHint.h"

UBTT_UpdateOwnerHintOccupation::UBTT_UpdateOwnerHintOccupation()
{
	NodeName = TEXT("Update owner hint occupation");

	BlackboardKey.AllowNoneAsValue(false);
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey), AAIHint::StaticClass());
	BlackboardKey.SelectedKeyName = FIDBlackboard::KeyHintActor;

	bUpdateAsOccupied = true;
}

//~ Begin Task
FString UBTT_UpdateOwnerHintOccupation::GetStaticDescription() const // UBTNode
{
	FString ActionDescription = bUpdateAsOccupied ? TEXT("Occupy") : TEXT("UnOccupy");
	FString TargetDescription = BlackboardKey.IsSet() ? BlackboardKey.SelectedKeyName.ToString() : TEXT("invalid");
	return FString::Printf(TEXT("%s hint: \"%s\""), *ActionDescription, *TargetDescription);
}

EBTNodeResult::Type UBTT_UpdateOwnerHintOccupation::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTask
{
	return Common_Execute(*this, InOwnerTree, InNodeMemory, BlackboardKey, bUpdateAsOccupied);
}

EBTNodeResult::Type UBTT_UpdateOwnerHintOccupation::Common_Execute(UBTNode& InTargetNode, UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const FBlackboardKeySelector& InHintKey, const bool bInUpdateAsOccupied)
{
	UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent();
	check(BlackboardComponent);

	if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (AAIHint* TargetHint = Cast<AAIHint>(BlackboardComponent->GetValueAsObject(InHintKey.SelectedKeyName)))
		{
			if (bInUpdateAsOccupied)
			{
				OwnerController->TryOccupyAIHint(TargetHint);
				return EBTNodeResult::Succeeded;
			}
			else if (OwnerController->GetOccupiedAIHint() == TargetHint)
			{
				OwnerController->TryUnOccupyCurrentAIHint();
				return EBTNodeResult::Succeeded;
			}
		}
	}
	return EBTNodeResult::Failed;
}
//~ End Task
