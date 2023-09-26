// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_LookAtLocation.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_LookAtLocation : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_LookAtLocation();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode

	UPROPERTY(EditAnywhere, Category = "Settings")
	bool bMakeRotationSlower = false;

	// Degrees per second
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ClampMin = "0.0", ClampMax = "3000.0"))
	double RotationSpeed = 70.0;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector TargetLocationKey;

	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bDrawDebugLine = false;
};
