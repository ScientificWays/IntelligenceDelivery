// Scientific Ways

#include "AI/Filters/AITargetFilter_GameplayTags.h"

#include "GAS/IDGameplayTags.h"

UAITargetFilter_GameplayTags::UAITargetFilter_GameplayTags()
{
	Cost = EFilterCost::Low;

	IgnoreActorsWithTags.AddTag(FIDGameplayTags::Get().State_Dead);
	IgnoreActorsWithTags.AddTag(FIDGameplayTags::Get().State_Ghost);
	IgnoreActorsWithTags.AddTag(FIDGameplayTags::Get().State_Invisible);
	IgnoreActorsWithTags.AddTag(FIDGameplayTags::Get().Cheat_NoTarget);
}

//~ Begin Filter
void UAITargetFilter_GameplayTags::FilterActors(TArray<AActor*>& InOutActorArray) // UAITargetFilter_Base
{
	InOutActorArray.RemoveAll([this](AActor* InActor)
	{
		if (UAbilitySystemComponent* SampleASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(InActor))
		{
			if (bIgnoreRuleAnyOrAll ? SampleASC->HasAllMatchingGameplayTags(IgnoreActorsWithTags) : SampleASC->HasAnyMatchingGameplayTags(IgnoreActorsWithTags))
			{
				return true;
			}
			if (RequiredActorTags.IsValid())
			{
				if (bRequiredRuleAnyOrAll
					? !SampleASC->HasAllMatchingGameplayTags(RequiredActorTags)
					: !SampleASC->HasAnyMatchingGameplayTags(RequiredActorTags))
				{
					return true;
				}
			}
			return false;
		}
		else
		{
			return RequiredActorTags.IsValid();
		}
	});
}
//~ End Filter
