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
		
//~ Begin Initialize
protected:
	virtual void InitGlobalData() override; // UAbilitySystemGlobals
	void DoneAddingNativeTags();
//~ End Initialize

//~ Begin Actor
private:
	virtual FGameplayAbilityActorInfo* AllocAbilityActorInfo() const override;
//~ End Actor

//~ Begin ASC
public:

	UFUNCTION(Category = "ASC", BlueprintCallable, BlueprintPure)
	static class UIDASC_Base* GetBaseASCFromActor(const AActor* InActor, bool bTryFindComponentIfNoInterface = true);

	UFUNCTION(Category = "ASC", BlueprintCallable, BlueprintPure)
	static class UIDASC_Character* GetCharacterASCFromActor(const AActor* InActor, bool bTryFindComponentIfNoInterface = true);
//~ End ASC
	
//~ Begin GameplayTags
public:

	UFUNCTION(Category = "GameplayTags", BlueprintCallable, meta = (DeterminesOutputType = "InActorArray"))
	static TArray<AActor*> FilterActorsByGameplayTagQuery(const TArray<AActor*>& InActorArray, const FGameplayTagQuery& InQuery, const bool bInReturnAllInsteadOfNothing = false, const bool bInReturnFirstValidActor = false);
//~ End GameplayTags

//~ Begin Effects
public:

	UFUNCTION(Category = "Effects", BlueprintCallable, BlueprintPure)
	static bool IsValidEffectHandle(UPARAM(Ref) const FActiveGameplayEffectHandle& InHandle) { return InHandle.IsValid(); }

	UFUNCTION(Category = "Effects", BlueprintCallable)
	static FActiveGameplayEffectHandle& InvalidateEffectHandle(UPARAM(Ref) FActiveGameplayEffectHandle& InHandle)
	{
		InHandle.Invalidate();
		return InHandle;
	}

	UFUNCTION(Category = "Effects", BlueprintCallable, BlueprintPure)
	static bool WasSuccessfullyAppliedEffectHandle(UPARAM(Ref) const FActiveGameplayEffectHandle& InHandle) { return InHandle.WasSuccessfullyApplied(); }
//~ End Effects
};
