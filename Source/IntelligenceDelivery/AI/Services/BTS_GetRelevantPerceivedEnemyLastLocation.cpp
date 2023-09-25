// Scientific Ways

#include "AI/Services/BTS_GetRelevantPerceivedEnemyLastLocation.h"

#include "AI/IDCrowdManager.h"
#include "AI/IDAIController.h"
#include "AI/IDAIPerceptionComponent.h"

#include "GAS/IDGameplayTags.h"

UBTS_GetRelevantPerceivedEnemyLastLocation::UBTS_GetRelevantPerceivedEnemyLastLocation()
{
	NodeName = TEXT("Get relevant last seen enemy location");
	bNotifyOnSearch = true;

	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Dead);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Ghost);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().State_Invisible);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Get().Cheat_NoTarget);

	OutRelevantEnemyLocationKey.AllowNoneAsValue(true);
	OutRelevantEnemyLocationAgeKey.AllowNoneAsValue(true);
}

void UBTS_GetRelevantPerceivedEnemyLastLocation::OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree) // UBTNode
{
	Super::OnInstanceCreated(InOwnerTree);

	
}

void UBTS_GetRelevantPerceivedEnemyLastLocation::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) // UBTNode
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (UIDAIPerceptionComponent* PerceptionComponent = Cast<UIDAIPerceptionComponent>(IDAIController->GetPerceptionComponent()))
			{
				FIDAIPerceptionParams PerceptionParams(FGameplayTagContainer::CreateFromArray(IgnoreActorsWithTags), PriorityTeamName, NotPriorityTeamsCheckedRadius, true, true);

				AActor* TargetEnemyActor = PerceptionComponent->GetNearestDesiredPerceivedActor(PerceptionParams);
				FVector OutLocation;
				float RelevantLastPerceivedEnemyLocationAge = NULL;

				if (IDAIController->CrowdManager)
				{
					if (TargetEnemyActor)
					{
						OutLocation = TargetEnemyActor->GetActorLocation();
					}
					else
					{
						IDAIController->CrowdManager->GetRelevantPerceivedEnemyLastLocation(IDAIController->GetPawn(), OutLocation, RelevantLastPerceivedEnemyLocationAge);
						OutLocation += (bEyeLocation ? FVector(0.0f, 0.0f, IDAIController->GetPawn()->BaseEyeHeight) : FVector::ZeroVector);
					}
				}
				BlackboardComponent->SetValueAsVector(OutRelevantEnemyLocationKey.SelectedKeyName, OutLocation);
				BlackboardComponent->SetValueAsFloat(OutRelevantEnemyLocationAgeKey.SelectedKeyName, RelevantLastPerceivedEnemyLocationAge);
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
