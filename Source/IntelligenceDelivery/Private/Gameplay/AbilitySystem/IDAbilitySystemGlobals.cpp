// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilitySystemGlobals.h"

#include "Gameplay/Types_Gameplay.h"

FGameplayAbilityActorInfo* UIDAbilitySystemGlobals::AllocAbilityActorInfo() const
{
	return new FIDGameplayAbilityActorInfo();
}
