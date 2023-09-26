// Scientific Ways

#include "AI/Decorators/BTD_CheckMovementMode.h"

UBTD_CheckMovementMode::UBTD_CheckMovementMode()
{
	NodeName = TEXT("Check movement mode");

	RequiredMode = EMovementMode::MOVE_Walking;
	RequiredCustomMode = 0u;
}

//~ Begin Decorator
bool UBTD_CheckMovementMode::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const // UBTDecorator
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (ACharacter* OwnerCharacter = OwnerController->GetPawn<ACharacter>())
		{
			if (UCharacterMovementComponent* OwnerCMC = OwnerCharacter->GetCharacterMovement())
			{
				if (OwnerCMC->MovementMode == RequiredMode)
				{
					return RequiredMode != EMovementMode::MOVE_Custom || OwnerCMC->CustomMovementMode == RequiredCustomMode;
				}
			}
		}
	}
	return false;
}
//~ End Decorator
