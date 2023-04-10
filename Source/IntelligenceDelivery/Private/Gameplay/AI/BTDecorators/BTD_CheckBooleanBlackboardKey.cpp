// Scientific Ways

#include "Gameplay/AI/BTDecorators/BTD_CheckBooleanBlackboardKey.h"

UBTD_CheckBooleanBlackboardKey::UBTD_CheckBooleanBlackboardKey()
{
	NodeName = TEXT("Check boolean blackboard key");

	InBooleanKey.AllowNoneAsValue(true);
}

bool UBTD_CheckBooleanBlackboardKey::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const
{
	if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
	{
		return OwnerBlackboardComponent->GetValueAsBool(InBooleanKey.SelectedKeyName);
	}
	return false;
}
