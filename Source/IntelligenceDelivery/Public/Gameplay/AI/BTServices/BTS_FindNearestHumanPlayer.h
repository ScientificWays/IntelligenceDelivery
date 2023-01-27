// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_FindNearestHumanPlayer.generated.h"

/**
 * Every tick (with editable frequency in BT) this service find nearest human player and record it to NearrestHumanPlayerKey as UObject
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_FindNearestHumanPlayer : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_FindNearestHumanPlayer();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	FBlackboardKeySelector NearestHumanPlayerKey;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float WithTeamZoneRadius = 2000.0f;

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	
};
