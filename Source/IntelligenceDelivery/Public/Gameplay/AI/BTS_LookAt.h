// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_LookAt.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_LookAt : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_LookAt();

protected:

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, Category = "Settings")
	bool bLookAtViewLocation = true;

	UPROPERTY(EditAnywhere, Category = "Settings")
	bool bMakeRotationSlower = false;

	// Degrees per second
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ClampMin = "0.0", ClampMax = "3000.0", UIMin = "0.0", UIMax = "3000.0"))
	double RotationSpeed = 70.0;

	UPROPERTY(EditAnywhere, Category = "Settings")
	FRotator AddRotation = FRotator(0.f, 0.f, 0.f);

	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bDrawDebugLine = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector TargetActorKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector TargetLocationKey;
};
