// Scientific Ways

#include "AI/Tasks/BTT_RememberCurrentLocation.h"

UBTT_RememberCurrentLocation::UBTT_RememberCurrentLocation()
{
	NodeName = TEXT("Remember current location");

	OutLocationKey.AllowNoneAsValue(true);
}

EBTNodeResult::Type UBTT_RememberCurrentLocation::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory)
{
	if (AAIController* AIController = InOwnerTree.GetAIOwner())
	{
		if (APawn* OwnerPawn = AIController->GetPawn())
		{
			if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerTree.GetBlackboardComponent())
			{
				OwnerBlackboardComponent->SetValueAsVector(OutLocationKey.SelectedKeyName, OwnerPawn->GetActorLocation());
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
