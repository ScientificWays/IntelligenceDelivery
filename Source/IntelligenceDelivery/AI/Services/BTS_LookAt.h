// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Types_AI.h"

#include "BehaviorTree/Services/BTService_BlackboardBase.h"

#include "BTS_LookAt.generated.h"

/**
 *	Set focal point of Owner from BlackboardKey and optional rotation offset.
 *	If key is not set, distance of 1000 cm is used.
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_LookAt : public UBTService_BlackboardBase
{
	GENERATED_BODY()
	
public:

	UBTS_LookAt();

//~ Begin Service
protected:
	virtual FString GetStaticDescription() const; // UBTNode
	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime) override; // UBTAuxiliaryNode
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
