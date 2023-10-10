// Scientific Ways

#include "AI/Filters/AITargetFilter_GameplayTags.h"

#include "GAS/IDGameplayTags.h"

UAITargetFilter_GameplayTags::UAITargetFilter_GameplayTags()
{
	Cost = EFilterCost::Low;

	IgnoreActorsWithTags.AddTag(FIDGameplayTags::State_Dead);
	IgnoreActorsWithTags.AddTag(FIDGameplayTags::State_Ghost);
	IgnoreActorsWithTags.AddTag(FIDGameplayTags::State_Invisible);
	IgnoreActorsWithTags.AddTag(FIDGameplayTags::Cheat_NoTarget);

	IgnoreTagsMatchType = EGameplayContainerMatchType::Any;
	RequiredTagsMatchType = EGameplayContainerMatchType::Any;
}

//~ Begin Filter
void UAITargetFilter_GameplayTags::FilterActors(UBehaviorTreeComponent& InOwnerTree, TArray<AActor*>& InOutActorArray) const // UAITargetFilter_Base
{
	check(!InOutActorArray.IsEmpty());

	InOutActorArray.RemoveAllSwap([this](AActor* InActor)
	{
		if (IGameplayTagAssetInterface* SampleTagActor = Cast<IGameplayTagAssetInterface>(InActor))
		{
			if (IgnoreTagsMatchType == EGameplayContainerMatchType::All
				? SampleTagActor->HasAllMatchingGameplayTags(IgnoreActorsWithTags)
				: SampleTagActor->HasAnyMatchingGameplayTags(IgnoreActorsWithTags))
			{
				return true;
			}
			if (RequiredActorTags.IsValid())
			{
				if (RequiredTagsMatchType == EGameplayContainerMatchType::All
					? !SampleTagActor->HasAllMatchingGameplayTags(RequiredActorTags)
					: !SampleTagActor->HasAnyMatchingGameplayTags(RequiredActorTags))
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
