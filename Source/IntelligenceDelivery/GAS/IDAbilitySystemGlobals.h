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

//~ Begin Actor
private:
	virtual FGameplayAbilityActorInfo* AllocAbilityActorInfo() const override;
//~ End Actor

//~ Begin ASC
public:

	UFUNCTION(Category = "ASC", BlueprintCallable, BlueprintPure)
	static class UIDASC_Base* GetBaseASCFromActor(const AActor* InActor, bool bLookForComponent = true);
//~ End ASC
};
