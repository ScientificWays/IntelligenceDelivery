// Scientific Ways

#include "Gameplay/GameplayTypes.h"

#include "Interfaces/CharacterInterface.h"

void FIDGameplayAbilityActorInfo::InitFromActor(AActor* InOwnerActor, AActor* InAvatarActor, UAbilitySystemComponent* InAbilitySystemComponent)
{
	Super::InitFromActor(InOwnerActor, InAvatarActor, InAbilitySystemComponent);

	/*if (TScriptInterface<ICharacterInterface> CharacterInterface = InAvatarActor)
	{
		if (CharacterInterface->IsLocallyViewedFirstPerson())
		{
			SkeletalMeshComponent = CharacterInterface->GetFirstPersonArms();
		}
	}*/
}
