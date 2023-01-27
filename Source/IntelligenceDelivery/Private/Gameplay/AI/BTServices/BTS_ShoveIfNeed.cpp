// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_ShoveIfNeed.h"

#include "Gameplay/AbilitySystem/IDASC_Base.h"

UBTS_ShoveIfNeed::UBTS_ShoveIfNeed()
{
	NodeName = TEXT("Shove if need");

	TargetActorKey.AllowNoneAsValue(true);
}

void UBTS_ShoveIfNeed::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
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

					if (AActor* TargetActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(TargetActorKey.SelectedKeyName)))
					{
						TargetLocation = TargetActor->GetActorLocation();
					}
					if (IfDistanceLessThan > (TargetLocation - OwnerPawn->GetActorLocation()).Size())
					{
						OwnerASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Shove));
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
