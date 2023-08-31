// Scientific Ways

#include "AI/BTTasks/BTT_ReleaseInput.h"

#include "GAS/IDASC_Base.h"

UBTT_ReleaseInput::UBTT_ReleaseInput()
{
	NodeName = TEXT("Release input");
}

EBTNodeResult::Type UBTT_ReleaseInput::ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (UIDASC_Base* OwnerASC = Cast<UIDASC_Base>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwnerPawn)))
			{
				OwnerASC->ReleaseInputID(static_cast<int32>(InputID));
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
