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
	FText DisplayName;

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<USkeletalMesh> ThirdPersonSkeletalMesh;

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class UIDAnimInstance_ThirdPerson> ThirdPersonAnimClass;
	
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInventoryBased"))
	FThirdPersonStaticAnimationData ThirdPersonCharacterStaticAnimationData;

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UAnimInstance> DeathAnimClass;

	UPROPERTY(Category = "Type", EditDefaultsOnly, BlueprintReadOnly)
	FName DefaultTeamName;

	UPROPERTY(Category = "Type", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UBehaviorTree> BehaviorTree;

	UPROPERTY(Category = "Type", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> SpawnEffectClass;
	
	UPROPERTY(Category = "Inventory", EditDefaultsOnly, BlueprintReadOnly)
	bool bInventoryBased;

	// Array index is used as slot
	UPROPERTY(Category = "Inventory", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bInventoryBased"))
	TArray<FName> ItemArray;
};
