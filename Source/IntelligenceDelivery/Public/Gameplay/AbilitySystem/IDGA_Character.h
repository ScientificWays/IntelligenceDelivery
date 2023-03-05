// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/AbilitySystem/IDGA_Base.h"

#include "IDGA_Character.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDGA_Character : public UIDGA_Base
{
	GENERATED_BODY()

public:

	UIDGA_Character();
	
//~ Begin Initialize
protected:
	void SetCurrentActorInfo(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo) const override; // UGameplayAbility
//~ End Initialize

//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	mutable TObjectPtr<class UIDASC_Character> OwnerCharacterASC; // SetCurrentActorInfo() is const for some reason so we use mutable

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	mutable TObjectPtr<class AIDCharacter_Base> OwnerCharacter; // SetCurrentActorInfo() is const for some reason so we use mutable
//~ End Cached
};
