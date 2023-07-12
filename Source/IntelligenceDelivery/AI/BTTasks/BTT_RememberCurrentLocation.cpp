// Scientific Ways

#include "AI/BTTasks/BTT_RememberCurrentLocation.h"

UBTT_RememberCurrentLocation::UBTT_RememberCurrentLocation()
{
	NodeName = TEXT("Remember current location");

	OutLocationKey.AllowNoneAsValue(true);
}

EBTNodeResult::Type UBTT_RememberCurrentLocation::ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory)
{
	if (AAIController* AIController = InOwnerComp.GetAIOwner())
	{
		if (APawn* OwnerPawn = AIController->GetPawn())
		{
			if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
			{
				OwnerBlackboardComponent->SetValueAsVector(OutLocationKey.SelectedKeyName, OwnerPawn->GetActorLocation());
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
