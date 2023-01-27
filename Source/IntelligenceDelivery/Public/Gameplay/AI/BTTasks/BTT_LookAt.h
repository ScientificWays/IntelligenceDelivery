// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTT_LookAt.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_LookAt : public UBTTaskNode
{
	GENERATED_BODY()
	
public:

	UBTT_LookAt();

protected:

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	UPROPERTY(EditAnywhere, Category = "Settings")
	bool bLookAtViewLocation = true;

	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bDrawDebugLine = false;

	UPROPERTY(EditAnywhere, Category = "Keys")
	FBlackboardKeySelector TargetActorKey;

	UPROPERTY(EditAnywhere, Category = "Keys")
	FBlackboardKeySelector TargetLocationKey;

	UPROPERTY(EditAnywhere, Category = "Settings")
	FRotator AddRotationAfter = FRotator(0.f, 0.f, 0.f);
};
