// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/AI/Tactics/TacticSettingTypes.h"

#include "BTD_IsSelectedTacticActionType.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_IsSelectedTacticActionType : public UBTDecorator
{
	GENERATED_BODY()
	
public:

	UBTD_IsSelectedTacticActionType();

protected:

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	EGroupTacticActionType SelectedGroupTacticActionType;
};
