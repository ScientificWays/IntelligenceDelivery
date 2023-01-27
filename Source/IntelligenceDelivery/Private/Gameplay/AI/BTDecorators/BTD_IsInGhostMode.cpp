// Scientific Ways


#include "Gameplay/AI/BTDecorators/BTD_IsInGhostMode.h"
#include "Gameplay/Characters/InterceptorCharacter.h"

UBTD_IsInGhostMode::UBTD_IsInGhostMode()
{
	NodeName = "Is In Ghost Mode";
}

bool UBTD_IsInGhostMode::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AAIController* OwnerController = OwnerComp.GetAIOwner();

	if (!OwnerController) return true;

	AInterceptorCharacter* OwnerCharacter = Cast<AInterceptorCharacter>(OwnerController->GetPawn());

	if (!OwnerCharacter) return true;

	return OwnerCharacter->IsInGhostMode();
}