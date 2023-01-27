// Scientific Ways

#include "Gameplay/AI/BTTasks/BTT_PressCrouchByCondition.h"

#include "Gameplay/AbilitySystem/IDASC_Base.h"

UBTT_PressCrouchByCondition::UBTT_PressCrouchByCondition()
{
	NodeName = TEXT("Press crouch by condition");

	InBlackboardKey.AllowNoneAsValue(true);
}

EBTNodeResult::Type UBTT_PressCrouchByCondition::ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (UIDASC_Base* OwnerASC = Cast<UIDASC_Base>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwnerPawn)))
				{
					if (bCrouchIfBlackboardKeyIsSet && InBlackboardKey.IsSet())
					{
						OwnerASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Crouch));
					}
				}
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
