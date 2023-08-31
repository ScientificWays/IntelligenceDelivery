// Scientific Ways


#include "AI/BTDecorators/BTD_RandomPass.h"

UBTD_RandomPass::UBTD_RandomPass()
{
	NodeName = TEXT("Random pass");
}

bool UBTD_RandomPass::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const
{
	if (PassProbability == 0.0f) return false;

	if (PassProbability == 1.0f) return true;

	return FMath::RandRange(0.0f, 1.0f) < PassProbability;
}
