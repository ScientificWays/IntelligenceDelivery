// Scientific Ways

#include "Gameplay/Types_Gameplay.h"

void FIDGameplayAbilityActorInfo::InitFromActor(AActor* InOwnerActor, AActor* InAvatarActor, UAbilitySystemComponent* InAbilitySystemComponent)
{
	Super::InitFromActor(InOwnerActor, InAvatarActor, InAbilitySystemComponent);

	/*if (AIDCharacter_Base* Character = Cast<AIDCharacter_Base>(InAvatarActor))
	{
		if (Character->IsLocallyViewedFirstPerson())
		{
			SkeletalMeshComponent = Character->GetFirstPersonMesh();
		}
	}*/
}
