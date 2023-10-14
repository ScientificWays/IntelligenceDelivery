// Scientific Ways

#include "AI/Decorators/BTD_IsInDefenceRequiredRadius.h"

#include "AI/IDAIController.h"

#include "Mapping/SquadHint_Defence.h"

UBTD_IsInDefenceRequiredRadius::UBTD_IsInDefenceRequiredRadius()
{
	NodeName = TEXT("Is in defence required radius");
}

bool UBTD_IsInDefenceRequiredRadius::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (OwnerController->StoredDefenceTarget)
			{
				return OwnerPawn->GetDistanceTo(OwnerController->StoredDefenceTarget) < OwnerController->StoredDefenceTarget->GetRequiredRadius();
			}
		}
	}
	return true;
}
