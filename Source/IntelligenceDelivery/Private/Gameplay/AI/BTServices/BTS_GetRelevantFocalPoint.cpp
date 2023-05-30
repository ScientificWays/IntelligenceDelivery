// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_GetRelevantFocalPoint.h"

#include "Gameplay/AI/IDCrowdManager.h"
#include "Gameplay/AI/IDAIController.h"

UBTS_GetRelevantFocalPoint::UBTS_GetRelevantFocalPoint()
{
	NodeName = "Get relevant focal point";

	bUsePriorityFocalLocationKey.AllowNoneAsValue(true);

	InPriorityFocalLocationKey.AllowNoneAsValue(true);

	OutFocalPointKey.AllowNoneAsValue(true);
}

void UBTS_GetRelevantFocalPoint::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			FVector OutFocalPoint;

			if (BlackboardComponent->GetValueAsBool(bUsePriorityFocalLocationKey.SelectedKeyName))
			{
				OutFocalPoint = BlackboardComponent->GetValueAsVector(InPriorityFocalLocationKey.SelectedKeyName);
			}
			else
			{
				IDAIController->ClearFocus(EAIFocusPriority::Gameplay);

				// Maybe get a cover edges where enemy potentially can be went as focal point
			}
			BlackboardComponent->SetValueAsVector(OutFocalPointKey.SelectedKeyName, OutFocalPoint);
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
