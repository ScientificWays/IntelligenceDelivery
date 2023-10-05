// Scientific Ways

#include "AI/Decorators/BTD_CheckBooleanBlackboardKey.h"

UBTD_CheckBooleanBlackboardKey::UBTD_CheckBooleanBlackboardKey()
{
	NodeName = TEXT("Check boolean blackboard key");

	InBooleanKey.AllowNoneAsValue(true);
}

bool UBTD_CheckBooleanBlackboardKey::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const
{
	if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerTree.GetBlackboardComponent())
	{
		return OwnerBlackboardComponent->GetValueAsBool(InBooleanKey.SelectedKeyName);
	}
	return false;
}
