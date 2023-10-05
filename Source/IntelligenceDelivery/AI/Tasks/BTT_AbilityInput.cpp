// Scientific Ways

#include "AI/Tasks/BTT_AbilityInput.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDAbilitySystemGlobals.h"

UBTT_AbilityInput::UBTT_AbilityInput()
{
	NodeName = TEXT("Ability Input");

	INIT_TASK_NODE_NOTIFY_FLAGS();

	bPressInput = true;
	bReleaseInput = true;
	ReleaseInputDelay = 0.0f;
	bForceReleaseInputOnTaskFinished = true;
}

//~ Begin Task
uint16 UBTT_AbilityInput::GetInstanceMemorySize() const // UBTNode
{
	return sizeof(FThisTaskMemory);
}

FString UBTT_AbilityInput::GetStaticDescription() const // UBTNode
{
	FString InputType = TEXT("Do Nothing");

	if (bPressInput && bReleaseInput)
	{
		InputType = TEXT("Press and Release");
	}
	else if (bPressInput)
	{
		InputType = TEXT("Press");
	}
	else if (bReleaseInput)
	{
		InputType = TEXT("Release");
	}
	static const UEnum* AbilityInputEnum = StaticEnum<EIDAbilityInputID>();
	FString InputName = AbilityInputEnum->GetNameStringByIndex(static_cast<int32>(InputID));

	FString InputReleaseDelay = FString();
	if (ReleaseInputDelay > 0.0f)
	{
		InputReleaseDelay = FString::Printf(TEXT(" for %.1fs"), ReleaseInputDelay);
	}
	return FString::Printf(TEXT("%s: %s%s"), *InputType, *InputName, *InputReleaseDelay);
}

void UBTT_AbilityInput::DescribeRuntimeValues(const UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, EBTDescriptionVerbosity::Type InVerbosity, TArray<FString>& OutValues) const // UBTNode
{
	Super::DescribeRuntimeValues(InOwnerTree, InNodeMemory, InVerbosity, OutValues);

	if (const UBlackboardComponent* Blackboard = InOwnerTree.GetBlackboardComponent())
	{
		FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);
		OutValues.Add(FString::Printf(TEXT("Release delay: %.1f"), ThisNodeMemory->ReleaseInputDelayTimeLeft));
	}
}

EBTNodeResult::Type UBTT_AbilityInput::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTaskNode
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (UIDASC_Base* OwnerASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(OwnerPawn))
			{
				if (bPressInput)
				{
					OwnerASC->PressInputID(static_cast<int32>(InputID));
				}
				if (bReleaseInput)
				{
					if (ReleaseInputDelay > 0.0f)
					{
						FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);
						ThisNodeMemory->ReleaseInputDelayTimeLeft = ReleaseInputDelay;
						ThisNodeMemory->OwnerASC = OwnerASC;

						return EBTNodeResult::InProgress;
					}
					else
					{
						OwnerASC->ReleaseInputID(static_cast<int32>(InputID));
					}
				}
			}
		}
	}
	return EBTNodeResult::Succeeded;
}

void UBTT_AbilityInput::TickTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime) // UBTTaskNode
{
	FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);
	ThisNodeMemory->ReleaseInputDelayTimeLeft -= InDeltaTime;

	if (ThisNodeMemory->ReleaseInputDelayTimeLeft <= 0.0f)
	{
		ThisNodeMemory->ReleaseInputDelayTimeLeft = 0.0f;

		if (ThisNodeMemory->OwnerASC)
		{
			ThisNodeMemory->OwnerASC->ReleaseInputID(static_cast<int32>(InputID));
		}
		FinishLatentTask(InOwnerTree, EBTNodeResult::Succeeded);
	}
}

void UBTT_AbilityInput::OnTaskFinished(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, EBTNodeResult::Type InTaskResult) // UBTTaskNode
{
	FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);

	if (ThisNodeMemory->OwnerASC && bForceReleaseInputOnTaskFinished)
	{
		ThisNodeMemory->OwnerASC->ReleaseInputID(static_cast<int32>(InputID));
	}
	Super::OnTaskFinished(InOwnerTree, InNodeMemory, InTaskResult);
}
//~ End Task
