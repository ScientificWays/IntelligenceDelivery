// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_FindNearestHumanPlayer.h"

#include "Gameplay/AI/IDAIFunctionLibrary.h"

#include "Framework/IDGameState.h"
#include "Framework/Types_Teams.h"

UBTS_FindNearestHumanPlayer::UBTS_FindNearestHumanPlayer()
{
	NodeName = "Find Nearest Human Player";
}

void UBTS_FindNearestHumanPlayer::TickNode(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory, float DeltaSeconds)
{
	AAIController* OwnerController = OwnerComponent.GetAIOwner();

	UBlackboardComponent* BlackboardComponent = OwnerComponent.GetBlackboardComponent();

	if (OwnerController && BlackboardComponent)
	{
		APawn* OwnerPawn = OwnerController->GetPawn();

		if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
		{
			const FTeamData& AgentTeamData = IDGameState->GetTeamData(FDefaultTeams::Agents);

			AActor* CurrentNearestTeammate = UIDAIFunctionLibrary::GetNearestHumanPlayer(OwnerPawn, AgentTeamData.UniqueSlotArray);

			float CurrentDistance = OwnerPawn->GetDistanceTo(CurrentNearestTeammate);

			if (CurrentDistance > WithTeamZoneRadius)
			{
				BlackboardComponent->SetValueAsObject(NearestHumanPlayerKey.SelectedKeyName, CurrentNearestTeammate);
			}
			else if (CurrentDistance < WithTeamZoneRadius / 2)
			{
				BlackboardComponent->SetValueAsObject(NearestHumanPlayerKey.SelectedKeyName, nullptr);
			}
		}
	}
	Super::TickNode(OwnerComponent, NodeMemory, DeltaSeconds);
}
