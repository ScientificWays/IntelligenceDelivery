// Scientific Ways

#include "GAS/IDAbilitySystemGlobals.h"

#include "Gameplay/Types_Gameplay.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDGameplayTags.h"
#include "GAS/IDASC_Character.h"

#include "GameplayCueSet.h"
#include "GameplayCueManager.h"
#include "GameplayTagsManager.h"

FGameplayAbilityActorInfo* UIDAbilitySystemGlobals::AllocAbilityActorInfo() const
{
	return new FIDGameplayAbilityActorInfo();
}

//~ Begin Initialize
void UIDAbilitySystemGlobals::InitGlobalData() // UAbilitySystemGlobals
{
	Super::InitGlobalData();

	UGameplayTagsManager::Get().CallOrRegister_OnDoneAddingNativeTagsDelegate(FSimpleDelegate::CreateUObject(this, &ThisClass::DoneAddingNativeTags));
}

void UIDAbilitySystemGlobals::DoneAddingNativeTags()
{
	GetGameplayCueManager()->GetRuntimeCueSet()->AddCues({
		FGameplayCueReferencePair(FIDGameplayTags::GameplayCue_Firearm_Shoot,
		FSoftObjectPath(FTopLevelAssetPath(TEXT("/Script/IntelligenceDelivery"), TEXT("IDGCN_Firearm_Shoot"))))
	});
}
//~ End Initialize

//~ Begin ASC
UIDASC_Base* UIDAbilitySystemGlobals::GetBaseASCFromActor(const AActor* InActor, bool bTryFindComponentIfNoInterface)
{
	return Cast<UIDASC_Base>(GetAbilitySystemComponentFromActor(InActor, bTryFindComponentIfNoInterface));
}

UIDASC_Character* UIDAbilitySystemGlobals::GetCharacterASCFromActor(const AActor* InActor, bool bTryFindComponentIfNoInterface)
{
	return Cast<UIDASC_Character>(GetAbilitySystemComponentFromActor(InActor, bTryFindComponentIfNoInterface));
}
//~ End ASC

//~ Begin GameplayTags
TArray<AActor*> UIDAbilitySystemGlobals::FilterActorsByGameplayTagQuery(const TArray<AActor*>& InActorArray, const FGameplayTagQuery& InQuery, const bool bInReturnAllInsteadOfNothing, const bool bInReturnFirstValidActor)
{
	TArray<AActor*> OutActorArray;

	for (AActor* SampleActor : InActorArray)
	{
		if (IGameplayTagAssetInterface* SampleTagInterface = Cast<IGameplayTagAssetInterface>(SampleActor))
		{
			FGameplayTagContainer SampleTagContainer;
			SampleTagInterface->GetOwnedGameplayTags(SampleTagContainer);

			if (InQuery.Matches(SampleTagContainer))
			{
				OutActorArray.Add(SampleActor);

				if (bInReturnFirstValidActor)
				{
					return OutActorArray;
				}
			}
		}
	}
	if (bInReturnAllInsteadOfNothing && OutActorArray.Num() <= 0)
	{
		return InActorArray;
	}
	return OutActorArray;
}
//~ End GameplayTags
