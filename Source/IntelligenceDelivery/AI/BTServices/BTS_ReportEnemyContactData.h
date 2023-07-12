// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_ReportEnemyContactData.generated.h"

/** Purpose of this service: CrowdTeamAndCrowdPawnLinkData updating in the IDCrowdManager (record percieved enemy location and record time)
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_ReportEnemyContactData : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_ReportEnemyContactData();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY(Category = "Settings", EditAnywhere)
	TArray<FGameplayTag> IgnoreActorsWithTags;
};
