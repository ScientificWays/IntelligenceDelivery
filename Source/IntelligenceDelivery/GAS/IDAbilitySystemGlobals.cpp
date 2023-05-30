// Scientific Ways

#include "GAS/IDAbilitySystemGlobals.h"

#include "Gameplay/Types_Gameplay.h"

#include "GAS/IDASC_Base.h"

FGameplayAbilityActorInfo* UIDAbilitySystemGlobals::AllocAbilityActorInfo() const
{
	return new FIDGameplayAbilityActorInfo();
}

UIDASC_Base* UIDAbilitySystemGlobals::GetBaseASCFromActor(const AActor* InActor, bool bLookForComponent)
{
	if (InActor == nullptr)
	{
		return nullptr;
	}
	if (const IAbilitySystemInterface* AbilitySystemInterface = Cast<IAbilitySystemInterface>(InActor))
	{
		return Cast<UIDASC_Base>(AbilitySystemInterface->GetAbilitySystemComponent());
	}
	if (bLookForComponent)
	{
		// Fall back to a component search to better support BP-only actors
		return InActor->FindComponentByClass<UIDASC_Base>();
	}
	return nullptr;
}
