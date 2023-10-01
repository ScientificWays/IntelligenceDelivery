// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Types_AI.h"

#include "BehaviorTree/Services/BTService_BlackboardBase.h"

#include "BTS_LookAt.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_LookAt : public UBTService_BlackboardBase
{
	GENERATED_BODY()
	
public:

	UBTS_LookAt();

//~ Begin Service
protected:
	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode
//~ End Service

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
