// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Gameplay.h"

#include "BTT_ReleaseInput.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_ReleaseInput : public UBTTaskNode
{
	GENERATED_BODY()

public:

	UBTT_ReleaseInput();

protected:

	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) override;

	UPROPERTY(Category = "Settings", EditAnywhere)
	EIDAbilityInputID InputID;
};
