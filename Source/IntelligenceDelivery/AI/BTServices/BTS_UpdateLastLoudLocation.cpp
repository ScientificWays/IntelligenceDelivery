// Scientific Ways

#include "AI/BTServices/BTS_UpdateLastLoudLocation.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"

UBTS_UpdateLastLoudLocation::UBTS_UpdateLastLoudLocation()
{
	NodeName = "Update Last Loud Location";
}

void UBTS_UpdateLastLoudLocation::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	AAIController* OwnerController = InOwnerComp.GetAIOwner();

	UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent();

	if (OwnerController && OwnerBlackboardComponent)
	{
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

		FVector LastLoudLocation = IDGameMode->GetAnalyst()->GetLastLoudLocation();

		if (LastLoudLocation == FVector::ZeroVector)
		{
			return;
		}
		OwnerBlackboardComponent->SetValueAsVector(LastLoudLocationKey.SelectedKeyName, LastLoudLocation);
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
