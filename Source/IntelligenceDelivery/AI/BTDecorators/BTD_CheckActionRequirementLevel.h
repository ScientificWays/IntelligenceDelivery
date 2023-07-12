// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Tactics/TacticSettingTypes.h"

#include "BTD_CheckActionRequirementLevel.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckActionRequirementLevel : public UBTDecorator
{
	GENERATED_BODY()
public:

	UBTD_CheckActionRequirementLevel();

protected:

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const override;

	UPROPERTY(Category = "Settings", EditAnywhere)
	EActionRequirementLevel CheckingActionRequirementLevel;
};
