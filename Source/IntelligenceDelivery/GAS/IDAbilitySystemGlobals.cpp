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
		FGameplayCueReferencePair(FIDGameplayTags::Get().GameplayCue_Firearm_Shoot,
		FSoftObjectPath(FTopLevelAssetPath(TEXT("/Script/IntelligenceDelivery"), TEXT("IDGCN_Firearm_Shoot"))))
	});
}
//~ End Initialize

UIDASC_Base* UIDAbilitySystemGlobals::GetBaseASCFromActor(const AActor* InActor, bool bLookForComponent)
{
	return Cast<UIDASC_Base>(GetAbilitySystemComponentFromActor(InActor, bLookForComponent));
}

UIDASC_Character* UIDAbilitySystemGlobals::GetCharacterASCFromActor(const AActor* InActor, bool bLookForComponent)
{
	return Cast<UIDASC_Character>(GetAbilitySystemComponentFromActor(InActor, bLookForComponent));
}
