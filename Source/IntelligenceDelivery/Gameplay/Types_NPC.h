// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

#include "Types_NPC.generated.h"

USTRUCT(BlueprintType)
struct FNPCTypeData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "!bInventoryBased"))
	FThirdPersonStaticAnimationData ThirdPersonCharacterStaticAnimationData = FThirdPersonStaticAnimationData();

	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UAnimInstance> DeathAnimClass = nullptr;
};
