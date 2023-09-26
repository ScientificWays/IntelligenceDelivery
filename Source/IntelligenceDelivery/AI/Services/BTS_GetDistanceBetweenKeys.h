// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Gameplay.h"

#include "BTS_GetDistanceBetweenKeys.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetDistanceBetweenKeys : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_GetDistanceBetweenKeys();

protected:

	void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode

	UPROPERTY(Category = "Settings", EditAnywhere)
	ELocationContextType FirstKeyType;

	UPROPERTY(Category = "Settings", EditAnywhere)
	ELocationContextType SecondKeyType;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InFirstKey;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InSecondKey;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutDistanceKey;
};
