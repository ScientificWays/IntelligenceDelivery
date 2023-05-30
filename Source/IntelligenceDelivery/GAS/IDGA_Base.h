// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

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

	void DoneAddingNativeTags();

//~ Begin ActorInfo
protected:
	void SetCurrentActorInfo(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo) const override;
//~ End ActorInfo

//~ Begin Checks
protected:

	UFUNCTION(Category = Checks, BlueprintCallable)
	bool CheckCanActivateAbility() const;
	
	bool CheckCost(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, FGameplayTagContainer* OutOptionalRelevantTags = nullptr) const override;
	
	UFUNCTION(Category = Checks, BlueprintNativeEvent, meta = (DisplayName = "CheckCost"))
	bool K2_CheckCost(const FGameplayAbilityActorInfo& InActorInfo) const;
	
	UFUNCTION(Category = Checks, BlueprintImplementableEvent, meta = (DisplayName = "OnCheckCostFailed"))
	void K2_OnCheckCostFailed() const;
//~ End Checks

//~ Begin Events
protected:
	void ActivateAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, const FGameplayEventData* InTriggerEventData) override;
	void CancelAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, bool bReplicateCancelAbility) override;
	void EndAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
//~ End Events

//~ Begin Input
public:

	UFUNCTION(Category = "Input", BlueprintCallable)
	bool IsInputPressed() const;
//~ End Input

//~ Begin Extentions
protected:
	
	UFUNCTION(Category = Checks, BlueprintImplementableEvent, meta = (DisplayName = "OnAbilityEndWithCooldown"))
	void K2_OnAbilityEndWithCooldown(float InCooldown);

	UFUNCTION()
	void DelayedEndAbility();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Extentions)
	bool bNoCooldownIfCancelled;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Extentions)
	float PostEndCooldown;
	
	class UAbilityTask_WaitDelay* DelayedEndAbilityTask;

	bool bDelayedReplicateEndAbility;
	bool bDelayedWasCancelled;
//~ End Extentions

//~ Begin Info
protected:

	UPROPERTY(Category = "Info", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> AbilityImage;
//~ End Info

//~ Begin Cooldown
public:
	
	UFUNCTION(Category = "Cooldown", BlueprintCallable)
	float GetLastUpdatedCooldownTimeLeft() const { return LastUpdatedCooldownTimeLeft; }

	UPROPERTY(Category = "Cooldown", BlueprintAssignable)
	FDefaultEventSignature OnCooldownInfoChanged;

protected:

	UFUNCTION(Category = "Cooldown", BlueprintCallable)
	void SetCurrentCooldownInfo(float InCooldownTimeLeft);

	UPROPERTY()
	float LastUpdatedCooldownTimeLeft;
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
