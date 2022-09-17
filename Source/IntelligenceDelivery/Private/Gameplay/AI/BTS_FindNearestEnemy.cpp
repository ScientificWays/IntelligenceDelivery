// Scientific Ways


#include "Gameplay/AI/BTS_FindNearestEnemy.h"

#include "Gameplay/AI/IDAIPerceptionComponent.h"

UBTS_FindNearestEnemy::UBTS_FindNearestEnemy()
{
	NodeName = "Find Nearest Enemy";

	ForgettableLastSeenEnemyActorKey.AllowNoneAsValue(true);
}

void UBTS_FindNearestEnemy::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	AAIController* Controller = InOwnerComp.GetAIOwner();

	UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent();

	if (Controller && BlackboardComponent)
	{
		if (UIDAIPerceptionComponent* PerceptionComponent = Cast<UIDAIPerceptionComponent>(Controller->GetPerceptionComponent()))
		{
			FIDAIPerceptionParams PerceptionParams(IgnoreActorsWithTags, true, true);

			AActor* CurrentNearestEnemyActor = PerceptionComponent->GetNearestPerceivedActor(PerceptionParams);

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
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
