// Scientific Ways

#include "Gameplay/AbilitySystem/IDGA_Character.h"

#include "Gameplay/Characters/IDCharacter_Base.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

UIDGA_Character::UIDGA_Character()
{
	
}

//~ Begin Initialize
void UIDGA_Character::SetCurrentActorInfo(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo) const // UGameplayAbility
{
	Super::SetCurrentActorInfo(InHandle, InActorInfo);

	OwnerCharacter = Cast<AIDCharacter_Base>(InActorInfo->AvatarActor);

	check(OwnerCharacter);

	OwnerCharacterASC = OwnerCharacter->GetCharacterASC();

	check(OwnerCharacterASC);
}
//~ End Initialize
