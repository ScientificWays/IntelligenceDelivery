// Scientific Ways

#include "AI/Decorators/BTD_Tickable_Base.h"

UBTD_Tickable_Base::UBTD_Tickable_Base()
{
	NodeName = TEXT("Tickable Base");
	bNotifyTick = true;
	bTickIntervals = true;

	CheckRate = 0.0f;
}

//~ Begin Decorator
void UBTD_Tickable_Base::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);
	bNotifyTick = CheckRate > 0.0f;
}

void UBTD_Tickable_Base::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) // UBTAuxiliaryNode
{
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
	CalculateRawConditionValue(InOwnerTree, InNodeMemory);
	SetNextTickTime(InNodeMemory, CheckRate);
}
//~ End Decorator
