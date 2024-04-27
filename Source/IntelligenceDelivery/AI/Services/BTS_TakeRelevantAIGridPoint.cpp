// Scientific Ways

#include "AI/Services/BTS_TakeRelevantAIGridPoint.h"

//#include "Gameplay/Types_Gameplay.h"
#include "AI/IDAIController.h"
#include "AI/CrowdManager/IDCrowdManager.h"

UBTS_TakeRelevantAIGridPoint::UBTS_TakeRelevantAIGridPoint()
{
	NodeName = TEXT("Take relevant AIGridPoint");

	IDCrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));
}

void UBTS_TakeRelevantAIGridPoint::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				FVector RelevantAIGridPoint = IDCrowdManager->TakeRelevantAIGridPoint(OwnerPawn, bCoveredFor);
					
				OwnerBlackboardComponent->SetValueAsVector(OutAIGridPointKey.SelectedKeyName, RelevantAIGridPoint);

				if (bDrawDebug)
				{
					DrawDebugBox(GetWorld(), RelevantAIGridPoint, FVector(25, 25, 10), bCoveredFor ? FColor::Red : FColor::Orange, false, InDeltaSeconds, 1, 10);

					DrawDebugLine(GetWorld(), RelevantAIGridPoint, OwnerPawn->GetActorLocation(), bCoveredFor ? FColor::Red : FColor::Orange, false, InDeltaSeconds, 0, 5);

					DrawDebugString(GetWorld(), RelevantAIGridPoint, bCoveredFor ? TEXT("Covered AIGridPoint") : TEXT("Uncovered AIGridPoint"), 0, bCoveredFor ? FColor::Red : FColor::Orange, InDeltaSeconds, false, 1);
				}
			}
		}
	}
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
