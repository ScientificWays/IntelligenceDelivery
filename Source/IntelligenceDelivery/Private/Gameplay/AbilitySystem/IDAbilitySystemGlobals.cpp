// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilitySystemGlobals.h"

#include "Gameplay/GameplayTypes.h"

FGameplayAbilityActorInfo* UIDAbilitySystemGlobals::AllocAbilityActorInfo() const
{
	return new FIDGameplayAbilityActorInfo();
}
