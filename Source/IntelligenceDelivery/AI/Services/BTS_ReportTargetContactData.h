// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BehaviorTree/Services/BTService_BlackboardBase.h"

#include "BTS_ReportTargetContactData.generated.h"

/** 
 *	Purpose of this service: CrowdTeamAndCrowdPawnLinkData updating in the IDCrowdManager (record percieved target location and record time)
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_ReportTargetContactData : public UBTService_BlackboardBase
{
	GENERATED_BODY()

public:

	UBTS_ReportTargetContactData();
	
//~ Begin Service
protected:
	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode
//~ End Service
};
