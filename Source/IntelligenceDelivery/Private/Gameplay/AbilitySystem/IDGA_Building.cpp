// Scientific Ways

#include "Gameplay/AbilitySystem/IDGA_Building.h"

#include "Gameplay/IDBuilding.h"
#include "Gameplay/AbilitySystem/IDASC_Building.h"

UIDGA_Building::UIDGA_Building()
{
	
}

//~ Begin UGameplayAbility Interface
void UIDGA_Building::SetCurrentActorInfo(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo) const
{
	Super::SetCurrentActorInfo(InHandle, InActorInfo);

	OwnerBuildingASC = Cast<UIDASC_Building>(InActorInfo->AbilitySystemComponent);

	check(OwnerBuildingASC);
	
	OwnerBuilding = Cast<AIDBuilding>(InActorInfo->AvatarActor);

	check(OwnerBuilding);
}
