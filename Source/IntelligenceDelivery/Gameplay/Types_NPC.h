// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

#include "Types_NPC.generated.h"

USTRUCT(BlueprintType)
struct FNPCTypeData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName = FText();

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<USkeletalMesh> ThirdPersonSkeletalMesh = nullptr;

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class UIDAnimInstance_ThirdPerson> ThirdPersonAnimClass = nullptr;
	
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInventoryBased"))
	FThirdPersonStaticAnimationData ThirdPersonCharacterStaticAnimationData = FThirdPersonStaticAnimationData();

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UAnimInstance> DeathAnimClass = nullptr;

	UPROPERTY(Category = "Type", EditDefaultsOnly, BlueprintReadOnly)
	FName DefaultTeamName = NAME_None;

	UPROPERTY(Category = "Type", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UBehaviorTree> BehaviorTree = nullptr;

	UPROPERTY(Category = "Type", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> SpawnEffectClass = nullptr;
	
	UPROPERTY(Category = "Inventory", EditDefaultsOnly, BlueprintReadOnly)
	bool bInventoryBased = false;

	// Array index is used as slot
	UPROPERTY(Category = "Inventory", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bInventoryBased"))
	TArray<FName> ItemArray = TArray<FName>();
};
