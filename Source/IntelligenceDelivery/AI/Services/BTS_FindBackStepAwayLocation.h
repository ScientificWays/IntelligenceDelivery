// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_FindBackStepAwayLocation.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_FindBackStepAwayLocation : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_FindBackStepAwayLocation();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	FVector NavigationExtent = FVector(30.0f, 30.0f, 300.0f);

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	float InDistanceToLocation = 500.0f;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	FVector AddContextLocationOffset = FVector(0.0f, 0.0f, -300.0f);

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutBackStepAwayLocationKey;

	UPROPERTY(Category = "Debug", EditAnywhere, BlueprintReadWrite)
	bool bDrawDebug = false;
};
