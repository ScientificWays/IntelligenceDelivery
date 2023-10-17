// Scientific Ways

#include "AI/Services/BTS_GetAnalystInteractTarget.h"

#include "AI/Types_AI.h"
#include "AI/Tasks/BTT_GetAnalystInteractTarget.h"

UBTS_GetAnalystInteractTarget::UBTS_GetAnalystInteractTarget()
{
	NodeName = TEXT("Get Analyst Interact Target");

	INIT_SERVICE_NODE_NOTIFY_FLAGS();

	BlackboardKey.AllowNoneAsValue(false);
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey), AActor::StaticClass());
	BlackboardKey.SelectedKeyName = FIDBlackboard::KeyInteractActor;

	QueryType = NAME_None;
}

//~ Begin Service
FString UBTS_GetAnalystInteractTarget::GetStaticDescription() const // UBTNode
{
	FString TickDescription = TEXT("Tick rule: ") + (bNotifyTick ? GetStaticTickIntervalDescription() : TEXT("do not tick"));
	FString TagDescription = QueryType.ToString();
	FString KeyDescription = BlackboardKey.IsSet() ? BlackboardKey.SelectedKeyName.ToString() : TEXT("(invalid)");
	return FString::Printf(TEXT("%s\nTag: \"%s\"\nAssign to: %s"), *TickDescription, *TagDescription, *KeyDescription);
}

void UBTS_GetAnalystInteractTarget::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) // UBTAuxiliaryNode
{
	UBTT_GetAnalystInteractTarget::Common_Execute(*this, InOwnerTree, InNodeMemory, QueryType, BlackboardKey);
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
//~ End Service
