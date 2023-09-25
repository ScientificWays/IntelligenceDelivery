// Scientific Ways

#include "AI/Services/BTS_UpdateEnemyContactData.h"

#include "AI/IDCrowdManager.h"
#include "AI/IDAIController.h"
#include "AI/IDAIPerceptionComponent.h"

#include "GAS/IDGameplayTags.h"

UBTS_UpdateEnemyContactData::UBTS_UpdateEnemyContactData()
{
	NodeName = TEXT("Update enemy contact data");

	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Dead);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Ghost);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Invisible);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().Cheat_NoTarget);
}

void UBTS_UpdateEnemyContactData::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (APawn* OwnerPawn = IDAIController->GetPawn())
		{
			if (UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent())
			{
				if (UIDAIPerceptionComponent* PerceptionComponent = Cast<UIDAIPerceptionComponent>(IDAIController->GetPerceptionComponent()))
				{
					FIDAIPerceptionParams PerceptionParams(FGameplayTagContainer::CreateFromArray(IgnoreActorsWithTags));

					TArray<AActor*> PerceivedActorArray;

					PerceptionComponent->GetDesiredPerceivedActors(PerceivedActorArray, PerceptionParams);

					if (IDAIController->CrowdManager)
					{
						for (AActor* PerceivedActor : PerceivedActorArray)
						{
							IDAIController->CrowdManager->TryUpdateCrowdTeamContactData(OwnerPawn, Cast<APawn>(PerceivedActor));
						}
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
