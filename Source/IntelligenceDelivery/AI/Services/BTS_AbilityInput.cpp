// Scientific Ways

#include "AI/Services/BTS_AbilityInput.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDAbilitySystemGlobals.h"

UBTS_AbilityInput::UBTS_AbilityInput()
{
	NodeName = TEXT("Ability Input");

	INIT_SERVICE_NODE_NOTIFY_FLAGS(); // Will also override some flags in InitializeNofityFlags()

	bOnBecomeRelevantPressInput = false;
	bOnBecomeRelevantReleaseInput = false;
	bOnCeaseRelevantPressInput = false;
	bOnCeaseRelevantReleaseInput = false;
	bOnTickPressInput = true;
	bOnTickReleaseInput = true;
}

//~ Begin Editor
#if WITH_EDITOR
void UBTS_AbilityInput::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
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
	if (b##InType##PressInput && b##InType##ReleaseInput) \
	{ \
		InType##Description = FString(TEXT("\n")) + FString(#InType) + FString(TEXT(": Press and Release")); \
	} \
	else if (b##InType##PressInput) \
	{ \
		InType##Description = FString(TEXT("\n")) + FString(#InType) + FString(TEXT(": Press")); \
	} \
	else if (b##InType##ReleaseInput) \
	{ \
		InType##Description = FString(TEXT("\n")) + FString(#InType) + FString(TEXT(": Release")); \
	}

//~ Begin Service
FString UBTS_AbilityInput::GetStaticDescription() const // UBTNode
{
	static const UEnum* AbilityInputEnum = StaticEnum<EIDAbilityInputID>();
	FString InputName = AbilityInputEnum->GetNameStringByIndex(static_cast<int32>(InputID));

	FString TickDescription = bNotifyTick ? GetStaticTickIntervalDescription() : TEXT("do not tick");

	SETUP_INPUT_TYPE(OnBecomeRelevant);
	SETUP_INPUT_TYPE(OnTick);
	SETUP_INPUT_TYPE(OnCeaseRelevant);

	return FString::Printf(TEXT("Input: %s, %s%s%s%s"), *InputName, *TickDescription, *OnBecomeRelevantDescription, *OnTickDescription, *OnCeaseRelevantDescription);
}

#undef SETUP_INPUT_TYPE

void UBTS_AbilityInput::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);
	InitializeNofityFlags();
}

void UBTS_AbilityInput::InitializeNofityFlags()
{
	bNotifyTick = bOnTickPressInput || bOnTickReleaseInput;
	bNotifyBecomeRelevant = bOnBecomeRelevantPressInput || bOnBecomeRelevantReleaseInput;
	bNotifyCeaseRelevant = bOnCeaseRelevantPressInput || bOnCeaseRelevantReleaseInput;
}

void UBTS_AbilityInput::OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTAuxiliaryNode
{
	Super::OnBecomeRelevant(InOwnerTree, InNodeMemory);
	ToggleInputs(InOwnerTree, InNodeMemory, bOnBecomeRelevantPressInput, bOnBecomeRelevantReleaseInput);
}

void UBTS_AbilityInput::OnCeaseRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTAuxiliaryNode
{
	Super::OnCeaseRelevant(InOwnerTree, InNodeMemory);
	ToggleInputs(InOwnerTree, InNodeMemory, bOnCeaseRelevantPressInput, bOnCeaseRelevantReleaseInput);
}

void UBTS_AbilityInput::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime) // UBTAuxiliaryNode
{
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaTime);
	ToggleInputs(InOwnerTree, InNodeMemory, bOnTickPressInput, bOnTickReleaseInput);
}

void UBTS_AbilityInput::ToggleInputs(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const bool bInPressInput, const bool bInReleaseInput)
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (UIDASC_Base* OwnerASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(OwnerPawn))
			{
				if (bInPressInput)
				{
					OwnerASC->PressInputID(static_cast<int32>(InputID));
				}
				if (bInReleaseInput)
				{
					OwnerASC->ReleaseInputID(static_cast<int32>(InputID));
				}
			}
		}
	}
}
//~ End Service
