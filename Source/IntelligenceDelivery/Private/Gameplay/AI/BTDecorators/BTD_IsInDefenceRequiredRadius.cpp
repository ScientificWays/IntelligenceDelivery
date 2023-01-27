// Scientific Ways

#include "Gameplay/AI/BTDecorators/BTD_IsInDefenceRequiredRadius.h"

#include "Gameplay/AI/IDAIController.h"

UBTD_IsInDefenceRequiredRadius::UBTD_IsInDefenceRequiredRadius()
{
	NodeName = TEXT("Is in defence required radius");
}

bool UBTD_IsInDefenceRequiredRadius::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (OwnerController->StoredDefenceTarget)
			{
				return OwnerPawn->GetDistanceTo(OwnerController->StoredDefenceTarget) < OwnerController->StoredDefenceTarget->GetDefenceRequiredRadius();
			}
		}
	}
	return true;
}
