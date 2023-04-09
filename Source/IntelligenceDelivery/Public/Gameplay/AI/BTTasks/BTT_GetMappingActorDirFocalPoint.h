// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTT_GetMappingActorDirFocalPoint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_GetMappingActorDirFocalPoint : public UBTTaskNode
{
	GENERATED_BODY()
	
public:

	UBTT_GetMappingActorDirFocalPoint();

protected:

	UPROPERTY(EditAnywhere, Category = "Keys")
	FBlackboardKeySelector InMappingActorKey;

	UPROPERTY(EditAnywhere, Category = "Keys")
	FBlackboardKeySelector OutFocalPointKey;

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) override;
};
