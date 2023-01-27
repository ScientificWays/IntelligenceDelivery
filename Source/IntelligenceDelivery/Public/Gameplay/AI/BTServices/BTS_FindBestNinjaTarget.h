// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_FindBestNinjaTarget.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_FindBestNinjaTarget : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_FindBestNinjaTarget();

protected:

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Keys")
	FBlackboardKeySelector BestTargetKey;

	UPROPERTY(EditAnywhere, Category = "Settings")
	TArray<FGameplayTag> IgnoreActorsWithTags;
};
