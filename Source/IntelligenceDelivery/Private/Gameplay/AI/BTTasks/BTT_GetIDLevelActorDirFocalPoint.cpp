// Scientific Ways


#include "Gameplay/AI/BTTasks/BTT_GetIDLevelActorDirFocalPoint.h"

#include "Mapping/IDLevelActor.h"

UBTT_GetIDLevelActorDirFocalPoint::UBTT_GetIDLevelActorDirFocalPoint()
{
	NodeName = TEXT("Get IDLevelActor direction focal point");

	InIDLevelActorKey.AllowNoneAsValue(true);

	OutFocalPointKey.AllowNoneAsValue(true);
}

EBTNodeResult::Type UBTT_GetIDLevelActorDirFocalPoint::ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				FVector OwnerViewLocation = OwnerPawn->GetPawnViewLocation();

				AIDLevelActor* IDLevelActor = Cast<AIDLevelActor>(OwnerBlackboardComponent->GetValueAsObject(InIDLevelActorKey.SelectedKeyName));

				OwnerBlackboardComponent->SetValueAsVector(OutFocalPointKey.SelectedKeyName, IDLevelActor->GetActorRotation().Vector() * 10000000.f + OwnerPawn->GetPawnViewLocation());
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
