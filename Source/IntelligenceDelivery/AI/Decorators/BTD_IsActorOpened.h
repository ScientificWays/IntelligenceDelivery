// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_IsActorOpened.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_IsActorOpened : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_IsActorOpened();

protected:

	bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const override;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bUseTargetViewLocation = true;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InTargetActorKey;
};
