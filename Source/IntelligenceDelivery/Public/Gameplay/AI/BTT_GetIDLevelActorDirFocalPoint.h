// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTT_GetIDLevelActorDirFocalPoint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_GetIDLevelActorDirFocalPoint : public UBTTaskNode
{
	GENERATED_BODY()
	
public:

	UBTT_GetIDLevelActorDirFocalPoint();

protected:

	UPROPERTY(EditAnywhere, Category = "Keys")
	FBlackboardKeySelector InIDLevelActorKey;

	UPROPERTY(EditAnywhere, Category = "Keys")
	FBlackboardKeySelector OutFocalPointKey;

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) override;
};
