// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_Shoot.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_Shoot : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_Shoot();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY(EditAnywhere, Category = "Settings")
	bool bEnabled = true;

	UPROPERTY(EditAnywhere, Category = "Settings")
	bool bIgnoreHitsOnTeammates = false;

	// Optional
	UPROPERTY(EditAnywhere, Category = "Settings")
	float ShootWhenTargetToTraceCloserThan = 1000000.f;

	// Optional
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector TargetActorKey;
};
