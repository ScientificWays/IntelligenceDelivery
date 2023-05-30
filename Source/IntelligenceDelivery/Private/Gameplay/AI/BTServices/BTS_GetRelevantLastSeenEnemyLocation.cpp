// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_GetRelevantLastSeenEnemyLocation.h"

#include "Gameplay/AI/IDCrowdManager.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AI/IDAIPerceptionComponent.h"

UBTS_GetRelevantLastSeenEnemyLocation::UBTS_GetRelevantLastSeenEnemyLocation()
{
	NodeName = TEXT("Get relevant last seen enemy location");

	OutRelevantEnemyLocationKey.AllowNoneAsValue(true);
}

void UBTS_GetRelevantLastSeenEnemyLocation::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (UIDAIPerceptionComponent* PerceptionComponent = Cast<UIDAIPerceptionComponent>(IDAIController->GetPerceptionComponent()))
			{
				FIDAIPerceptionParams PerceptionParams(IgnoreActorsWithTags, PriorityTeamName, NotPriorityTeamsCheckedRadius, true, true);

				AActor* TargetEnemyActor = PerceptionComponent->GetNearestDesiredPerceivedActor(PerceptionParams);

				FVector OutLocation;

				if (IDAIController->CrowdManager)
				{
					if (TargetEnemyActor)
					{
						IDAIController->CrowdManager->TryUpdateCrowdTeamContactData(IDAIController->GetTeamIdentity().TeamName, Cast<APawn>(TargetEnemyActor));

						OutLocation = TargetEnemyActor->GetActorLocation();
					}
					else
					{
						OutLocation = IDAIController->CrowdManager->GetNearestLastSeenEnemyLocation(IDAIController->GetPawn());
					}
				}
				BlackboardComponent->SetValueAsVector(OutRelevantEnemyLocationKey.SelectedKeyName, OutLocation);
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
