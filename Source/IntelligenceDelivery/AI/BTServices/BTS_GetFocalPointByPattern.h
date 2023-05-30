// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_GetFocalPointByPattern.generated.h"

UENUM(BlueprintType)
enum class EFocalPointPattern : uint8
{
	RandomByAddRotationRanges,
	YawExtremeRotationsAlternation
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetFocalPointByPattern : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_GetFocalPointByPattern();

protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	EFocalPointPattern FocalPointPattern;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	FRotator NegativeAddRotation = FRotator(-90.f, 180.f, 0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	FRotator PositiveAddRotation = FRotator(90.f, -180.f, 0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector FocalPointActorContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector FocalPointLocationContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector OutFocalPointKey;

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:

	UPROPERTY()
	bool bRotateToNegative = true;
};
