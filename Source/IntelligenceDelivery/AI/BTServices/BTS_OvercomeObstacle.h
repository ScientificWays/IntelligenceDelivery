// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_OvercomeObstacle.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_OvercomeObstacle : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_OvercomeObstacle();

protected:

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector TargetActorKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector NeedForceAnymoreKey;

	UPROPERTY(EditAnywhere, Category = "Settings")
	float FrontCheckDistance = 300.f;

	UPROPERTY(EditAnywhere, Category = "Settings")
	float UpForceScale = 1600000.f;

	UPROPERTY(EditAnywhere, Category = "Settings")
	float ForwardForceScale = 1300000.f;

	UPROPERTY(EditAnywhere, Category = "Settings")
	float MinObstacleHeight = 0.f;

	UPROPERTY(EditAnywhere, Category = "Settings")
	float MaxObstacleHeight = 150.f;

	UPROPERTY(EditAnywhere, Category = "Settings")
	float IfActorOnIt_UpForceScale = 1000000.f;
	
	UPROPERTY(EditAnywhere, Category = "Settings")
	float IfActorOnIt_ForwardForceScale = 1000000.f;

	UPROPERTY(EditAnywhere, Category = "Settings")
	float IfActorOnIt_MinObstacleHeight = 0.f;

	UPROPERTY(EditAnywhere, Category = "Settings")
	float IfActorOnIt_MaxObstacleHeight = 1500.f;
};
