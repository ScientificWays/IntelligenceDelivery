// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

#include "Types_NPC.generated.h"

USTRUCT(BlueprintType)
struct FNPCTypeData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInventoryBased"))
	FThirdPersonStaticAnimationData ThirdPersonCharacterStaticAnimationData = FThirdPersonStaticAnimationData();

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UAnimInstance> DeathAnimClass = nullptr;
};
