// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_FindBestNinjaTarget.h"

#include "Gameplay/AI/IDAIFunctionLibrary.h"

#include "Framework/IDGameState.h"
#include "Framework/Types_Teams.h"

UBTS_FindBestNinjaTarget::UBTS_FindBestNinjaTarget()
{
	NodeName = "Find Best Target";
}

void UBTS_FindBestNinjaTarget::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	if (AAIController* OwnerController = OwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = OwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
				{
					const FTeamData& AgentTeamIdentity = IDGameState->GetTeamData(FDefaultTeams::Agents);

					AActor* CurrentTargetActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(BestTargetKey.SelectedKeyName));

					AActor* LeastVisibleActor = UIDAIFunctionLibrary::GetLeastVisibleActorFrom(AgentTeamIdentity.UniqueSlotArray, IgnoreActorsWithTags);

					if (OwnerPawn->GetDistanceTo(CurrentTargetActor) * 1.3f < OwnerPawn->GetDistanceTo(LeastVisibleActor))
					{
						OwnerBlackboardComponent->SetValueAsObject(BestTargetKey.SelectedKeyName, LeastVisibleActor);
					}
				}
			}
		}
	}
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
}