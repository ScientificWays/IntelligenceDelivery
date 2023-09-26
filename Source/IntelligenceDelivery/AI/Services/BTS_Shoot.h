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

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bEnabled = true;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bIgnoreHitsOnTeammates = false;

	// Optional
	UPROPERTY(Category = "Settings", EditAnywhere)
	float ShootWhenTargetToTraceCloserThan = 1000000.f;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (ClampMin = "0.0", ClampMax = "90.0"))
	float RandomDeviationByPitch = 0.0f;

	UPROPERTY(Category = "Settings", EditAnywhere)
	float RandomDeviationByYaw = 0.0f;

	// Optional
	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector TargetActorKey; // AActor

	// Optional
	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector TargetLocationKey; // FVector
};
