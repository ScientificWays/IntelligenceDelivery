// Scientific Ways

#include "AI/Services/BTS_UpdateOwnerHintOccupation.h"

#include "AI/Tasks/BTT_UpdateOwnerHintOccupation.h"

UBTS_UpdateOwnerHintOccupation::UBTS_UpdateOwnerHintOccupation()
{
	NodeName = TEXT("Update owner hint occupation");

	INIT_SERVICE_NODE_NOTIFY_FLAGS(); // Some flags set in InitializeNofityFlags()

	bOnBecomeRelevantOccupy = false;
	bOnBecomeRelevantUnOccupy = false;
	bOnCeaseRelevantOccupy = false;
	bOnCeaseRelevantUnOccupy = false;
	bOnTickOccupy = true;
	bOnTickUnOccupy = true;
}

//~ Begin Editor
#if WITH_EDITOR
void UBTS_UpdateOwnerHintOccupation::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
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
	if (b##InType##Occupy && b##InType##UnOccupy) \
	{ \
		InType##Description = FString(TEXT("\n")) + FString(#InType) + FString(TEXT(": Occupy and UnOccupy immediately")); \
	} \
	else if (b##InType##Occupy) \
	{ \
		InType##Description = FString(TEXT("\n")) + FString(#InType) + FString(TEXT(": Occupy")); \
	} \
	else if (b##InType##UnOccupy) \
	{ \
		InType##Description = FString(TEXT("\n")) + FString(#InType) + FString(TEXT(": UnOccupy")); \
	}

//~ Begin Service
FString UBTS_UpdateOwnerHintOccupation::GetStaticDescription() const // UBTNode
{
	FString HintDescription = BlackboardKey.IsSet() ? BlackboardKey.SelectedKeyName.ToString() : TEXT("invalid hint");
	FString TickDescription = bNotifyTick ? GetStaticTickIntervalDescription() : TEXT("do not tick");

	SETUP_INPUT_TYPE(OnBecomeRelevant);
	SETUP_INPUT_TYPE(OnTick);
	SETUP_INPUT_TYPE(OnCeaseRelevant);

	return FString::Printf(TEXT("Hint: %s, %s%s%s%s"), *HintDescription, *TickDescription, *OnBecomeRelevantDescription, *OnTickDescription, *OnCeaseRelevantDescription);
}

#undef SETUP_INPUT_TYPE

void UBTS_UpdateOwnerHintOccupation::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);
	InitializeNofityFlags();
}

void UBTS_UpdateOwnerHintOccupation::InitializeNofityFlags()
{
	bNotifyTick = bOnTickOccupy || bOnTickUnOccupy;
	bNotifyBecomeRelevant = bOnBecomeRelevantOccupy || bOnBecomeRelevantUnOccupy;
	bNotifyCeaseRelevant = bOnCeaseRelevantOccupy || bOnCeaseRelevantUnOccupy;
}

void UBTS_UpdateOwnerHintOccupation::OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTAuxiliaryNode
{
	Super::OnBecomeRelevant(InOwnerTree, InNodeMemory);
	ToggleOccupation(InOwnerTree, InNodeMemory, bOnBecomeRelevantOccupy, bOnBecomeRelevantUnOccupy);
}

void UBTS_UpdateOwnerHintOccupation::OnCeaseRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTAuxiliaryNode
{
	Super::OnCeaseRelevant(InOwnerTree, InNodeMemory);
	ToggleOccupation(InOwnerTree, InNodeMemory, bOnCeaseRelevantOccupy, bOnCeaseRelevantUnOccupy);
}

void UBTS_UpdateOwnerHintOccupation::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) // UBTAuxiliaryNode
{
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
	ToggleOccupation(InOwnerTree, InNodeMemory, bOnTickOccupy, bOnTickUnOccupy);
}

void UBTS_UpdateOwnerHintOccupation::ToggleOccupation(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const bool bInOccupy, const bool bInUnOccupy)
{
	if (bInOccupy)
	{
		UBTT_UpdateOwnerHintOccupation::Common_Execute(*this, InOwnerTree, InNodeMemory, BlackboardKey, true);
	}
	if (bInUnOccupy)
	{
		UBTT_UpdateOwnerHintOccupation::Common_Execute(*this, InOwnerTree, InNodeMemory, BlackboardKey, false);
	}
}
//~ End Service
