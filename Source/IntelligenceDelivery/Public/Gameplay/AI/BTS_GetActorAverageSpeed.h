// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_GetActorAverageSpeed.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetActorAverageSpeed : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_GetActorAverageSpeed();

protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector InActorKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector OutAverageSpeedKey;

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
