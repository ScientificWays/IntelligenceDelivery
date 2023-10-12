// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_ReportThreatenedPawns.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_ReportThreatenedPawns : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_ReportThreatenedPawns();

//~ Begin Service
protected:
	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime) override; // UBTAuxiliaryNode
//~ End Service

//~ Begin Settings
	UPROPERTY(Category = "Settings", EditAnywhere)
	float CheckCylinderRadius = 400.0f;
//~ End Settings

//~ Begin Debug
#if WITH_EDITORONLY_DATA
	UPROPERTY(Category = "Debug", EditAnywhere)
	bool bDrawDebug;
#endif // WITH_EDITORONLY_DATA
//~ End Debug
};
