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

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override;

	UPROPERTY(Category = "Keys", EditAnywhere, BlueprintReadWrite)
	FBlackboardKeySelector OutBackStepAwayLocationKey;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	FVector CheckNavigablenessExtent = FVector(0.0f, 0.0f, -550.0f);

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	float InDistanceToLocation = 700.0f;
};
