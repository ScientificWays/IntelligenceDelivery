// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_FindRelevantEnemy.h"

#include "Gameplay/AI/IDCrowdManager.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AI/IDAIPerceptionComponent.h"

UBTS_FindRelevantEnemy::UBTS_FindRelevantEnemy()
{
	NodeName = "Find Relevant Enemy";

	ForgettableLastSeenEnemyActorKey.AllowNoneAsValue(true);
}

void UBTS_FindRelevantEnemy::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	AIDAIController* Controller = Cast<AIDAIController>(InOwnerComp.GetAIOwner());

	UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent();

	if (Controller && BlackboardComponent)
	{
		if (UIDAIPerceptionComponent* PerceptionComponent = Cast<UIDAIPerceptionComponent>(Controller->GetPerceptionComponent()))
		{
			FIDAIPerceptionParams PerceptionParams(IgnoreActorsWithTags, PriorityTeamName, NotPriorityTeamsCheckedRadius, true, true);

			AActor* CurrentNearestEnemyActor = PerceptionComponent->GetNearestDesiredPerceivedActor(PerceptionParams);

			BlackboardComponent->SetValueAsObject(NearestEnemyActorKey.SelectedKeyName, CurrentNearestEnemyActor);

			CurrForgetTimer -= InDeltaSeconds;

			if (CurrentNearestEnemyActor)
			{
				CurrForgetTimer = ForgetTimer;

				BlackboardComponent->SetValueAsObject(LastSeenEnemyActorKey.SelectedKeyName, CurrentNearestEnemyActor);

				BlackboardComponent->SetValueAsObject(ForgettableLastSeenEnemyActorKey.SelectedKeyName, CurrentNearestEnemyActor);

				BlackboardComponent->SetValueAsVector(LastSeenEnemyActorLocationKey.SelectedKeyName, CurrentNearestEnemyActor->GetActorLocation());
			}
			else if (CurrForgetTimer <= 0.f)
			{
				BlackboardComponent->SetValueAsObject(ForgettableLastSeenEnemyActorKey.SelectedKeyName, nullptr);
			}
			if (Controller->CrowdManager)
			{

			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
