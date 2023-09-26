// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_LookAtActor.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_LookAtActor : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_LookAtActor();

protected:

	void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode

	UPROPERTY(EditAnywhere, Category = "Settings")
	bool bLookAtViewLocation = true;

	UPROPERTY(EditAnywhere, Category = "Settings")
	bool bMakeRotationSlower = false;

	// Degrees per second
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ClampMin = "0.0", ClampMax = "3000.0"))
	double RotationSpeed = 70.0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input keys")
	FBlackboardKeySelector TargetActorKey;

	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bDrawDebugLine = false;
};
