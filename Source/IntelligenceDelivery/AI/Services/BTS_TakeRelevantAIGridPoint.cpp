// Scientific Ways

#include "AI/Services/BTS_TakeRelevantAIGridPoint.h"

//#include "Gameplay/Types_Gameplay.h"
#include "AI/IDAIController.h"
#include "AI/IDCrowdManager.h"

UBTS_TakeRelevantAIGridPoint::UBTS_TakeRelevantAIGridPoint()
{
	NodeName = TEXT("Take relevant AIGridPoint");

	//InEnemyActorKey.AllowNoneAsValue(true);
}

void UBTS_TakeRelevantAIGridPoint::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds)
{
	/*if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (OwnerController->CrowdManager)
				{
					//APawn* EnemyActor = Cast<APawn>(OwnerBlackboardComponent->GetValueAsObject(InEnemyActorKey.SelectedKeyName));

					FVector RelevantAIGridPoint = FVector::ZeroVector;
						
					if (OwnerController->CrowdManager->TryTakeRelevantAIGridPoint(OwnerPawn, bCovered, RelevantAIGridPoint))
					{
						if (bDrawDebug)
						{
							DrawDebugBox(GetWorld(), RelevantAIGridPoint, FVector(25, 25, 10), bCovered ? FColor::Red : FColor::Orange, false, InDeltaSeconds, 1, 10);

							DrawDebugLine(GetWorld(), RelevantAIGridPoint, OwnerPawn->GetActorLocation(), bCovered ? FColor::Red : FColor::Orange, false, InDeltaSeconds, 0, 5);

							DrawDebugString(GetWorld(), RelevantAIGridPoint, bCovered ? TEXT("Covered AIGridPoint") : TEXT("Uncovered AIGridPoint"), 0, bCovered ? FColor::Red : FColor::Orange, InDeltaSeconds, false, 1);
						}
						OwnerBlackboardComponent->SetValueAsVector(OutAIGridPointKey.SelectedKeyName, RelevantAIGridPoint);
					}
					else
					{
						OwnerBlackboardComponent->SetValueAsVector(OutAIGridPointKey.SelectedKeyName, OwnerPawn->GetActorLocation());
					}
				}
				
			}
		}
	}*/
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
