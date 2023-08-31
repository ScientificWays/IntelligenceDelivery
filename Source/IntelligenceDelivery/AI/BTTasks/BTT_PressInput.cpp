// Scientific Ways

#include "AI/BTTasks/BTT_PressInput.h"

#include "GAS/IDASC_Base.h"

UBTT_PressInput::UBTT_PressInput()
{
	NodeName = TEXT("Press input");
}

EBTNodeResult::Type UBTT_PressInput::ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (UIDASC_Base* OwnerASC = Cast<UIDASC_Base>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwnerPawn)))
			{
				OwnerASC->PressInputID(static_cast<int32>(InputID));
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
