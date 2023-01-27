// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_TakeRelevantAIGridPoint.h"

#include "Gameplay/GameplayTypes.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AI/IDCrowdManager.h"

UBTS_TakeRelevantAIGridPoint::UBTS_TakeRelevantAIGridPoint()
{
	NodeName = TEXT("Take relevant AIGridPoint");
}

void UBTS_TakeRelevantAIGridPoint::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (OwnerController->CrowdManager)
				{
					APawn* EnemyActor = Cast<APawn>(OwnerBlackboardComponent->GetValueAsObject(LastSeenEnemyActorKey.SelectedKeyName));

					OwnerController->CrowdManager->TryAddAttackingPawn(EnemyActor);

					if (const FAIGridPoint* RelevantAIGridPoint = OwnerController->CrowdManager->TakeRelevantAIGridPointForPawn(OwnerPawn, bCovered))
					{
						if (bDrawDebug)
						{
							DrawDebugBox(GetWorld(), RelevantAIGridPoint->Location, FVector(25, 25, 10), bCovered ? FColor::Red : FColor::Orange, false, InDeltaSeconds, 1, 10);

							DrawDebugLine(GetWorld(), RelevantAIGridPoint->Location, OwnerPawn->GetActorLocation(), bCovered ? FColor::Red : FColor::Orange, false, InDeltaSeconds, 0, 5);
						}
						OwnerBlackboardComponent->SetValueAsVector(OutAIGridPointKey.SelectedKeyName, RelevantAIGridPoint->Location);
					}
				}
				
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
