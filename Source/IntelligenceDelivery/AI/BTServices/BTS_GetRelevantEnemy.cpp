// Scientific Ways

#include "AI/BTServices/BTS_GetRelevantEnemy.h"

#include "AI/IDCrowdManager.h"
#include "AI/IDAIController.h"
#include "AI/IDAIPerceptionComponent.h"

#include "GAS/IDGameplayTags.h"

UBTS_GetRelevantEnemy::UBTS_GetRelevantEnemy()
{
	NodeName = TEXT("Get relevant enemy");

	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Dead);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Ghost);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Invisible);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().Cheat_NoTarget);

	OutRelevantEnemyActorKey.AllowNoneAsValue(true);
}

void UBTS_GetRelevantEnemy::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = IDAIController->GetPawn())
			{
				if (UIDAIPerceptionComponent* PerceptionComponent = Cast<UIDAIPerceptionComponent>(IDAIController->GetPerceptionComponent()))
				{
					FIDAIPerceptionParams PerceptionParams(IgnoreActorsWithTags, PriorityTeamName, NotPriorityTeamsCheckedRadius);

					APawn* TargetEnemyPawn = Cast<APawn>(PerceptionComponent->GetNearestDesiredPerceivedActor(PerceptionParams));

					if (IDAIController->CrowdManager)
					{
						if (TargetEnemyPawn)
						{
							IDAIController->CrowdManager->TryUpdateCrowdTeamContactData(OwnerPawn, TargetEnemyPawn);

							BlackboardComponent->SetValueAsObject(OutRelevantEnemyActorKey.SelectedKeyName, TargetEnemyPawn);
						}
						else
						{
							BlackboardComponent->SetValueAsObject(OutRelevantEnemyActorKey.SelectedKeyName, nullptr);
						}
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
