// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_Tickable.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UBTD_Tickable : public UBTDecorator
{
	GENERATED_BODY()
	
public:

	UBTD_Tickable();

//~ Begin Decorator
protected:
	virtual void InitializeFromAsset(UBehaviorTree& InTreeAsset) override; // UBTNode
	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode
//~ End Decorator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (ClampMin = "-1.0"))
	float CheckRate;
//~ End Settings
};
