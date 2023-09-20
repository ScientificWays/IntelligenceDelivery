// Scientific Ways

#include "AI/BTTasks/BTT_AbilityInput.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDAbilitySystemGlobals.h"

UBTT_AbilityInput::UBTT_AbilityInput()
{
	NodeName = TEXT("Ability input");
	bNotifyTick = true;

	bPressInput = true;
	bReleaseInput = true;
	ReleaseInputDelay = 0.0f;
}

//~ Begin Task
uint16 UBTT_AbilityInput::GetInstanceMemorySize() const // UBTNode
{
	return sizeof(FThisTaskMemory);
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

void UBTT_AbilityInput::TickTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) // UBTTaskNode
{
	FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);
	ThisNodeMemory->ReleaseInputDelayTimeLeft -= InDeltaSeconds;

	if (ThisNodeMemory->ReleaseInputDelayTimeLeft <= 0.0f)
	{
		if (ThisNodeMemory->OwnerASC)
		{
			ThisNodeMemory->OwnerASC->ReleaseInputID(static_cast<int32>(InputID));
		}
		FinishLatentTask(InOwnerTree, EBTNodeResult::Succeeded);
	}
}
//~ End Task
