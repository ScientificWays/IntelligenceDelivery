// Scientific Ways

#include "AI/Filters/AITargetFilter_Base.h"

#define LOCTEXT_NAMESPACE "AITargetFilter"

UAITargetFilter_Base::UAITargetFilter_Base()
{
	Cost = EFilterCost::Low;
}

//~ Begin Editor
#if WITH_EDITOR
EDataValidationResult UAITargetFilter_Base::IsDataValid(FDataValidationContext& InContext) const // UObject
{
	EDataValidationResult Result = Super::IsDataValid(InContext);
	return Result;
}
#endif
//~ End Editor

//~ Begin Filter
void UAITargetFilter_Base::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	
}

void UAITargetFilter_Base::FilterActors(UBehaviorTreeComponent& InOwnerTree, TArray<AActor*>& InOutActorArray) const
{

}
//~ End Filter

#undef LOCTEXT_NAMESPACE