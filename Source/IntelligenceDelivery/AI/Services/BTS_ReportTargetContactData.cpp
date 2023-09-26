// Scientific Ways

#include "AI/Services/BTS_ReportTargetContactData.h"

#include "AI/IDCrowdManager.h"

UBTS_ReportTargetContactData::UBTS_ReportTargetContactData()
{
	NodeName = TEXT("Report Target contact data");

	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey), APawn::StaticClass());
}

void UBTS_ReportTargetContactData::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) // UBTAuxiliaryNode
{
	AAIController* OwnerController = InOwnerTree.GetAIOwner();
	UNavigationSystemV1* NavigationSystem = UNavigationSystemV1::GetNavigationSystem(this);
	
	if (OwnerController && NavigationSystem)
	{
		APawn* OwnerPawn = OwnerController->GetPawn();
		UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent();
		UIDCrowdManager* IDCrowdManager = Cast<UIDCrowdManager>(NavigationSystem->GetCrowdManager());

		if (OwnerPawn && BlackboardComponent && IDCrowdManager)
		{
			if (APawn* TargetPawn = Cast<APawn>(BlackboardComponent->GetValueAsObject(BlackboardKey.SelectedKeyName)))
			{
				IDCrowdManager->TryUpdateCrowdTeamContactData(OwnerPawn, Cast<APawn>(TargetPawn));
			}
		}
	}
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
