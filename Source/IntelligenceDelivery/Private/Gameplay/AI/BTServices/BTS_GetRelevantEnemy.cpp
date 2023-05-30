// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_GetRelevantEnemy.h"

#include "Gameplay/AI/IDCrowdManager.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AI/IDAIPerceptionComponent.h"

UBTS_GetRelevantEnemy::UBTS_GetRelevantEnemy()
{
	NodeName = TEXT("Get relevant enemy");

	OutRelevantEnemyActorKey.AllowNoneAsValue(true);
}

void UBTS_GetRelevantEnemy::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	/*if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (UIDAIPerceptionComponent* PerceptionComponent = Cast<UIDAIPerceptionComponent>(IDAIController->GetPerceptionComponent()))
			{
				FIDAIPerceptionParams PerceptionParams(IgnoreActorsWithTags, PriorityTeamName, NotPriorityTeamsCheckedRadius, true, true);

				FVector OutFocalPoint;

				APawn* TargetEnemyPawn = Cast<APawn>(PerceptionComponent->GetNearestDesiredPerceivedActor(PerceptionParams));

				if (IDAIController->CrowdManager)
				{
					if (TargetEnemyPawn)
					{
						IDAIController->CrowdManager->TryUpdateCrowdTeamContactData(IDAIController->GetTeamIdentity().TeamName, TargetEnemyPawn);

						OutFocalPoint = TargetEnemyPawn->GetPawnViewLocation();
					}
					else
					{
						OutFocalPoint = IDAIController->CrowdManager->GetNearestLastSeenEnemyLocation(IDAIController->GetPawn());
					}
				}
				BlackboardComponent->SetValueAsVector(OutFocalPointKey.SelectedKeyName, OutFocalPoint);
			}
		}
	}*/
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
