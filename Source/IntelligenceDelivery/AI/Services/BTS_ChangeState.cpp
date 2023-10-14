// Scientific Ways

#include "AI/Services/BTS_ChangeState.h"

#include "AI/IDAIController.h"

UBTS_ChangeState::UBTS_ChangeState()
{
	NodeName = TEXT("Change state");

	INIT_SERVICE_NODE_NOTIFY_FLAGS(); // Some flags set in InitializeNofityFlags()

	bOnBecomeRelevantStartState = true;
	bOnBecomeRelevantEndState = false;
	bOnCeaseRelevantStartState = false;
	bOnCeaseRelevantEndState = true;
	bOnTickStartState = false;
	bOnTickEndState = false;
}

//~ Begin Editor
#if WITH_EDITOR
void UBTS_ChangeState::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.ChangeType != EPropertyChangeType::Interactive)
	{
		InitializeNofityFlags();
	}
}
#endif // WITH_EDITOR
//~ End Editor

#define SETUP_INPUT_TYPE(InType) FString InType##Description = TEXT(""); \
	if (b##InType##StartState && b##InType##EndState) \
	{ \
		InType##Description = FString(TEXT("\n")) + FString(#InType) + FString(TEXT(": Start and End (immediately)")); \
	} \
	else if (b##InType##StartState) \
	{ \
		InType##Description = FString(TEXT("\n")) + FString(#InType) + FString(TEXT(": Start")); \
	} \
	else if (b##InType##EndState) \
	{ \
		InType##Description = FString(TEXT("\n")) + FString(#InType) + FString(TEXT(": End")); \
	}

//~ Begin Service
FString UBTS_ChangeState::GetStaticDescription() const // UBTNode
{
	FString TickDescription = bNotifyTick ? GetStaticTickIntervalDescription() : TEXT("do not tick");

	SETUP_INPUT_TYPE(OnBecomeRelevant);
	SETUP_INPUT_TYPE(OnTick);
	SETUP_INPUT_TYPE(OnCeaseRelevant);

	return FString::Printf(TEXT("State: %s, %s%s%s%s"), *StateName.ToString(), *TickDescription, *OnBecomeRelevantDescription, *OnTickDescription, *OnCeaseRelevantDescription);
}

#undef SETUP_INPUT_TYPE

void UBTS_ChangeState::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);
	InitializeNofityFlags();
}

void UBTS_ChangeState::InitializeNofityFlags()
{
	bNotifyTick = bOnTickStartState || bOnTickEndState;
	bNotifyBecomeRelevant = bOnBecomeRelevantStartState || bOnBecomeRelevantEndState;
	bNotifyCeaseRelevant = bOnCeaseRelevantStartState || bOnCeaseRelevantEndState;
}

void UBTS_ChangeState::OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTAuxiliaryNode
{
	Super::OnBecomeRelevant(InOwnerTree, InNodeMemory);
	ToggleState(InOwnerTree, InNodeMemory, bOnBecomeRelevantStartState, bOnBecomeRelevantEndState);
}

void UBTS_ChangeState::OnCeaseRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTAuxiliaryNode
{
	Super::OnCeaseRelevant(InOwnerTree, InNodeMemory);
	ToggleState(InOwnerTree, InNodeMemory, bOnCeaseRelevantStartState, bOnCeaseRelevantEndState);
}

void UBTS_ChangeState::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime) // UBTAuxiliaryNode
{
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaTime);
	ToggleState(InOwnerTree, InNodeMemory, bOnTickStartState, bOnTickEndState);
}

void UBTS_ChangeState::ToggleState(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const bool bInStartState, const bool bInEndState)
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (bInStartState)
		{
			OwnerController->NotifyAIStateStart(StateName);
		}
		if (bInEndState)
		{
			OwnerController->NotifyAIStateEnd(StateName);
		}
	}
}
//~ End Service
