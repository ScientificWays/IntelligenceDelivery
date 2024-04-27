// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_ReportTargetContactData.generated.h"

/** 
 *	Purpose of this service: CrowdTeamAndCrowdPawnLinkData updating in the IDCrowdManager (record percieved target location and record time)
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_ReportTargetContactData : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_ReportTargetContactData();

//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor
	
//~ Begin Service
protected:
	UPROPERTY()
	class UIDCrowdManager* IDCrowdManager;

	void InitializeFromAsset(UBehaviorTree& InTreeAsset);
	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode
//~ End Service

//~ Begin Settings
protected:

	// Filters to apply (from the first to the last) to sensed actors. Array gets sorted in optimal order after setting an element.
	UPROPERTY(Category = "Settings", EditAnywhere, Instanced)
	TArray<TObjectPtr<class UAITargetFilter_Base>> TargetFilterArray;
//~ Begin Settings
};
