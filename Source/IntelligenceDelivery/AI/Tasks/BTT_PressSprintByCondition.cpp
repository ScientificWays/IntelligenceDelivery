// Scientific Ways

#include "AI/Tasks/BTT_PressSprintByCondition.h"

#include "Gameplay/Types_Gameplay.h"

#include "GAS/IDASC_Base.h"

UBTT_PressSprintByCondition::UBTT_PressSprintByCondition()
{
	NodeName = TEXT("Press sprint by condition");

	TargetActorKey.AllowNoneAsValue(true);
	TargetLocationKey.AllowNoneAsValue(true);
}

EBTNodeResult::Type UBTT_PressSprintByCondition::ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (UIDASC_Base* OwnerASC = Cast<UIDASC_Base>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwnerPawn)))
				{
					FVector TargetLocation = OwnerPawn->GetActorLocation();

					if (TargetActorKey.IsNone())
					{
						TargetLocation = OwnerBlackboardComponent->GetValueAsVector(TargetLocationKey.SelectedKeyName);
					}
					else if (AActor* TargetActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(TargetActorKey.SelectedKeyName)))
					{
						TargetLocation = TargetActor->GetActorLocation();
					}
					if (IfDistanceToTargetMoreThan < (TargetLocation - OwnerPawn->GetActorLocation()).Size())
					{
						OwnerASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Sprint));
					}
				}
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
