// Scientific Ways

#include "AI/Services/BTS_ReportThreatenedPawns.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"

#include "AI/IDAIController.h"

UBTS_ReportThreatenedPawns::UBTS_ReportThreatenedPawns()
{
	NodeName = TEXT("Report threatened pawns");
}

void UBTS_ReportThreatenedPawns::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime) // UBTAuxiliaryNode
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				FVector OwnerViewDirection = OwnerController->GetControlRotation().Vector();
				FVector OwnerViewLocation = OwnerPawn->GetPawnViewLocation();

				if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
				{
					if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
					{
						TArray<AActor*> AllPawnActorArray;
						UGameplayStatics::GetAllActorsOfClass(GetWorld(), APawn::StaticClass(), AllPawnActorArray);

						FVector PawnActorLocation;
						FVector OwnerToPawnActorDirection;

						for (AActor* PawnActor : AllPawnActorArray)
						{
							PawnActorLocation = PawnActor->GetActorLocation();
							OwnerToPawnActorDirection = PawnActorLocation - OwnerViewDirection;
							OwnerToPawnActorDirection.Normalize();

							if (((OwnerToPawnActorDirection + OwnerViewDirection).Size() > 1.2f) // - Is PawnActor ahead?
								&& FMath::PointDistToLine(PawnActorLocation, OwnerViewDirection, OwnerViewLocation) < CheckCylinderRadius)
							{
								if (OwnerController->IsHostile(PawnActor->GetInstigatorController()))
								{
									Analyst->AddThreatenedPawn(PawnActor->GetInstigator());
								}
							}
						}
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaTime);
}
