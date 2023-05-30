// Scientific Ways


#include "AI/BTDecorators/BTD_IsInvisible.h"

#include "Gameplay/Characters/InterceptorCharacter.h"

#include "GAS/IDGameplayTags.h"

UBTD_IsInvisible::UBTD_IsInvisible()
{
	NodeName = "Is Invisible";
}

bool UBTD_IsInvisible::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AAIController* OwnerController = OwnerComp.GetAIOwner();

	if (!OwnerController) return true;

	AInterceptorCharacter* OwnerCharacter = Cast<AInterceptorCharacter>(OwnerController->GetPawn());

	if (!OwnerCharacter) return true;

	return OwnerCharacter->GetAbilitySystemComponent()->HasMatchingGameplayTag(FIDGameplayTags::Get().State_Invisible);
}
