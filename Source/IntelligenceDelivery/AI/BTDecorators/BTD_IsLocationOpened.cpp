// Scientific Ways

#include "AI/BTDecorators/BTD_IsLocationOpened.h"

UBTD_IsLocationOpened::UBTD_IsLocationOpened()
{
	NodeName = TEXT("Location opened");

	InTargetLocationKey.AllowNoneAsValue(true);
}

bool UBTD_IsLocationOpened::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				FVector TargetLocation = BlackboardComponent->GetValueAsVector(InTargetLocationKey.SelectedKeyName);

				return !GetWorld()->LineTraceTestByChannel(OwnerPawn->GetPawnViewLocation(), TargetLocation, ECC_OnlyCharacterIgnore);
				
			}
		}
	}
	return false;
}