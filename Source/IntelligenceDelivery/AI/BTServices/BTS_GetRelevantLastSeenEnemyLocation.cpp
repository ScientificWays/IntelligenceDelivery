// Scientific Ways

#include "AI/BTServices/BTS_GetRelevantLastSeenEnemyLocation.h"

#include "AI/IDCrowdManager.h"
#include "AI/IDAIController.h"
#include "AI/IDAIPerceptionComponent.h"

#include "GAS/IDGameplayTags.h"

UBTS_GetRelevantLastSeenEnemyLocation::UBTS_GetRelevantLastSeenEnemyLocation()
{
	NodeName = TEXT("Get relevant last seen enemy location");

	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Dead);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Ghost);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Invisible);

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
						OutLocation = TargetEnemyActor->GetActorLocation();
					}
					else
					{
						OutLocation = IDAIController->CrowdManager->GetRelevantLastSeenEnemyLocation(IDAIController->GetPawn()/*, RelevantLastSeenEnemyLocationAge*/) + (bEyeLocation ? FVector(0.0f, 0.0f, IDAIController->GetPawn()->BaseEyeHeight) : FVector::ZeroVector);
					}
				}
				BlackboardComponent->SetValueAsVector(OutRelevantEnemyLocationKey.SelectedKeyName, OutLocation);
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
