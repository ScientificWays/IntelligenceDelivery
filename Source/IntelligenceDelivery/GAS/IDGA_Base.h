// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDGA_Base.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDGA_Base : public UGameplayAbility
{
	GENERATED_BODY()

public:

	UIDGA_Base();

	//void DoneAddingNativeTags();

//~ Begin ActorInfo
protected:
	virtual void SetCurrentActorInfo(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo) const override; // UGameplayAbility
//~ End ActorInfo

//~ Begin Checks
protected:

	UFUNCTION(Category = "Checks", BlueprintCallable)
	bool CheckCanActivateAbility() const;
	
	bool CheckCost(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, FGameplayTagContainer* OutOptionalRelevantTags = nullptr) const override; // UGameplayAbility
	
	UFUNCTION(Category = "Checks", BlueprintNativeEvent, meta = (DisplayName = "CheckCost"))
	bool K2_CheckCost(const FGameplayAbilityActorInfo& InActorInfo) const;
	
	UFUNCTION(Category = "Checks", BlueprintImplementableEvent, meta = (DisplayName = "OnCheckCostFailed"))
	void K2_OnCheckCostFailed() const;
//~ End Checks

//~ Begin Events
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, const FGameplayEventData* InTriggerEventData) override; // UGameplayAbility
	virtual void CancelAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, bool bReplicateCancelAbility) override; // UGameplayAbility
	virtual void EndAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, bool bReplicateEndAbility, bool bInWasCancelled) override; // UGameplayAbility
//~ End Events

//~ Begin Input
public:

	UFUNCTION(Category = "Input", BlueprintCallable)
	bool IsInputPressed() const;
//~ End Input

//~ Begin Info
protected:

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UTexture2D> AbilityImage;
//~ End Info

//~ Begin Cooldown
public:
	
	UFUNCTION(Category = "Cooldown", BlueprintCallable)
	float GetCurrentVisualCooldown() const { return CurrentVisualCooldown; }

protected:
	virtual bool CheckCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, FGameplayTagContainer* OptionalRelevantTags = nullptr) const; // UGameplayAbility

	UFUNCTION(Category = "Cooldown", BlueprintCallable)
	void SetCurrentVisualCooldown(float InCurrentVisualCooldown);
	
	UFUNCTION(Category = "Cooldown", BlueprintImplementableEvent, meta = (DisplayName = "OnAbilityEndWithCooldown"))
	void K2_OnAbilityEndWithCooldown(float InCooldown);

	UPROPERTY(Category = "Cooldown", BlueprintReadOnly, EditDefaultsOnly)
	bool bNoCooldownIfCancelled;

	UPROPERTY(Category = "Cooldown", BlueprintReadOnly, EditDefaultsOnly)
	float PostEndCooldown;
	
	UPROPERTY()
	float CurrentVisualCooldown;
//~ End Cooldown

//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	mutable TObjectPtr<class APawn> OwnerPawn; // SetCurrentActorInfo() is const for some reason so we use mutable

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	mutable TObjectPtr<class UIDASC_Base> OwnerASC; // SetCurrentActorInfo() is const for some reason so we use mutable
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	mutable TObjectPtr<class AIDPlayerController> OwnerPlayerController; // SetCurrentActorInfo() is const for some reason so we use mutable
//~ End Cached
};
