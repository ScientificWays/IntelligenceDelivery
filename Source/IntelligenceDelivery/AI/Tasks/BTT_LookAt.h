// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Types_AI.h"

#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"

#include "BTT_LookAt.generated.h"

/**
 * 
 */
UCLASS(meta = (DisplayName = "Look At (Focus)"))
class INTELLIGENCEDELIVERY_API UBTT_LookAt : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:

	UBTT_LookAt();
	
//~ Begin Task
protected:
	virtual FString GetStaticDescription() const; // UBTNode
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTTaskNode
	EBTNodeResult::Type SetFocalPoint(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory);
//~ End Task

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	EIDAIFocusPriority FocusPriority;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bClearAllFocuses;

	UPROPERTY(Category = "Settings", EditAnywhere)
	FRotator Offset;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bLookAtPawnViewLocation;

#if WITH_EDITORONLY_DATA
	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bDrawDebug;
#endif // WITH_EDITORONLY_DATA
//~ End Settings
};
