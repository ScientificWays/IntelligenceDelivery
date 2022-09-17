// Scientific Ways

#include "Gameplay/AbilitySystem/IDGA_Character.h"

#include "Gameplay/AbilitySystem/IDASC_Character.h"

#include "Interfaces/CharacterInterface.h"

UIDGA_Character::UIDGA_Character()
{
	
}

//~ Begin UGameplayAbility Interface
void UIDGA_Character::SetCurrentActorInfo(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo) const
{
	Super::SetCurrentActorInfo(InHandle, InActorInfo);

	OwnerCharacterASC = Cast<UIDASC_Character>(InActorInfo->AbilitySystemComponent);

	check(OwnerCharacterASC);

	OwnerCharacter = Cast<ACharacter>(InActorInfo->AvatarActor);

	check(OwnerCharacter);
	
	OwnerCharacterInterface = InActorInfo->AvatarActor.Get();

	check(OwnerCharacterInterface);
}
