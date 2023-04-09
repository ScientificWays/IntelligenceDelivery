// Scientific Ways


#include "Gameplay/AI/BTTasks/BTT_GetMappingActorDirFocalPoint.h"

#include "Mapping/MappingActor_Base.h"

UBTT_GetMappingActorDirFocalPoint::UBTT_GetMappingActorDirFocalPoint()
{
	NodeName = TEXT("Get MappingActor direction focal point");

	InMappingActorKey.AllowNoneAsValue(true);

	OutFocalPointKey.AllowNoneAsValue(true);
}

EBTNodeResult::Type UBTT_GetMappingActorDirFocalPoint::ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				FVector OwnerViewLocation = OwnerPawn->GetPawnViewLocation();

				AMappingActor_Base* MappingActor = Cast<AMappingActor_Base>(OwnerBlackboardComponent->GetValueAsObject(InMappingActorKey.SelectedKeyName));

				OwnerBlackboardComponent->SetValueAsVector(OutFocalPointKey.SelectedKeyName, MappingActor->GetActorRotation().Vector() * 10000000.f + OwnerPawn->GetPawnViewLocation());
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
