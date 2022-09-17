// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_GetNearestToNextPossiblePathHint.generated.h"

class ANavHint;

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetNearestToNextPossiblePathHint : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_GetNearestToNextPossiblePathHint();

protected:

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FName NavHintName = "TurretPlace";

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector AgentEntryPointKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector HintLocationKey;
};
