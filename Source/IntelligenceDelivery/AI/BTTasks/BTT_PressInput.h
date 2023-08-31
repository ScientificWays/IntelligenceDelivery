// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Gameplay.h"

#include "BTT_PressInput.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_PressInput : public UBTTaskNode
{
	GENERATED_BODY()
	
public:

	UBTT_PressInput();

protected:

	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) override;

	UPROPERTY(Category = "Settings", EditAnywhere)
	EIDAbilityInputID InputID;
};
