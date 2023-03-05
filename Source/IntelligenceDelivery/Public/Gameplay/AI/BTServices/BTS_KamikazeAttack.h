// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_KamikazeAttack.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_KamikazeAttack : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_KamikazeAttack();

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector TargetKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	float MinFlightAltitude = 200.0f;


	// To calculate random angle to dash up
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "For Dush Up")
	float OnGroundMinAngle = 15.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "For Dush Up")
	float OnGroundMaxAngle = 35.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "For Dush Up")
	float InFarFlightAngle = 7.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "For Dush Up")
	float InCloseFlightAngle = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "For Dush Up", meta = (ClampMin = "0.0", ClampMax = "90.0", UIMin = "0.0", UIMax = "90.0"))
	float IfTargetMovesPitchCompensationMultiplier = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	float RadiusToExplode = 300.0f;
};
