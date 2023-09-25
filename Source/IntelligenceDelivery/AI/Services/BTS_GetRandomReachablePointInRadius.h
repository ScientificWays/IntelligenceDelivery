// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Gameplay.h"

#include "BTS_GetRandomReachablePointInRadius.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetRandomReachablePointInRadius : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_GetRandomReachablePointInRadius();

protected:

	virtual void TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bUseRadiusFromKey = false;

	UPROPERTY(Category = "Settings", EditAnywhere)
	ELocationContextType LocationContextType;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!bUseRadiusFromKey"))
	float InRadius = 0.0f;

	UPROPERTY(Category = "Input keys", EditAnywhere, meta = (EditCondition = "LocationContextType == ELocationContextType::Actor"))
	FBlackboardKeySelector InCenterActorKey;

	UPROPERTY(Category = "Input keys", EditAnywhere, meta = (EditCondition = "LocationContextType == ELocationContextType::Location"))
	FBlackboardKeySelector InCenterLocationKey;

	UPROPERTY(Category = "Input keys", EditAnywhere, meta = (EditCondition = "bUseRadiusFromKey"))
	FBlackboardKeySelector InRadiusKey;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutPointKey;
};
