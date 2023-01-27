// Scientific Ways

#include "Gameplay/AI/BTTasks/BTT_LookAt.h"

#include "Interfaces/ControllerInterface.h"

UBTT_LookAt::UBTT_LookAt()
{
	NodeName = "Look At";

	TargetActorKey.AllowNoneAsValue(true);

	TargetLocationKey.AllowNoneAsValue(true);
}

EBTNodeResult::Type UBTT_LookAt::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (AAIController* OwnerController = OwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = OwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				FVector OwnerViewLocation = OwnerPawn->GetPawnViewLocation();

				FVector LookAtDirecton;

				FVector LookAtLocation = OwnerBlackboardComponent->GetValueAsVector(TargetLocationKey.SelectedKeyName);

				AActor* TargetActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(TargetActorKey.SelectedKeyName));

				if (TargetActor)
				{
					if (bLookAtViewLocation)
					{
						LookAtLocation = Cast<APawn>(TargetActor)->GetPawnViewLocation();
					}
					else LookAtLocation = TargetActor->GetActorLocation();
				}
				LookAtLocation = AddRotationAfter.RotateVector(LookAtLocation - OwnerViewLocation) + OwnerViewLocation;

				if (bDrawDebugLine) DrawDebugLine(GetWorld(), OwnerViewLocation, (LookAtLocation - OwnerViewLocation) * 10000.f, FColor::Red, false, 3);

				OwnerController->K2_SetFocalPoint(LookAtLocation);
			}
		}
	}
	return EBTNodeResult::Succeeded;
}