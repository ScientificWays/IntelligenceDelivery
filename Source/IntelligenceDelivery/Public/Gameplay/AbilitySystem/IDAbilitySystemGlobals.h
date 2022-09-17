// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAbilitySystemGlobals.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilitySystemGlobals : public UAbilitySystemGlobals
{
	GENERATED_BODY()

	virtual FGameplayAbilityActorInfo* AllocAbilityActorInfo() const override;

};
