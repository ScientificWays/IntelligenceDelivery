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
	
//~ Begin UGameplayAbility Interface
protected:
	void SetCurrentActorInfo(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo) const override;
//~ End UGameplayAbility Interface

//~ Begin Cached
protected:
	// SetCurrentActorInfo() is const for some reason so we use mutable
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	mutable class UIDASC_Character* OwnerCharacterASC;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	mutable ACharacter* OwnerCharacter;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	mutable TScriptInterface<class ICharacterInterface> OwnerCharacterInterface;
//~ End Cached
};
