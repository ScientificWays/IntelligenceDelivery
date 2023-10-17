// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BehaviorTree/Services/BTService_BlackboardBase.h"

#include "BTS_GetAnalystFollowTarget.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetAnalystFollowTarget : public UBTService_BlackboardBase
{
	GENERATED_BODY()

public:

	UBTS_GetAnalystFollowTarget();
	
//~ Begin Service
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode
//~ End Service

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	FName QueryType;
//~ End Settings
};
